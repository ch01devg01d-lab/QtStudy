#include "titlebar.h"
#include <QMouseEvent>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QMouseEvent>

TitleBar::TitleBar(QWidget *parent)
    : QWidget(parent)
{
    // 전체적인 설정
    setFixedHeight(32);
    setStyleSheet("background-color: rgba(30, 30, 30, 200);");

    // title 설정
    titleLabel = new QLabel("System Monitor");
    titleLabel->setStyleSheet("background: transparent; color:white; font-weight:bold;");

    // minimize button, close button 설정
    closeButton = new QPushButton("🔴");
    minimizeButton = new QPushButton("🟡");

    for (auto* btn: {minimizeButton, closeButton}) {
        btn->setFixedSize(24,24);
        btn->setStyleSheet(R"(
            QPushButton {
                background: transparent;
                color: white;
                border: none;
                font-size: 14px;
            }
            QPushButton:hover {
                background-color: rgba(255, 255, 255, 30);
            }
            QPushButton:pressed {
                background-color: rgba(255, 255, 255, 60);
            }
        )");
    }

    // component 조합
    auto* layout = new QHBoxLayout(this);
    layout->setContentsMargins(0,0,0,0);
    layout->addWidget(closeButton);
    layout->addWidget(minimizeButton);
    layout->addStretch();
    layout->addWidget(titleLabel);

    // minimize action 등록
    connect(minimizeButton, &QPushButton::clicked, this, &TitleBar::minimizeRequested);
    // close action 등록
    connect(closeButton, &QPushButton::clicked, this, &TitleBar::closeRequested);
}

void TitleBar::mousePressEvent(QMouseEvent* event) {
    if(event->button() == Qt::LeftButton) {
        dragPos = event->globalPosition().toPoint() - window()->frameGeometry().topLeft();
    }
}

void TitleBar::mouseMoveEvent(QMouseEvent* event) {
    if (event->buttons() & Qt::LeftButton) {
        window()->move(event->globalPosition().toPoint() - dragPos);
    }
}


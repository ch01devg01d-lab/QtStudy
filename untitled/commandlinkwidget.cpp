#include "commandlinkwidget.h"
#include <QCommandLinkButton>
#include <QVBoxLayout>
#include <QDebug>

CommandLinkWidget::CommandLinkWidget(QWidget *parent)
    : QWidget{parent}
{
    auto* connectBtn = new QCommandLinkButton(
        "Connect",
        "서버에 연결합니다.",
        this
        );

    connect(connectBtn, &QCommandLinkButton::clicked, this,[]() {
        qDebug() << "Connect clicked";
    });

    auto* layout = new QVBoxLayout(this);
    layout->addWidget(connectBtn);

    setLayout(layout);
    resize(300, 120);
}

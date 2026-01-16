#include "loginwidget.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QDebug>
#include <QFrame>

LoginWidget::LoginWidget(QWidget *parent)
    : QWidget(parent)
{
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(40,30,40,0);
    layout->addStretch();

    auto* label = new QLabel("닉네임", this);
    label->setStyleSheet("font-family: Calibri; font-size: 10px; color: gray;");
    layout->addWidget(label);
    layout->addSpacing(5);

    nicknameEdit = new QLineEdit(this);
    nicknameEdit->setStyleSheet("font-family: Calibri; font-size: 11.25px;"
                                "border: none; background: transparent;");
    layout->addWidget(nicknameEdit);

    auto* line = new QFrame(this);
    line->setFrameShape(QFrame::HLine);
    line->setStyleSheet("color: lightgray;");
    line->setFixedHeight(1);
    // line->setContentsMargins(0,2,0,30);
    layout->addWidget(line);

    loginBtn = new QPushButton("Login", this);
    loginBtn->setFixedSize(75,27);
    loginBtn->setStyleSheet(R"(
        QPushButton {
        background-color: #243A5E;
        color: white;
        font-weight: bold;
        border: none;
        border-radius: 4px;
        }
        QPushButton:hover {
            background-color: #2F4F7F;
        }
        QPushButton:pressed {
            background-color: #1B2C45;
        }
    )");
    loginBtn->setCursor(Qt::PointingHandCursor);
    layout->addSpacing(30);
    layout->addWidget(loginBtn, 0, Qt::AlignCenter);
    layout->addStretch();

    connect(loginBtn, &QPushButton::clicked, this, &LoginWidget::OnLoginClicked);
}

void LoginWidget::OnLoginClicked() {
    emit LoginClicked();
}

QString LoginWidget::nickname() const {
    return nicknameEdit->text();
}
// void LoginWidget::OnLoginClicked() {
//     QString nickname = nicknameEdit->text().trimmed();
//     if(nickname.isEmpty()) {
//         qDebug() << "닉네임 입력 필요";
//         return;
//     }
//     client->sendLogin(nickname);
//     emit loginClicked(nickname);
// }

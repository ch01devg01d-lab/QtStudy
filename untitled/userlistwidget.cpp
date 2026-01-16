#include "userlistwidget.h"
#include <QVBoxLayout>
#include <QListWidget>
#include <QPushButton>
#include <QDebug>
#include <QMessageBox>
#include "ChatClient.h"


UserListWidget::UserListWidget(ChatClient* client, QWidget *parent)
    : QWidget(parent)
{
    this->client = client;
    setFixedSize(300,450);
    list = new QListWidget(this);

    auto* logoutBtn = new QPushButton("Logout",this);
    logoutBtn->setFixedSize(75, 27);
    logoutBtn->setStyleSheet(R"(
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

    auto* layout = new QVBoxLayout(this);
    layout->addWidget(list);
    layout->addWidget(logoutBtn, 0, Qt::AlignCenter);
    layout->setContentsMargins(20,20,20,30);

    connect(logoutBtn, &QPushButton::clicked,
            this, &UserListWidget::onLogoutClicked);

    connect(list, &QListWidget::itemDoubleClicked, this, &UserListWidget::onDubleClicked);
    connect(client, &ChatClient::userListReceived, this, &UserListWidget::onUserListReceived);
    connect(client, &ChatClient::connectRequestReceived, this, &UserListWidget::onConnectRequestReceived);
}

// Connect Request
void UserListWidget::onDubleClicked(QListWidgetItem* item) {
    QString targetId = item->text();

    QMessageBox::StandardButton reply = QMessageBox::question(
            this,
            "연결 요청",
            QString("%1 님에게 연결 요청을 하시겠습니까?").arg(targetId),
            QMessageBox::Yes | QMessageBox::No
        );

    if (reply == QMessageBox::Yes) {
        client->sendConnectRequest(targetId);
        emit dubleClicked(targetId);
    }
    // No 선택 시 아무 동작 안 함
}

// Server 와의 연결 종료
void UserListWidget::onLogoutClicked() {
    qDebug() << "로그아웃 클릭~";
    client->sendLogout();
    emit logoutClicked();
}

void UserListWidget::onUserListReceived(const QStringList& users) {
    list->clear();
    list->addItems(users);
}

void UserListWidget::onConnectRequestReceived(const QString& targetId) {
    auto result = QMessageBox::question(
            this,
        "연결 요청",
        QString("%1 로부터 연결 요청이 왔습니다.\n수락하시겠습니까?").arg(targetId),
        QMessageBox::Yes | QMessageBox::No
        );

    if (result == QMessageBox::Yes) {
        qDebug() << "연결 수락: " << targetId;
        // TODO: ChatClient에 수락 알림
        emit connectRequestReceived(targetId);
    } else {
        qDebug() << "연결 거절: " << targetId;
        // TODO: 거절 알림
    }
}

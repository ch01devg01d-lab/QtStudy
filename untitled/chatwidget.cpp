#include "chatwidget.h"
#include <QLabel>
#include <QScrollBar>
#include <QTimer>
#include <QMessageBox>
#include "ChatClient.h"

// 파일관련 header
#include <QFileDialog>
#include <QFileInfo>
#include <QFile>

// 파일 열기 관련 header
#include <QDesktopServices>
#include <QUrl>

ChatWidget::ChatWidget(ChatClient* client, QWidget *parent)
    : QWidget(parent)
{
    this->client = client;
    auto* mainLayout = new QVBoxLayout(this);

    scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);


    chatArea = new QWidget;
    chatLayout = new QVBoxLayout(chatArea);
    chatLayout->addStretch();

    scrollArea->setWidget(chatArea);

    auto* inputLayout = new QHBoxLayout;
    messageEdit = new QLineEdit(this);
    messageEdit->setFixedHeight(26);

    auto* fileBtn = new QPushButton("📁", this);
    fileBtn->setFixedSize(32,26);

    inputLayout->addWidget(fileBtn);
    inputLayout->addWidget(messageEdit);


    auto* backBtn = new QPushButton("Back", this);
    backBtn->setFixedSize(75, 27);

    mainLayout->addWidget(scrollArea);
    mainLayout->addLayout(inputLayout);
    mainLayout->addWidget(backBtn, 0, Qt::AlignLeft);

    connect(fileBtn, &QPushButton::clicked,
            this, &ChatWidget::onFileBtnClicked);
    connect(messageEdit, &QLineEdit::returnPressed, this, &ChatWidget::onSendMessage);
    connect(backBtn, &QPushButton::clicked,
            this, &ChatWidget::onBackClicked);

    connect(scrollArea->verticalScrollBar(),
            &QScrollBar::rangeChanged,
            this,
            [this](int, int max) {
                scrollArea->verticalScrollBar()->setValue(max);
            });

    connect(client, &ChatClient::messageReceived,this,&ChatWidget::onMessageReceived);
    connect(client, &ChatClient::connectRequestDenied, this, &ChatWidget::onConnectRequestDenied);

    // 파일 수신 완료
    connect(client, &ChatClient::fileReceived, this, &ChatWidget::onFileReceived);
}

void ChatWidget::setChatUser(const QString& username) {
    targetUser = username;
}

void ChatWidget::onFileBtnClicked() {
    qDebug() << "FileButton Clicked !";

    // 파일 선택
    QString filePath = QFileDialog::getOpenFileName(this,
                                                    tr("파일 선택"),
                                                    QString(),
                                                    tr("All Files (*.*))"));


    if (filePath.isEmpty()) return;

    // 파일 정보
    QFileInfo fileInfo(filePath);
    // UI 메세지
    addMessage(QString("파일 전송: %1").arg(fileInfo.fileName()), true);

    // 파일 데이터 전송
   client->sendFile(filePath);
}

void ChatWidget::onBackClicked() {
    client->sendDisconnect(targetUser);
    emit backClicked();
}

// 일반 메세지 보내기
void ChatWidget::onSendMessage() {
    if (messageEdit->text().isEmpty()) return;
    addMessage(messageEdit->text(), true);
    client->sendChat(messageEdit->text());
    messageEdit->clear();
}

// 일반 메세지 왔을 때
void ChatWidget::onMessageReceived(const QString& msg) {
    addMessage(msg, false);
}

// 파일 수신 완료되었을 때
void ChatWidget::onFileReceived(const QString& fileName, const QString& filePath) {
    addMessage(QString("파일 수신 완료: %1").arg(fileName), false);
    auto result = QMessageBox::question(
            this,
            tr("파일 수신"),
            tr("파일을 여시겠습니까?"),
            QMessageBox::Yes | QMessageBox::No
            );
    if (result == QMessageBox::Yes) {
        QDesktopServices::openUrl(QUrl::fromLocalFile(filePath));
    }
}

// UI에 메세지 표시
void ChatWidget::addMessage(const QString& msg, bool isMine) {
    QLabel* bubble = new QLabel(msg);
    bubble->setWordWrap(true);
    bubble->setMaximumWidth(250);

    bubble->setStyleSheet(QString(R"(
        QLabel {
            background-color: %1;
            color: white;
            border-radius: 12px;
            padding: 10px;
            font-size: 14px;
        }
    )").arg(isMine ? "#FFC878" : "#B4A0FF"));

    QHBoxLayout* row = new QHBoxLayout;
    row->setContentsMargins(0,0,0,0);

    if (isMine) {
        row->addStretch();
        row->addWidget(bubble);
    } else {
        row->addWidget(bubble);
        row->addStretch();
    }
    chatLayout->insertLayout(chatLayout->count()-1, row);
}

void ChatWidget::onConnectRequestDenied(const QString& targetId) {
    QMessageBox::information(
        this,
        "연결 종료",
        QString("%1 로부터 연결이 끊겼습니다.").arg(targetId)
        );
    emit connectRequestDenied();
}

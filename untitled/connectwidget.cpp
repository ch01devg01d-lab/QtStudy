#include "connectwidget.h"
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTime>
#include <QDebug>
#include <QLabel>
#include <QIcon>
#include <QLineEdit>
#include <QPixmap>
#include <QMessageBox>


ConnectWidget::ConnectWidget(QWidget *parent)
    : QWidget(parent)
{
     setFixedSize(300,450);
     setWindowIcon(QIcon(":/Resources/icon.ico"));
     // 상단 영역
     QWidget* topArea = new QWidget(this);
     topArea->setFixedHeight(180);

     // 이미지가 스케일에 맞게 찬 label 만들기
     QLabel* iconLabel = new QLabel(this);
     QPixmap icon(":/Resources/icon.png");
     iconLabel->setPixmap(icon.scaled(150, 150, Qt::KeepAspectRatio,Qt::SmoothTransformation));
     iconLabel->setAlignment(Qt::AlignCenter);
     // 만들어진 라벨
     QHBoxLayout* topLayout = new QHBoxLayout(topArea);
     topLayout->addWidget(iconLabel, 0, Qt::AlignCenter);
     topLayout->setContentsMargins(0,0,0,0);
     topArea->setLayout(topLayout);

     // 중간 영역
     QWidget* centerArea = new QWidget(this);

     // ip line
     QLabel* ipLabel = new QLabel("IP", centerArea);
     ipLabel->setStyleSheet("font-size:10px; color:#6A6A6A;");

     ipEdit = new QLineEdit("127.0.0.1", centerArea);
     ipEdit->setStyleSheet(R"(
        QLineEdit {
            border: none;
            background: transparent;
            font-size: 11.25px;
        }
    )");

     QFrame* ipLine = new QFrame(centerArea);
     ipLine->setFrameShape(QFrame::HLine);
     ipLine->setFrameShadow(QFrame::Plain);
     ipLine->setStyleSheet("color:#B0B0B0;");
     ipLine->setFixedHeight(1);

     // port line
     QLabel* portLabel = new QLabel("PORT", centerArea);
     portLabel->setStyleSheet("font-size:10px; color:4F4F4F;");

     portEdit = new QLineEdit("8080", centerArea);
     portEdit->setStyleSheet(R"(
        QLineEdit {
            border: none;
            background: transparent;
            font-size: 11.25px;
        }
    )");

     QFrame* portLine = new QFrame(centerArea);
     portLine->setFrameShape(QFrame::HLine);
     portLine->setFrameShadow(QFrame::Plain);
     portLine->setStyleSheet("color:#B0B0B0;");
     portLine->setFixedHeight(1);

     QVBoxLayout* centerLayout = new QVBoxLayout(centerArea);
     centerLayout->setContentsMargins(40,30,40,0);
     centerLayout->setSpacing(5);

     centerLayout->addWidget(ipLabel);
     centerLayout->addWidget(ipEdit);
     centerLayout->addWidget(ipLine);
     centerLayout->addSpacing(20);
     centerLayout->addWidget(portLabel);
     centerLayout->addWidget(portEdit);
     centerLayout->addWidget(portLine);


     // 하단 영역
    QWidget* bottomArea = new QWidget(this);

    connectBtn = new QPushButton("Connect", bottomArea);
    connectBtn->setFixedSize(75,27);
    connectBtn->setStyleSheet(R"(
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

    connect(connectBtn, &QPushButton::clicked,this,&ConnectWidget::OnConnectClicked);

    QVBoxLayout* bottomLayout = new QVBoxLayout(bottomArea);
    bottomLayout->addStretch();
    bottomLayout->addWidget(connectBtn, 0, Qt::AlignCenter);
    bottomLayout->addStretch();
    bottomLayout->setContentsMargins(0,0,0,0);
    bottomArea->setLayout(bottomLayout);

    // 전체 레이아웃
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(topArea);
    mainLayout->addWidget(centerArea);
    mainLayout->addWidget(bottomArea);
    mainLayout->setContentsMargins(0,0,0,0);
    mainLayout->setSpacing(0);

    setLayout(mainLayout);
}

// =========================================================================
void ConnectWidget::OnConnectClicked() {
    emit ConnectClicked();
}
QString ConnectWidget::ip() const {
    return ipEdit->text();
}
int ConnectWidget::port() const {
    return portEdit->text().toInt();
}
void ConnectWidget::ShowConnectSuccess() {
    auto ret = QMessageBox::information(
        this,
        "연결 성공",
        "서버에 성공적으로 연결되었습니다.",
        QMessageBox::Ok
        );
    if (ret == QMessageBox::Ok) {
        emit ConnectSuccess();   // 확인 눌렀을 때만 화면 전환
    }
}
void ConnectWidget::ShowConnectFail(const QString& reason) {
    QMessageBox::critical(this, "연결 실패", reason);
}

// void ConnectWidget::onConnectClicked() {
//     QTime now = QTime::currentTime();
//     qDebug() << "Connect 버튼 클릭 시간:" << now.toString("HH:mm:ss");

//     // 서버에 연결
//     client->connetToServer(ipEdit->text() , portEdit->text().toInt());
//     auto ret = QMessageBox::information(
//         this,
//         "연결 성공",
//         "서버에 성공적으로 연결되었습니다.",
//         QMessageBox::Ok
//         );
//     if (ret == QMessageBox::Ok) {
//         emit connectSuccess();   // 확인 눌렀을 때만 화면 전환
//     }
// }

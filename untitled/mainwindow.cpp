#include "Mainwindow.h"
#include <QIcon>
#include "connectpresenter.h"
#include "connectwidget.h"
#include "loginwidget.h"
#include "userlistwidget.h"
#include "chatwidget.h"
#include <QStackedWidget>
#include <QGuiApplication>
#include "ChatClient.h"

// MainWindow
//  ├─ QStackedWidget
//  │
//  ├─ ConnectWidget (View)
//  │     └─ ConnectPresenter
//  │           └─ ChatClient
//  │
//  ├─ LoginWidget (View)
//  │     └─ LoginPresenter
//  │
//  ├─ UserListWidget (View)
//  │     └─ UserListPresenter
//  │
//  └─ ChatWidget (View)
//        └─ ChatPresenter

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    // WPF: Icon
    setWindowIcon(QIcon(":/Resources/icon.ico"));
    setWindowTitle("AresTalk");

    // WPF: Width / Height + NoResize
    setFixedSize(300, 450);

    stack = new QStackedWidget(this);
    setCentralWidget(stack);
    client = new ChatClient(this);

    ShowConnectView();

  //   connectWidget = new ConnectWidget(this);
  //   loginWidget = new LoginWidget(this);
  //   userListWidget = new UserListWidget(this);
  //   chatWidget = new ChatWidget(this);

  //   stack->addWidget(connectWidget);
  //   stack->addWidget(loginWidget);
  //   stack->addWidget(userListWidget);
  //   stack->addWidget(chatWidget);



  //   // 서버와 연결 성공 시 로그인 페이지로
  //   connect(connectWidget, &ConnectWidget::connectSuccess, this, [=]() {
  //       stack->setCurrentIndex(1);
  //   });

  //   // 로그인 시 유저리스트 페이지로
  //   connect(loginWidget, &LoginWidget::loginClicked, this ,[=]() {
  //       stack->setCurrentIndex(2);
  //   });

  //   // 로그아웃 시 로그인 페이지로
  //   connect(userListWidget, &UserListWidget::logoutClicked, this ,[=]() {
  //       stack->setCurrentIndex(1);
  //   });

  //   // 다른 유저와 연결 시 채팅방으로
  //   connect(userListWidget, &UserListWidget::dubleClicked, this, [=](const QString& targetId) {
  //       chatWidget->setChatUser(targetId);
  //       stack->setCurrentIndex(3);
  //   });

  //   // 다른 유저의 연결 요청을 받아들였을 때
  //   connect(userListWidget, &UserListWidget::connectRequestReceived, this, [=](const QString& targetId) {
  //       chatWidget->setChatUser(targetId);
  //       stack->setCurrentIndex(3);
  //   });

  //   // 채팅방에서 뒤로가기 클릭 시 연결이 중단되고 유저리스트 페이지로
  //   connect(chatWidget, &ChatWidget::backClicked, this, [=]() {
  //       stack->setCurrentIndex(2);
  //   });

  //   // 상대방으로 부터 연결 종료 메세지가 왔을 때
  //   connect(chatWidget, &ChatWidget::connectRequestDenied, this, [=]() {
  //      stack->setCurrentIndex(2);
  //   });

}

void MainWindow::ShowConnectView() {
    ClearCurrentView();

    auto view = new ConnectWidget(this);
    connectPresenter = new ConnectPresenter(view, client, this);

    connect(view, &ConnectWidget::ConnectSuccess, this, &MainWindow::ShowLoginView);

    stack->addWidget(view);
    stack->setCurrentWidget(view);

    currentView = view;
}

void MainWindow::ShowLoginView() {

}

void MainWindow::ShowUserListView() {

}

void MainWindow::ShowChatView() {

}

void MainWindow::ClearCurrentView() {
    if (currentView) {
        stack->removeWidget(currentView);
        currentView->deleteLater();
        currentView = nullptr;
    }

    if (connectPresenter) { connectPresenter->deleteLater(); connectPresenter = nullptr; }
    if (loginPresenter) { loginPresenter->deleteLater();   loginPresenter = nullptr; }
    if (userListPresenter) { userListPresenter->deleteLater();userListPresenter = nullptr; }
    if (chatPresenter) { chatPresenter->deleteLater();    chatPresenter = nullptr; }
}



































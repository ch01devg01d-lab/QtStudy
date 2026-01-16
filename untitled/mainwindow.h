#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QMainWindow>

class QStackedWidget;
class ChatClient; // presenter 생성 시 필요
// Views
class ConnectWidget;
class LoginWidget;
class UserListWidget;
class ChatWidget;

// Presenters
class ConnectPresenter;
class LoginPresenter;
class UserListPresenter;
class ChatPresenter;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
private slots:
    void ShowConnectView();
    void ShowLoginView();
    void ShowUserListView();
    void ShowChatView();
private:
    void ClearCurrentView();
private:
    QStackedWidget* stack;
    ChatClient* client;

    // 현재 화면
    QWidget* currentView = nullptr;

    // Presenters
    ConnectPresenter* connectPresenter = nullptr;
    LoginPresenter* loginPresenter = nullptr;
    UserListPresenter* userListPresenter = nullptr;
    ChatPresenter* chatPresenter = nullptr;
};

#endif // MAINWINDOW_H

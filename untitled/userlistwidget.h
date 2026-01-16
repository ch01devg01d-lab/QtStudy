#ifndef USERLISTWIDGET_H
#define USERLISTWIDGET_H

#include <QWidget>
#include <QListWidget>
#include <QListWidgetItem>
class ChatClient;

class UserListWidget : public QWidget
{
    Q_OBJECT

public:
    explicit UserListWidget(ChatClient* client, QWidget *parent = nullptr);
private:
    ChatClient* client;
    QListWidget* list;
signals: // publisher
    void logoutClicked();
    void dubleClicked(const QString& targetId);
    void connectRequestReceived(const QString& targetId);
private slots: // subscribe
    void onLogoutClicked();
    void onDubleClicked(QListWidgetItem* item);
    void onUserListReceived(const QStringList& users);
    void onConnectRequestReceived(const QString& targetId);
};

#endif // USERLISTWIDGET_H

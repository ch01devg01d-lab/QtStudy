#ifndef CHATWIDGET_H
#define CHATWIDGET_H

#include <QWidget>
#include <QVBoxLayout>
#include <QScrollArea>
#include <QLineEdit>
#include <QPushButton>
#include <QScrollArea>

class ChatClient;

class ChatWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ChatWidget(ChatClient* client, QWidget *parent = nullptr);
    void setChatUser(const QString& userName);

signals:
    void backClicked();
    void connectRequestDenied();

private slots:
    void onFileBtnClicked();
    void onBackClicked();
    void onSendMessage();
    void addMessage(const QString& msg, bool isMine);
    void onMessageReceived(const QString& msg);
    void onFileReceived(const QString& fileName, const QString& filePath);
    void onConnectRequestDenied(const QString& targetId);
private:
    ChatClient* client;

    QWidget* chatArea;
    QVBoxLayout* chatLayout;
    QLineEdit* messageEdit;
    QString targetUser;
    QScrollArea* scrollArea;
};

#endif // CHATWIDGET_H

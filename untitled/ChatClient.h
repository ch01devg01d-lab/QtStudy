#ifndef CHATCLIENT_H
#define CHATCLIENT_H

#include <QObject>
#include <QTcpSocket>
#include <QFile>
#include <QStringBuilder>

class ChatClient : public QObject {
    Q_OBJECT
public:
    explicit ChatClient(QObject* parent = nullptr);

    void connetToServer(const QString& ip, quint16 port);

    void sendLogin(const QString& id);
    void sendConnectRequest(const QString& targetId);
    void sendChat(const QString& message);
    void sendDisconnect(const QString& targetId);
    void sendLogout();
    void sendFile(const QString& filePath);
signals:
    void ConnectSuccess();
    void ConnectFailed(const QString& reason);
    void messageReceived(const QString& msg);
    void userListReceived(const QStringList& users);
    void connectRequestReceived(const QString& user);
    void connectRequestDenied(const QString& user);
    void receiveError(const QString& error);
    void fileReceived(const QString& fileName, const QString& filePath);
private slots:
    void onReadyRead();
    void onDisconnected();
private:
    void handleMessage(const QString& msg);
    void cleanup();
private:
    QTcpSocket socket;
    QString recvBuffer;

    bool receivingFile = false;
    QString currentFileName;
    QString savedFilePath;
    qint64 remainingFileSize = 0;
    QFile* file = nullptr;
};

#endif // CHATCLIENT_H

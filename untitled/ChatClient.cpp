#include "ChatClient.h"
#include <QDir>
#include <QStandardPaths>

ChatClient::ChatClient(QObject* parent): QObject(parent) {
    connect(&socket, &QTcpSocket::readyRead,this,&ChatClient::onReadyRead);
    connect(&socket, &QTcpSocket::disconnected, this, &ChatClient::onDisconnected);
}

void ChatClient::sendLogin(const QString& id) {
    socket.write(QString("LOGIN %1\n").arg(id).toUtf8());
}
void ChatClient::sendConnectRequest(const QString& targetId) {
    socket.write(QString("CONNECT %2\n").arg(targetId).toUtf8());
}
void ChatClient::sendChat(const QString& message) {
    socket.write(QString("MSG %1\n").arg(message).toUtf8());
}
void ChatClient::sendDisconnect(const QString& targetId) {
    socket.write(QString("DISCONNECT %1\n").arg(targetId).toUtf8());
}
void ChatClient::sendLogout() {
    socket.write("LOGOUT\n");
    cleanup();
}

/// 파일 전송
void ChatClient::sendFile(const QString& filePath) {
    QFileInfo fi(filePath);
    QString header = QString("FILE %1 %2\n").arg(fi.fileName()).arg(fi.size());
    socket.write(header.toUtf8());
    socket.flush();

    QFile f(filePath);
    if (!f.open(QIODevice::ReadOnly)) {
        qDebug() << "파일 열기 실패";
        return;
    }

    const qint64 chunkSize = 4096;

    while(!f.atEnd()) {
        QByteArray chunk = f.read(chunkSize);
        socket.write(chunk);
        socket.waitForBytesWritten();
    }
}

void ChatClient::connetToServer(const QString& ip, quint16 port) {
    // 연결 성공 시
    connect(&socket, &QTcpSocket::connected, this, &ChatClient::connectSuccess);
    // 연결 실패 시
    connect(&socket, &QTcpSocket::errorOccurred, this, [this](QAbstractSocket::SocketError) {
        emit connectFailed(socket.errorString());
    });
    socket.connectToHost(ip, port);
}

void ChatClient::onReadyRead() {
    QByteArray data = socket.readAll();
    int offset = 0;

    while(offset<data.size()) {
        // 파일 읽기 중
        if (receivingFile) {
            qint64 toWrite = qMin(
                remainingFileSize,
                static_cast<qint64>(data.size()-offset));

            // toWrite 읽을 값
            // offset 기록 값
            file->write(data.mid(offset,toWrite));
            remainingFileSize -= toWrite;
            offset += toWrite;

            // 파일받기 완료
            if(remainingFileSize == 0) {
                file->close();
                emit fileReceived(currentFileName, savedFilePath);
                delete file;
                file = nullptr;
                receivingFile = false;
                currentFileName.clear();
            }
            // 일반 메세지
        } else {
            recvBuffer += QString::fromUtf8(data.mid(offset));
            offset = data.size();

            while(true) {
                int newlineIndex = recvBuffer.indexOf('\n');
                if (newlineIndex < 0) break;

                QString line = recvBuffer.left(newlineIndex).trimmed();
                recvBuffer.remove(0, newlineIndex +1);
                handleMessage(line);
            }
        }
    }
}

void ChatClient::onDisconnected() {
  cleanup();
}

void ChatClient::handleMessage(const QString& msg) {
    if (msg.startsWith("FILE ")) {
        if (receivingFile) return;

        QStringList parts =msg.split(' ');
        if(parts.size() != 3) throw std::runtime_error("Invalid FILE header");

        currentFileName = parts[1];
        remainingFileSize = parts[2].toLongLong();

        QString saveDir = QStandardPaths::writableLocation(
                              QStandardPaths::DocumentsLocation
                              ) + "/ChatFiles";

        QDir().mkpath(saveDir);
        savedFilePath = saveDir = "/" + currentFileName;

        file = new QFile(savedFilePath);
        file->open(QIODevice::WriteOnly);

        receivingFile = true;
    } else if (msg.startsWith("CONNECT with ")) {
        emit connectRequestReceived(msg.mid(13).trimmed());
    } else if (msg.startsWith("DISCONNECT with ")) {
        emit connectRequestDenied(msg.mid(16).trimmed());
    } else if (msg == "USER_LIST" || msg.startsWith("USER_LIST")) {
        QString data = msg.length() > 10 ? msg.mid(10).trimmed() : "";
        QStringList users = data.isEmpty() ? QStringList() : data.split('|');
        emit userListReceived(users);
    } else {
        emit messageReceived(msg);
    }
}
void ChatClient::cleanup() {
    socket.close();
    if(file) {
        file->close();
        delete file;
        file = nullptr;
    }
}

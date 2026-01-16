#ifndef CONNECTWIDGET_H
#define CONNECTWIDGET_H

#include <QWidget>
#include <QLineEdit>
#include "IConnectView.h"

// View 구현부

class QPushButton;
class ChatClient;

class ConnectWidget : public QWidget ,public IConnectView
{
    Q_OBJECT

public:
    explicit ConnectWidget(QWidget *parent = nullptr);
signals:
    void ConnectClicked();
    void ConnectSuccess();
    // void connectRequested(const QString& ip, int port);
private slots:
    void OnConnectClicked();
public:
    QString ip() const override;
    int port() const override;
    void ShowConnectSuccess() override;
    void ShowConnectFail(const QString&) override;
private:
    // ChatClient* client;
    QPushButton* connectBtn;
    QLineEdit* ipEdit;
    QLineEdit* portEdit;

#endif // CONNECTWIDGET_H
};

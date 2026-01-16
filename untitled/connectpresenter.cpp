#include "connectpresenter.h"

ConnectPresenter::ConnectPresenter(
    IConnectView* view,
    ChatClient* client,
    QObject* parent
    ) : QObject(parent), view(view), client(client)
{
    // View → Presenter
    connect(dynamic_cast<QObject*>(view),
            SIGNAL(ConnectClicked),
            this,
            SLOT(OnConnectClicked()));

    // 연결 성공 시 메세지 박스
    connect(client, &ChatClient::ConnectSuccess, this, &ConnectPresenter::OnConnectSuccess);
    // 연결 실패 시 메세지 박스
    connect(client, &ChatClient::ConnectFailed, this, &ConnectPresenter::OnConnectFailed);
}

void ConnectPresenter::OnConnectClicked() {
    QString ip = view->ip();
    int port = view->port();

    if (ip.isEmpty() || port <= 0) {
        view->ShowConnectFail("IP 또는 PORT를 확인하세요.");
        return;
    }
    // 서버 연결
    client->connetToServer(ip, port);
}

void ConnectPresenter::OnConnectSuccess() {
    view->ShowConnectSuccess();
}

void ConnectPresenter::OnConnectFailed(const QString& err) {
    view->ShowConnectFail(err);
}

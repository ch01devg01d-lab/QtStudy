#ifndef CONNECTPRESENTER_H
#define CONNECTPRESENTER_H

#include <QObject>
#include "ChatClient.h"
#include "IConnectView.h"

// 로직 담당 : UI가 무엇인지 몰라야함.
// Presenter가 View를 인터페이스로만 바라보게 함으로써
// UI 변경과 로직 변경을 완전히 분리
/// 입력값 판단
/// 상태 전이 결정
/// 무엇을 보여줄지 결정
class ConnectPresenter: public QObject {
    Q_OBJECT
public:
    ConnectPresenter(
        IConnectView* view,
        ChatClient* client,
        QObject* parent = nullptr
        );

private slots:
    void OnConnectClicked();
    void OnConnectSuccess();
    void OnConnectFailed(const QString& err);
private:
    IConnectView* view;
    ChatClient* client;
};

#endif // CONNECTPRESENTER_H

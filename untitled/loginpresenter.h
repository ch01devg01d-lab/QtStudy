#ifndef LOGINPRESENTER_H
#define LOGINPRESENTER_H

#include <QObject>
#include "ILoginView.h"
#include "ChatClient.h"

class LoginPresenter: public QObject
{
public:
    LoginPresenter(
        ILoginView* view,
        ChatClient* client,
        QObject* parent = nullptr
        );
private:
    void OnLoginClicked();
private:
    ILoginView* view;
    ChatClient* client;
};

#endif // LOGINPRESENTER_H

#include "loginpresenter.h"

LoginPresenter::LoginPresenter(
    ILoginView* view,
    ChatClient* client,
    QObject* parent
    ) : QObject(parent), view(view), client(client)
{
    // View → Presenter
    connect(dynamic_cast<QObject*>(view),
            SIGNAL(LoginClicked),
            this,
            SLOT(OnLoginClicked()));
}

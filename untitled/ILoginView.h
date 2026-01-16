#ifndef ILOGINVIEW_H
#define ILOGINVIEW_H

#include <QString>
class ILoginView {
public:
    virtual ~ILoginView() = default;

    virtual QString nickname() const = 0;

signals:
    virtual void LoginClicked() = 0;
};

#endif // ILOGINVIEW_H

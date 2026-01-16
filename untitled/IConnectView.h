#ifndef ICONNECTVIEW_H
#define ICONNECTVIEW_H

#include <QString>

// View Interface
class IConnectView {
public:
    virtual ~IConnectView() = default;

    virtual QString ip() const = 0;
    virtual int port() const = 0;

    virtual void ShowConnectSuccess() = 0;
    virtual void ShowConnectFail(const QString& reason) = 0;
 };

#endif // ICONNECTVIEW_H

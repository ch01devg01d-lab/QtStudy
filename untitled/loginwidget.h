#ifndef LOGINWIDGET_H
#define LOGINWIDGET_H

#include <QWidget>
#include <ILoginView.h>

class QPushButton;
class QLineEdit;

class LoginWidget : public QWidget, public ILoginView
{
    Q_OBJECT

public:
    explicit LoginWidget(QWidget *parent = nullptr);
    QString nickname() const override;
signals:
    void LoginClicked() override;

private slots:
    void OnLoginClicked();

private:
    QLineEdit* nicknameEdit;
    QPushButton* loginBtn;
};

#endif // LOGINWIDGET_H

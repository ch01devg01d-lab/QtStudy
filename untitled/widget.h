#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QPushButton>
#include <QCheckBox>
#include <QButtonGroup>

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

private:
    QPushButton *btn;
    QCheckBox *cb;
    QString str;

    QButtonGroup *chk_group[2];
    QCheckBox *exclusive[3];
    QCheckBox *non_exclusive[3];

private slots:
    void slot_btn();
    void chkChanged();
};
#endif // WIDGET_H

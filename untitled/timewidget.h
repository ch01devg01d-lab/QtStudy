#ifndef TIMEWIDGET_H
#define TIMEWIDGET_H

#include <QWidget>

class QTimeEdit;

class TimeWidget : public QWidget
{
    Q_OBJECT
public:
    explicit TimeWidget(QWidget *parent = nullptr);

private:
    QTimeEdit* timeEdit;
};

#endif // TIMEWIDGET_H

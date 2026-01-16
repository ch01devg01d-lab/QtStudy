#ifndef CUSTOM_SLIDER_WIDGET_H
#define CUSTOM_SLIDER_WIDGET_H

#include <QWidget>

namespace Ui {
class CustomSliderWidget;
}

class CustomSliderWidget : public QWidget
{
    Q_OBJECT

public:
    explicit CustomSliderWidget(QWidget *parent = nullptr);
    ~CustomSliderWidget();

private:
    Ui::CustomSliderWidget *ui;
};

#endif // CUSTOM_SLIDER_WIDGET_H

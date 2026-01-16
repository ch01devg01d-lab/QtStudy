
#include "custom_slider_widget.h"
#include "ui_custom_slider_widget.h"

CustomSliderWidget::CustomSliderWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::CustomSliderWidget)
{
    ui->setupUi(this);
}

CustomSliderWidget::~CustomSliderWidget()
{
    delete ui;
}

#include "combowidget.h"
#include <QComboBox>
#include <QVBoxLayout>

ComboWidget::ComboWidget(QWidget *parent)
    : QWidget{parent}
{
    QComboBox* combo = new QComboBox(this);

    combo->addItem("Apple");
    combo->addItem("Banana");
    combo->addItem("Orange");

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addWidget(combo);

    setLayout(layout);

    resize(200,100);
}

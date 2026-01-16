#include "widget.h"
#include <QDebug>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
{
    setFixedSize(300,200);

    str = QString("Hello World");
    btn = new QPushButton(str, this);
    cb = new QCheckBox("P&rogramming", this);
    btn->setGeometry(10,10,120,30);
    cb->setGeometry(10,40,120,30);

    connect(btn, &QPushButton::clicked, this, &Widget::slot_btn);

    QString str1[3] = {"Game", "Office", "Develop"};
    QString str2[3] = {"Programming", "Q&t", "O&S"};

    int xpos = 10;
    int ypos = 90;

    chk_group[0] = new QButtonGroup(this);
    chk_group[1] = new QButtonGroup(this);

    for (int i = 0; i < 3; ++i) {
        exclusive[i] = new QCheckBox(str1[i], this);
        exclusive[i]->setGeometry(xpos, ypos, 100, 30);
        chk_group[0]->addButton(exclusive[i]);

        non_exclusive[i] = new QCheckBox(str2[i], this);
        non_exclusive[i]->setGeometry(xpos+120, ypos, 100, 30);
        chk_group[1]->addButton(exclusive[i]);

        connect(exclusive[i], SIGNAL(clicked()), this, SLOT(chkChanged()));

        ypos += 30;
    }

    chk_group[0]->setExclusive(true);
    chk_group[1]->setExclusive(false);
}

void Widget::slot_btn() {
    qDebug() << "Hello World button cliecked!!";
}

void Widget::chkChanged() {
    qDebug("checkbox selected");
}

Widget::~Widget() {}

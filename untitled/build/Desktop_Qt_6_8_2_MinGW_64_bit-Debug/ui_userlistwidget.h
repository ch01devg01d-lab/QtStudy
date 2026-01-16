/********************************************************************************
** Form generated from reading UI file 'userlistwidget.ui'
**
** Created by: Qt User Interface Compiler version 6.8.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_USERLISTWIDGET_H
#define UI_USERLISTWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_UserListWidget
{
public:

    void setupUi(QWidget *UserListWidget)
    {
        if (UserListWidget->objectName().isEmpty())
            UserListWidget->setObjectName("UserListWidget");
        UserListWidget->resize(400, 760);

        retranslateUi(UserListWidget);

        QMetaObject::connectSlotsByName(UserListWidget);
    } // setupUi

    void retranslateUi(QWidget *UserListWidget)
    {
        UserListWidget->setWindowTitle(QCoreApplication::translate("UserListWidget", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class UserListWidget: public Ui_UserListWidget {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_USERLISTWIDGET_H

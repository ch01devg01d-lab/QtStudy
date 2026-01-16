/********************************************************************************
** Form generated from reading UI file 'windowsmonitor.ui'
**
** Created by: Qt User Interface Compiler version 6.8.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_WINDOWSMONITOR_H
#define UI_WINDOWSMONITOR_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_WindowsMonitor
{
public:

    void setupUi(QWidget *WindowsMonitor)
    {
        if (WindowsMonitor->objectName().isEmpty())
            WindowsMonitor->setObjectName("WindowsMonitor");
        WindowsMonitor->resize(400, 300);

        retranslateUi(WindowsMonitor);

        QMetaObject::connectSlotsByName(WindowsMonitor);
    } // setupUi

    void retranslateUi(QWidget *WindowsMonitor)
    {
        WindowsMonitor->setWindowTitle(QCoreApplication::translate("WindowsMonitor", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class WindowsMonitor: public Ui_WindowsMonitor {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_WINDOWSMONITOR_H

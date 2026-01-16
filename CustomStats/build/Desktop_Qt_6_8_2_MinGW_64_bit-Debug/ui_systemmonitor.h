/********************************************************************************
** Form generated from reading UI file 'systemmonitor.ui'
**
** Created by: Qt User Interface Compiler version 6.8.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SYSTEMMONITOR_H
#define UI_SYSTEMMONITOR_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_SystemMonitor
{
public:

    void setupUi(QWidget *SystemMonitor)
    {
        if (SystemMonitor->objectName().isEmpty())
            SystemMonitor->setObjectName("SystemMonitor");
        SystemMonitor->resize(400, 300);

        retranslateUi(SystemMonitor);

        QMetaObject::connectSlotsByName(SystemMonitor);
    } // setupUi

    void retranslateUi(QWidget *SystemMonitor)
    {
        SystemMonitor->setWindowTitle(QCoreApplication::translate("SystemMonitor", "Form", nullptr));
    } // retranslateUi

};

namespace Ui {
    class SystemMonitor: public Ui_SystemMonitor {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SYSTEMMONITOR_H

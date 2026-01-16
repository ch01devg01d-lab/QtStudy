#include "widget.h"
#include "Mainwindow.h"
#include <QApplication>
#include "combowidget.h"
#include "commandlinkwidget.h"
#include "connectwidget.h"
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    // ComboWidget w;
    // w.setWindowTitle("QComboBox Test");
    // w.show();

    MainWindow w;
    w.setWindowTitle("AresTalk");
    w.show();
    return a.exec();
}

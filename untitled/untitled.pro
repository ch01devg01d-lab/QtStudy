QT       += core gui network

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    ChatClient.cpp \
    chatwidget.cpp \
    combowidget.cpp \
    commandlinkwidget.cpp \
    connectpresenter.cpp \
    connectwidget.cpp \
    loginpresenter.cpp \
    loginwidget.cpp \
    main.cpp \
    mainwindow.cpp \
    timewidget.cpp \
    userlistwidget.cpp \
    widget.cpp

HEADERS += \
    ChatClient.h \
    IConnectView.h \
    ILoginView.h \
    chatwidget.h \
    combowidget.h \
    commandlinkwidget.h \
    connectpresenter.h \
    connectwidget.h \
    loginpresenter.h \
    loginwidget.h \
    mainwindow.h \
    timewidget.h \
    userlistwidget.h \
    widget.h

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

FORMS += \
    chatwidget.ui \
    connectwidget.ui \
    loginwidget.ui \
    mainwindow.ui \
    userlistwidget.ui

RESOURCES += \
    resources.qrc

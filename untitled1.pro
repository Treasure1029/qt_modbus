QT       += core gui serialport

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    dcpower_page.cpp \
    keypaddialog.cpp \
    main.cpp \
    mainwindow.cpp \
    modbus_page.cpp

HEADERS += \
    dcpower_page.h \
    keypaddialog.h \
    mainwindow.h \
    modbus_page.h

FORMS += \
    dcpower_page.ui \
    keypaddialog.ui \
    mainwindow.ui \
    modbus_page.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

QTPLUGIN += qlinuxfb

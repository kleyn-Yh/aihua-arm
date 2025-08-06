QT       += core gui
QT       += network xml
QT       += sql

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    hiswindow.cpp \
    keyboard.cpp \
    main.cpp \
    mainwindow.cpp \
    opswindow.cpp \
    setwindow.cpp

HEADERS += \
    hiswindow.h \
    keyboard.h \
    mainwindow.h \
    opswindow.h \
    setwindow.h

FORMS += \
    hiswindow.ui \
    keyboard.ui \
    mainwindow.ui \
    opswindow.ui \
    setwindow.ui

INCLUDEPATH += /opt/mqtt/mosquitto/usr/local/include
LIBS += -L/opt/mqtt/mosquitto/usr/local/lib -lmosquitto
LIBS += -L/opt/mqtt/openssl/lib -lssl -lcrypto

INCLUDEPATH += $$PWD
INCLUDEPATH += $$PWD/APP

include ($$PWD/APP/app.pri)
include ($$PWD/httpserver/httpserver.pri)

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

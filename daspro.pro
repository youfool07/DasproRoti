QT += core gui widgets

CONFIG += c++17

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    bakery_logic.cpp

HEADERS += \
    mainwindow.h \
    bakery_logic.h

FORMS += \
    mainwindow.ui

RESOURCES += \
    resources.qrc

RC_FILE = app_icon.rc

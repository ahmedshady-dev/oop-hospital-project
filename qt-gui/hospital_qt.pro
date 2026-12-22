QT += widgets

CONFIG += c++17

TEMPLATE = app
TARGET = hospital_qt

SOURCES += \
    main.cpp \
    person.cpp \
    hospital.cpp \
    addpersondialog.cpp \
    mainwindow.cpp

HEADERS += \
    person.h \
    hospital.h \
    addpersondialog.h \
    mainwindow.h

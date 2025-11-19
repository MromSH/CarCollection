QT += core gui widgets

CONFIG += c++17

SOURCES += \
    interface/mainwindow.cpp \
    main.cpp \
    realisation/Car.cpp \
    realisation/RCCar.cpp \
    realisation/CarCollection.cpp \
    interface/Console.cpp

HEADERS += \
    interface/mainwindow.h \
    realisation/Car.h \
    realisation/RCCar.h \
    realisation/CarCollection.h \
    interface/Console.h

CONFIG += console

TARGET = CarCollection
TEMPLATE = app

CONFIG += debug
CONFIG -= app_bundle

QMAKE_CXXFLAGS += -std=c++17

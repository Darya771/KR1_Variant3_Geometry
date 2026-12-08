QT += widgets
CONFIG += c++17
TEMPLATE = app
TARGET = KR1_Variant3_Geometry
SOURCES += main.cpp mainwindow.cpp
HEADERS += mainwindow.h
FORMS += mainwindow.ui
win32-msvc*: QMAKE_CXXFLAGS += /utf-8

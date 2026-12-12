TEMPLATE = lib
QT += widgets
CONFIG += shared
TARGET = ae_apresentacao_gui
include(componentes.pri)

DEFINES += AE_CONSTRUINDO_APRESENTACAO
LIBS += -L"$$DESTDIR" -lae_negocio
SOURCES += ../src/gui/mainwindow.cpp
HEADERS += ../src/gui/mainwindow.hpp
FORMS += ../src/gui/mainwindow.ui

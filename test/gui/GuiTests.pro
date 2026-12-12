TEMPLATE = app
QT += widgets testlib
CONFIG += console
CONFIG -= app_bundle
TARGET = testeGui
include(../../qt/componentes.pri)

SOURCES += test_gui.cpp
LIBS += -L"$$DESTDIR" -lae_apresentacao_gui -lae_negocio -lae_dados

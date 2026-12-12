# Testes de aceitacao da GUI (QtTest): usam o componente de apresentacao e o de negocio reais
# e dublês apenas para as portas de saida.
include(../../qt/comum.pri)
QT += core gui widgets testlib
CONFIG += console
CONFIG -= app_bundle
TEMPLATE = app
TARGET = testeGui
SOURCES += test_gui.cpp
INCLUDEPATH += $$PWD/../../src $$PWD/../../src/gui
LIBS += -L$$DESTDIR -lae_apresentacao_gui -lae_negocio -lae_dados
unix: QMAKE_RPATHDIR += $$DESTDIR

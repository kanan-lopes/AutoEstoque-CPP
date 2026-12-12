# Executavel da GUI: raiz de composicao (injeta dados -> negocio -> apresentacao).
include(comum.pri)
TEMPLATE = app
QT += core gui widgets
TARGET = AutoEstoqueQt
SOURCES += main.cpp
INCLUDEPATH += $$PWD/../src
LIBS += -L$$DESTDIR -lae_apresentacao_gui -lae_negocio -lae_dados
unix: QMAKE_RPATHDIR += $$DESTDIR

TEMPLATE = app
QT += widgets
CONFIG -= app_bundle
TARGET = AutoEstoqueQt
include(componentes.pri)

SOURCES += main_sqlite.cpp
LIBS += -L"$$DESTDIR" -lae_apresentacao_gui -lae_negocio -lae_dados

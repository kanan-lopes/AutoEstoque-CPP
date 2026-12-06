QT += core gui widgets testlib
CONFIG += c++17 console
CONFIG -= app_bundle
TEMPLATE = app
TARGET = testeGui

DESTDIR = $$clean_path($$PWD/../../bin)

SOURCES += \
    test_gui.cpp \
    ../../src/gui/mainwindow.cpp \
    ../../src/ServicoReposicaoImpl.cpp \
    ../../src/bib.cpp

HEADERS += \
    ../../include/IServicoReposicao.hpp \
    ../../include/IConsultaFiliais.hpp \
    ../../include/IEnvioPedidos.hpp \
    ../../include/TiposDominio.hpp \
    ../../src/gui/mainwindow.hpp \
    ../../src/bib.hpp

FORMS += ../../src/gui/mainwindow.ui
INCLUDEPATH += ../../include ../../src ../../src/gui .

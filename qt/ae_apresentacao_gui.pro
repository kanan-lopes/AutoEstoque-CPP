# Componente 3/3 - APRESENTACAO (GUI Qt Widgets). Depende so das interfaces de negocio.
include(comum.pri)
TEMPLATE = lib
CONFIG += shared unversioned_libname unversioned_soname
QT += core gui widgets
TARGET = ae_apresentacao_gui
DEFINES += AE_CONSTRUINDO_APRESENTACAO
INCLUDEPATH += $$PWD/../src $$PWD/../src/gui
SOURCES += $$PWD/../src/gui/mainwindow.cpp
HEADERS += $$PWD/../src/gui/mainwindow.hpp $$files($$PWD/../include/*.hpp)
FORMS += $$PWD/../src/gui/mainwindow.ui
# MainWindow chama IServicoReposicao::criar (fabrica do componente de negocio).
LIBS += -L$$DESTDIR -lae_negocio

# Componente 2/3 - NEGOCIO: servicos de reposicao e estoque, politica (IoC), Composite.
include(comum.pri)
TEMPLATE = lib
CONFIG += shared unversioned_libname unversioned_soname
CONFIG -= qt
TARGET = ae_negocio
DEFINES += AE_CONSTRUINDO_NEGOCIO
INCLUDEPATH += $$PWD/../src/negocio
SOURCES += $$files($$PWD/../src/negocio/*.cpp)
HEADERS += $$files($$PWD/../src/negocio/*.hpp) $$files($$PWD/../include/*.hpp)

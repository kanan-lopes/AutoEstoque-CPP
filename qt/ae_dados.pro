# Componente 1/3 - DADOS: SQLite + Data Mappers + Singleton + Abstract Factory.
include(comum.pri)
TEMPLATE = lib
CONFIG += shared unversioned_libname unversioned_soname
CONFIG -= qt
TARGET = ae_dados
DEFINES += AE_CONSTRUINDO_DADOS
INCLUDEPATH += $$PWD/../src/dados
SOURCES += $$files($$PWD/../src/dados/*.cpp)
HEADERS += $$files($$PWD/../src/dados/*.hpp) $$files($$PWD/../include/*.hpp)
LIBS += -lsqlite3
unix: LIBS += -lpthread

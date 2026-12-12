# Componente 1/3 - DADOS: SQLite + Data Mappers + Singleton + Abstract Factory.
include(comum.pri)
TEMPLATE = lib
CONFIG += shared unversioned_libname unversioned_soname
CONFIG -= qt
TARGET = ae_dados
DEFINES += AE_CONSTRUINDO_DADOS SQLITE_THREADSAFE=1 SQLITE_OMIT_LOAD_EXTENSION
INCLUDEPATH += $$PWD/../src/dados $$PWD/../third_party/sqlite
SOURCES += $$files($$PWD/../src/dados/*.cpp) $$PWD/../third_party/sqlite/sqlite3.c
HEADERS += $$files($$PWD/../src/dados/*.hpp) $$files($$PWD/../include/*.hpp)
QMAKE_CFLAGS += -w
unix: LIBS += -lpthread

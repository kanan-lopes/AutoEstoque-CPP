TEMPLATE = lib
QT -= core gui
CONFIG += shared
TARGET = ae_dados
include(componentes.pri)

DEFINES += AE_CONSTRUINDO_DADOS SQLITE_THREADSAFE=1 SQLITE_OMIT_LOAD_EXTENSION
INCLUDEPATH += ../third_party/sqlite
SOURCES += $$files(../src/dados/*.cpp) ../third_party/sqlite/sqlite3.c
unix: LIBS += -lpthread

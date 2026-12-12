TEMPLATE = lib
QT -= core gui
CONFIG += shared
TARGET = ae_dados
include(componentes.pri)

DEFINES += AE_CONSTRUINDO_DADOS
SOURCES += $$files(../src/dados/*.cpp)

SQLITE_INCLUDE_DIR = $$(SQLITE_INCLUDE_DIR)
SQLITE_LIB_DIR = $$(SQLITE_LIB_DIR)
!isEmpty(SQLITE_INCLUDE_DIR): INCLUDEPATH += "$$SQLITE_INCLUDE_DIR"
!isEmpty(SQLITE_LIB_DIR): LIBS += -L"$$SQLITE_LIB_DIR"
LIBS += -lsqlite3

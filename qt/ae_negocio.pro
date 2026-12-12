TEMPLATE = lib
QT -= core gui
CONFIG += shared
TARGET = ae_negocio
include(componentes.pri)

DEFINES += AE_CONSTRUINDO_NEGOCIO
SOURCES += $$files(../src/negocio/*.cpp)

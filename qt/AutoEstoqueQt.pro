QT += core gui widgets
CONFIG += c++17
TEMPLATE = app
TARGET = AutoEstoqueQt

DESTDIR = $$clean_path($$PWD/../bin)

SOURCES += \
    main.cpp \
    ../src/gui/mainwindow.cpp \
    ../src/demo/SimulacaoReposicao.cpp \
    ../src/ServicoReposicaoImpl.cpp

HEADERS += \
    ../include/IServicoReposicao.hpp \
    ../include/IConsultaFiliais.hpp \
    ../include/IEnvioPedidos.hpp \
    ../include/TiposDominio.hpp \
    ../src/gui/mainwindow.hpp \
    ../src/demo/SimulacaoReposicao.hpp

FORMS += ../src/gui/mainwindow.ui
INCLUDEPATH += ../include ../src ../src/gui ../src/demo
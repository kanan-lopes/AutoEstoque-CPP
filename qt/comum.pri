# Configuracao comum dos componentes do AutoEstoque (qmake).
CONFIG += c++17 warn_on
DESTDIR = $$clean_path($$PWD/../bin)
INCLUDEPATH += $$PWD/../include
OBJECTS_DIR = $$OUT_PWD/obj
MOC_DIR = $$OUT_PWD/moc
UI_DIR = $$OUT_PWD/ui
unix: QMAKE_LFLAGS += -Wl,-rpath,\'\$\$ORIGIN\'

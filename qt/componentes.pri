CONFIG += c++17
DESTDIR = $$clean_path($$PWD/../bin)
INCLUDEPATH += $$PWD/../include $$PWD/../src
unix: QMAKE_RPATHDIR += $$DESTDIR
OBJECTS_DIR = .obj/$$TARGET
MOC_DIR = .moc/$$TARGET
UI_DIR = .ui/$$TARGET

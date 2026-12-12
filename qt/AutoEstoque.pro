# Projeto raiz (abra este no Qt Creator): 3 bibliotecas + executavel da GUI + testes da GUI.
TEMPLATE = subdirs
CONFIG += ordered
SUBDIRS += ae_dados.pro ae_negocio.pro ae_apresentacao_gui.pro AutoEstoqueQt.pro \
           ../test/gui/GuiTests.pro

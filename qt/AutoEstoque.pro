TEMPLATE = subdirs
SUBDIRS += dados negocio apresentacao aplicativo testes

dados.file = ae_dados.pro
negocio.file = ae_negocio.pro
apresentacao.file = ae_apresentacao_gui.pro
apresentacao.depends = negocio
aplicativo.file = AutoEstoqueQt.pro
aplicativo.depends = dados negocio apresentacao
testes.file = ../test/gui/GuiTests.pro
testes.depends = dados negocio apresentacao

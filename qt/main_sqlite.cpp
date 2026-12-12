#include "IFabricaDados.hpp"
#include "gui/mainwindow.hpp"

#include <QApplication>
#include <QDir>
#include <QMessageBox>
#include <exception>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    const QString caminho = qEnvironmentVariable(
        "AUTOESTOQUE_DB", QDir(app.applicationDirPath()).filePath("autoestoque.db"));

    try {
        auto fabrica = autoestoque::IFabricaDados::criarSqlite(caminho.toStdString());
        auto ofertas = fabrica->criarOfertaRepositorio();
        auto pedidos = fabrica->criarPedidoRepositorio();
        if (ofertas->consultar("SSD480").empty()) {
            ofertas->salvar("SSD480", {"FILIAL-A", 4.0, 8});
            ofertas->salvar("SSD480", {"FILIAL-B", 12.0, 20});
            ofertas->salvar("SSD480", {"FILIAL-C", 5.0, 2});
        }
        autoestoque::MainWindow janela(*ofertas, *pedidos);
        janela.setWindowTitle("AutoEstoque - Reposição Inteligente");
        janela.show();
        return app.exec();
    } catch (const std::exception& erro) {
        QMessageBox::critical(nullptr, "AutoEstoque", QString::fromUtf8(erro.what()));
        return 1;
    }
}

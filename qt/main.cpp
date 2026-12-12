/*!
 * \file main.cpp
 * \brief Executável da GUI: raiz de composição das três camadas.
 *
 * Banco: variável de ambiente AUTOESTOQUE_DB ou "autoestoque.db" ao lado do executável.
 * Na primeira execução, semeia as filiais de demonstração do SKU SSD480.
 */
#include <QApplication>
#include <QCoreApplication>
#include <QString>

#include <cstdlib>

#include "IFabricaDados.hpp"
#include "gui/mainwindow.hpp"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    const char* env = std::getenv("AUTOESTOQUE_DB");
    const QString caminho = env ? QString::fromLocal8Bit(env)
                                : QCoreApplication::applicationDirPath() + "/autoestoque.db";

    // Camada de dados.
    auto fabrica = autoestoque::IFabricaDados::criarSqlite(caminho.toStdString());
    auto ofertas = fabrica->criarOfertaRepositorio();
    auto pedidos = fabrica->criarPedidoRepositorio();
    if (ofertas->consultar("SSD480").empty()) {
        ofertas->salvar("SSD480", {"FILIAL-A", 4.0, 8});
        ofertas->salvar("SSD480", {"FILIAL-B", 12.0, 9});
        ofertas->salvar("SSD480", {"FILIAL-C", 6.0, 2});
    }

    // Camada de apresentação, com as portas de saída (dados) injetadas.
    autoestoque::MainWindow janela(*ofertas, *pedidos);
    janela.setWindowTitle("AutoEstoque - Reposição Inteligente");
    janela.show();
    return app.exec();
}

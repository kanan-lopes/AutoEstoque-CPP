#include "gui/mainwindow.hpp"
#include "demo/SimulacaoReposicao.hpp"

#include <QApplication>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    autoestoque::ConsultaFiliaisDemo consulta;
    autoestoque::EnvioPedidosDemo envio;

    autoestoque::MainWindow janela(consulta, envio);
    janela.setWindowTitle("AutoEstoque - Reposição Inteligente");
    janela.show();

    return app.exec();
}
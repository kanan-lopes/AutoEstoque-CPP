#pragma once

#include "IServicoReposicao.hpp"

#include <QWidget>
#include <memory>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

namespace autoestoque {

class MainWindow : public QWidget {
    Q_OBJECT

public:
    MainWindow(IConsultaFiliais& consulta, IEnvioPedidos& envio, QWidget* parent = nullptr);
    ~MainWindow() override;

private slots:
    void atualizarEstado();
    void simularVenda();
    void restaurarExemplo();
    void consultarFiliais();
    void sugerirTransferencia();
    void gerarPedido();
    void limparResultados();

private:
    Produto lerProduto() const;
    ConfiguracaoReposicao lerConfiguracao() const;
    std::unique_ptr<IServicoReposicao> criarServico() const;

    std::unique_ptr<Ui::MainWindow> ui_;
    IConsultaFiliais& consulta_;
    IEnvioPedidos& envio_;
};

} // namespace autoestoque

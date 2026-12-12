#pragma once

#include "Exportacao.hpp"
#include "IServicoReposicao.hpp"

#include <QWidget>
#include <memory>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

namespace autoestoque {

/// Janela principal da GUI (Qt Widgets): formulário, F01-F03 e simulação de venda.
class AE_APRESENTACAO_API MainWindow : public QWidget {
    Q_OBJECT

public:
    /// Cria a janela com as portas de saída injetadas.
    MainWindow(IConsultaFiliais& consulta, IEnvioPedidos& envio, QWidget* parent = nullptr);
    ~MainWindow() override;

private slots:
    /// Atualiza o alerta de ponto de pedido e o botão de venda.
    void atualizarEstado();
    /// Baixa uma unidade do estoque exibido.
    void simularVenda();
    /// Restaura os valores de exemplo do formulário.
    void restaurarExemplo();
    /// F01: preenche a tabela com as filiais elegíveis.
    void consultarFiliais();
    /// F02: mostra a sugestão de transferência.
    void sugerirTransferencia();
    /// F03: gera o pedido e mostra o resultado.
    void gerarPedido();
    /// Limpa os resultados exibidos (evita dados obsoletos).
    void limparResultados();

private:
    /// Lê o produto do formulário.
    Produto lerProduto() const;
    /// Lê raio e disponibilidade mínima do formulário.
    ConfiguracaoReposicao lerConfiguracao() const;
    /// Cria o serviço de reposição com a configuração atual.
    std::unique_ptr<IServicoReposicao> criarServico() const;

    /// Widgets gerados pelo Qt Designer.
    std::unique_ptr<Ui::MainWindow> ui_;
    /// Porta de consulta de filiais.
    IConsultaFiliais& consulta_;
    /// Porta de envio de pedidos.
    IEnvioPedidos& envio_;
};

} // namespace autoestoque

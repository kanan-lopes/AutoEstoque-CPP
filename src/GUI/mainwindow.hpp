#pragma once

#include "IServicoReposicao.hpp"

#include <QWidget>
#include <memory>

namespace Ui { class MainWindow; }

// A GUI converte ações do usuário em chamadas à interface pública IServicoReposicao,
// sem depender da implementação concreta ServicoReposicaoImpl.
class MainWindow final : public QWidget {
    Q_OBJECT

public:
    explicit MainWindow(autoestoque::IConsultaFiliais& consulta,
                        autoestoque::IEnvioPedidos& envio,
                        QWidget* parent = nullptr);
    ~MainWindow() override;

private slots:
    void consultarFiliais();
    void sugerirTransferencia();
    void gerarPedido();
    void registrarVenda();
    void restaurarExemplo();
    void atualizarEstado();
    void limparResultados();

private:
    std::unique_ptr<Ui::MainWindow> ui_;
    autoestoque::IConsultaFiliais& consulta_;
    autoestoque::IEnvioPedidos& envio_;

    autoestoque::Produto obterProduto() const;
    autoestoque::ConfiguracaoReposicao obterConfiguracao() const;
    void configurarTabela();
};

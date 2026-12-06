#include "mainwindow.hpp"
#include "ui_mainwindow.h"

#include <QCheckBox>
#include <QDoubleSpinBox>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QTableWidget>
#include <QTableWidgetItem>

#include <string>

namespace autoestoque {

MainWindow::MainWindow(IConsultaFiliais& consulta, IEnvioPedidos& envio, QWidget* parent)
    : QWidget(parent)
    , ui_(std::make_unique<Ui::MainWindow>())
    , consulta_(consulta)
    , envio_(envio) {
    ui_->setupUi(this);

    ui_->tabelaFiliais->setColumnCount(3);
    ui_->tabelaFiliais->setHorizontalHeaderLabels(
        {"Filial", "Distância (km)", "Disponível (un.)"});
    ui_->tabelaFiliais->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui_->tabelaFiliais->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui_->tabelaFiliais->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui_->tabelaFiliais->verticalHeader()->setVisible(false);

    connect(ui_->botaoVender, &QPushButton::clicked, this, &MainWindow::simularVenda);
    connect(ui_->botaoRestaurar, &QPushButton::clicked, this, &MainWindow::restaurarExemplo);
    connect(ui_->botaoConsultarFiliais, &QPushButton::clicked, this, &MainWindow::consultarFiliais);
    connect(ui_->botaoSugerirTransferencia, &QPushButton::clicked, this, &MainWindow::sugerirTransferencia);
    connect(ui_->botaoGerarPedido, &QPushButton::clicked, this, &MainWindow::gerarPedido);

    connect(ui_->sku, &QLineEdit::textChanged, this, &MainWindow::limparResultados);
    connect(ui_->fornecedorId, &QLineEdit::textChanged, this, &MainWindow::limparResultados);
    connect(ui_->lojaSolicitante, &QLineEdit::textChanged, this, &MainWindow::limparResultados);
    connect(ui_->quantidade, QOverload<int>::of(&QSpinBox::valueChanged), this, &MainWindow::atualizarEstado);
    connect(ui_->quantidade, QOverload<int>::of(&QSpinBox::valueChanged), this, &MainWindow::limparResultados);
    connect(ui_->pontoPedido, QOverload<int>::of(&QSpinBox::valueChanged), this, &MainWindow::atualizarEstado);
    connect(ui_->pontoPedido, QOverload<int>::of(&QSpinBox::valueChanged), this, &MainWindow::limparResultados);
    connect(ui_->estoqueMaximo, QOverload<int>::of(&QSpinBox::valueChanged), this, &MainWindow::limparResultados);
    connect(ui_->raioMaximo, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &MainWindow::limparResultados);
    connect(ui_->quantidadeMinima, QOverload<int>::of(&QSpinBox::valueChanged), this, &MainWindow::limparResultados);

    atualizarEstado();
}

MainWindow::~MainWindow() = default;

Produto MainWindow::lerProduto() const {
    return Produto{
        ui_->sku->text().trimmed().toStdString(),
        ui_->fornecedorId->text().trimmed().toStdString(),
        ui_->quantidade->value(),
        ui_->pontoPedido->value(),
        ui_->estoqueMaximo->value()
    };
}

ConfiguracaoReposicao MainWindow::lerConfiguracao() const {
    return ConfiguracaoReposicao{
        ui_->raioMaximo->value(),
        ui_->quantidadeMinima->value()
    };
}

std::unique_ptr<IServicoReposicao> MainWindow::criarServico() const {
    return IServicoReposicao::criar(consulta_, envio_, lerConfiguracao());
}

void MainWindow::atualizarEstado() {
    const int atual = ui_->quantidade->value();
    const int ponto = ui_->pontoPedido->value();
    const bool precisaRepor = (atual <= ponto);
    ui_->statusEstoque->setText(precisaRepor
        ? "ATENÇÃO: estoque no ponto de pedido (ou abaixo). Reposição indicada."
        : "Estoque acima do ponto de pedido.");
    ui_->botaoVender->setEnabled(atual > 0);
}

void MainWindow::simularVenda() {
    if (ui_->quantidade->value() > 0) {
        ui_->quantidade->setValue(ui_->quantidade->value() - 1);
    }
}

void MainWindow::restaurarExemplo() {
    ui_->sku->setText("SSD480");
    ui_->fornecedorId->setText("FORN01");
    ui_->lojaSolicitante->setText("MATRIZ");
    ui_->quantidade->setValue(5);
    ui_->pontoPedido->setValue(5);
    ui_->estoqueMaximo->setValue(20);
    ui_->raioMaximo->setValue(10.0);
    ui_->quantidadeMinima->setValue(3);
    ui_->checkRecusarTransferencia->setChecked(false);
    limparResultados();
    atualizarEstado();
}

void MainWindow::limparResultados() {
    ui_->tabelaFiliais->setRowCount(0);
    ui_->labelConsulta->setText("Consulta ainda não executada.");
    ui_->labelSugestao->setText("Sugestão ainda não solicitada.");
    ui_->labelPedido->setText("Pedido ainda não solicitado.");
}

void MainWindow::consultarFiliais() {
    const auto servico = criarServico();
    const auto ofertas = servico->consultarDisponibilidade(lerProduto());

    ui_->tabelaFiliais->setRowCount(static_cast<int>(ofertas.size()));
    for (int i = 0; i < static_cast<int>(ofertas.size()); ++i) {
        const auto& o = ofertas[static_cast<size_t>(i)];
        ui_->tabelaFiliais->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(o.lojaId)));
        ui_->tabelaFiliais->setItem(i, 1, new QTableWidgetItem(QString::number(o.distanciaKm, 'f', 1)));
        ui_->tabelaFiliais->setItem(i, 2, new QTableWidgetItem(QString::number(o.quantidade)));
    }

    if (ofertas.empty()) {
        ui_->labelConsulta->setText("Nenhuma filial elegível encontrada para o SKU e raio informados.");
    } else {
        ui_->labelConsulta->setText(
            QString("%1 filial(is) elegível(is) encontrada(s).").arg(ofertas.size()));
    }
}

void MainWindow::sugerirTransferencia() {
    const auto servico = criarServico();
    const auto sugestao = servico->sugerirTransferencia(lerProduto());

    if (!sugestao.disponivel) {
        ui_->labelSugestao->setText(
            "Nenhuma sugestão de transferência (estoque adequado, dados inválidos ou sem filial elegível).");
        return;
    }

    const QString lojaDestino = ui_->lojaSolicitante->text().trimmed();
    ui_->labelSugestao->setText(
        QString("Transferir %1 unidades de %2 para %3.")
            .arg(sugestao.quantidade)
            .arg(QString::fromStdString(sugestao.lojaId))
            .arg(lojaDestino));
}

void MainWindow::gerarPedido() {
    const auto servico = criarServico();
    const Produto produto = lerProduto();
    const std::string lojaSolicitante = ui_->lojaSolicitante->text().trimmed().toStdString();
    const bool recusada = ui_->checkRecusarTransferencia->isChecked();
    const auto res = servico->gerarPedidoAoFornecedor(produto, lojaSolicitante, recusada);

    switch (res.status) {
    case StatusPedido::EstoqueAdequado:
        ui_->labelPedido->setText("Estoque adequado: nenhum pedido gerado.");
        break;
    case StatusPedido::AguardandoDecisao:
        ui_->labelPedido->setText(
            "Aguardando decisão: há filial elegível para transferência. Marque a recusa para pedir ao fornecedor.");
        break;
    case StatusPedido::Gerado:
        ui_->labelPedido->setText(
            QString("Pedido gerado ao fornecedor %1: %2 unidades do SKU %3.")
                .arg(QString::fromStdString(produto.fornecedorId))
                .arg(res.quantidadeSolicitada)
                .arg(QString::fromStdString(produto.sku)));
        break;
    case StatusPedido::DadosInvalidos:
        ui_->labelPedido->setText("Dados inválidos: verifique SKU, fornecedor e limites de estoque.");
        break;
    case StatusPedido::FalhaEnvio:
        ui_->labelPedido->setText("Falha no envio: o integrador do fornecedor recusou ou falhou ao processar.");
        break;
    }
}

} // namespace autoestoque

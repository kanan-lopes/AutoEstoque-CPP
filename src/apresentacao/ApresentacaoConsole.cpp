/*!
 * \file ApresentacaoConsole.cpp
 * \brief Interpretador de comandos da interface em modo texto.
 */
#include "ApresentacaoConsole.hpp"

#include <istream>
#include <ostream>
#include <sstream>

namespace autoestoque {

std::unique_ptr<IApresentacao>
IApresentacao::criarConsole(IServicoReposicao& reposicao, IServicoEstoque& estoque,
                            IPedidoRepositorio& pedidos, IOfertaRepositorio& ofertas,
                            std::istream& entrada, std::ostream& saida) {
    return std::make_unique<ApresentacaoConsoleHandle>(reposicao, estoque, pedidos, ofertas,
                                                       entrada, saida);
}

ApresentacaoConsoleBody::ApresentacaoConsoleBody(IServicoReposicao& reposicao,
                                                 IServicoEstoque& estoque,
                                                 IPedidoRepositorio& pedidos,
                                                 IOfertaRepositorio& ofertas,
                                                 std::istream& entrada, std::ostream& saida)
    : reposicao_(reposicao), estoque_(estoque), pedidos_(pedidos), ofertas_(ofertas),
      entrada_(entrada), saida_(saida) {}

void ApresentacaoConsoleBody::ajuda() {
    saida_ << "Comandos:\n"
              "  produtos                                   lista o estoque\n"
              "  produto <sku> <fornecedor> <qtd> <ponto> <max>   cadastra/atualiza\n"
              "  vender <sku> <qtd>                         baixa de estoque\n"
              "  receber <sku> <qtd>                        entrada de estoque\n"
              "  filial <sku> <loja> <km> <qtd>             cadastra oferta de filial\n"
              "  filiais <sku>                              F01 filiais elegiveis\n"
              "  transferir <sku>                           F02 sugestao de transferencia\n"
              "  pedir <sku> <loja> [recusar]               F03 pedido ao fornecedor\n"
              "  pedidos                                    historico de pedidos\n"
              "  ajuda | sair\n";
}

int ApresentacaoConsoleBody::executar() {
    saida_ << "AutoEstoque - digite 'ajuda' para ver os comandos.\n";
    std::string linha;
    while (true) {
        saida_ << "> " << std::flush;
        if (!std::getline(entrada_, linha)) break;
        if (linha == "sair") break;
        processar(linha);
    }
    saida_ << "Ate logo.\n";
    return 0;
}

void ApresentacaoConsoleBody::processar(const std::string& linha) {
    std::istringstream in(linha);
    std::string cmd;
    if (!(in >> cmd)) return;

    if (cmd == "ajuda") {
        ajuda();
    } else if (cmd == "produtos") {
        const auto lista = estoque_.listarProdutos();
        if (lista.empty()) saida_ << "Nenhum produto cadastrado.\n";
        for (const auto& p : lista) {
            saida_ << p.sku << " | fornecedor=" << p.fornecedorId << " | qtd=" << p.quantidadeAtual
                   << " | ponto=" << p.pontoPedido << " | max=" << p.estoqueMaximo << '\n';
        }
    } else if (cmd == "produto") {
        Produto p{};
        if (!(in >> p.sku >> p.fornecedorId >> p.quantidadeAtual >> p.pontoPedido >> p.estoqueMaximo)) {
            saida_ << "Uso: produto <sku> <fornecedor> <qtd> <ponto> <max>\n";
            return;
        }
        try {
            estoque_.cadastrarProduto(p);
            saida_ << "Produto " << p.sku << " salvo.\n";
        } catch (const std::exception& e) {
            saida_ << "Erro: " << e.what() << '\n';
        }
    } else if (cmd == "filial") {
        std::string sku;
        OfertaFilial o{};
        if (!(in >> sku >> o.lojaId >> o.distanciaKm >> o.quantidade)) {
            saida_ << "Uso: filial <sku> <loja> <km> <qtd>\n";
            return;
        }
        ofertas_.salvar(sku, o);
        saida_ << "Oferta de " << o.lojaId << " salva para " << sku << ".\n";
    } else if (cmd == "vender" || cmd == "receber") {
        std::string sku;
        int qtd = 0;
        if (!(in >> sku >> qtd)) {
            saida_ << "Uso: " << cmd << " <sku> <qtd>\n";
            return;
        }
        const bool ok = (cmd == "vender") ? estoque_.registrarVenda(sku, qtd)
                                          : estoque_.registrarEntrada(sku, qtd);
        if (!ok) {
            saida_ << "Operacao recusada (SKU inexistente, quantidade invalida ou saldo insuficiente).\n";
            return;
        }
        saida_ << "Estoque de " << sku << " agora: " << estoque_.obterProduto(sku)->quantidadeAtual << '\n';
    } else if (cmd == "filiais" || cmd == "transferir" || cmd == "pedir") {
        std::string sku;
        if (!(in >> sku)) {
            saida_ << "Informe o SKU.\n";
            return;
        }
        const auto produto = estoque_.obterProduto(sku);
        if (!produto) {
            saida_ << "SKU nao cadastrado: " << sku << '\n';
            return;
        }
        if (cmd == "filiais") {
            const auto ofertas = reposicao_.consultarDisponibilidade(*produto);
            if (ofertas.empty()) saida_ << "Nenhuma filial elegivel.\n";
            for (const auto& o : ofertas) {
                saida_ << o.lojaId << " | " << o.distanciaKm << " km | " << o.quantidade << " un.\n";
            }
        } else if (cmd == "transferir") {
            const auto s = reposicao_.sugerirTransferencia(*produto);
            if (s.disponivel) saida_ << "Transferir " << s.quantidade << " un. de " << s.lojaId << '\n';
            else saida_ << "Sem sugestao de transferencia.\n";
        } else {
            std::string loja, opcao;
            in >> loja >> opcao;
            if (loja.empty()) {
                saida_ << "Uso: pedir <sku> <loja> [recusar]\n";
                return;
            }
            const auto r = reposicao_.gerarPedidoAoFornecedor(*produto, loja, opcao == "recusar");
            switch (r.status) {
            case StatusPedido::Gerado:
                saida_ << "Pedido gerado: " << r.quantidadeSolicitada << " un. de " << sku << '\n'; break;
            case StatusPedido::AguardandoDecisao:
                saida_ << "Aguardando decisao: ha transferencia possivel (use 'recusar' para pedir).\n"; break;
            case StatusPedido::EstoqueAdequado:
                saida_ << "Estoque adequado: nenhum pedido.\n"; break;
            case StatusPedido::DadosInvalidos:
                saida_ << "Dados invalidos.\n"; break;
            case StatusPedido::FalhaEnvio:
                saida_ << "Falha no envio do pedido.\n"; break;
            }
        }
    } else if (cmd == "pedidos") {
        const auto lista = pedidos_.listar();
        if (lista.empty()) saida_ << "Nenhum pedido registrado.\n";
        for (const auto& p : lista) {
            saida_ << p.sku << " | " << p.quantidade << " un. | fornecedor=" << p.fornecedorId
                   << " | loja=" << p.lojaSolicitante << '\n';
        }
    } else {
        saida_ << "Comando desconhecido: " << cmd << " (digite 'ajuda').\n";
    }
}

} // namespace autoestoque

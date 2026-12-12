#include "funcional_tests.h"
#include "IServicoReposicao.hpp"
#include "IServicoEstoque.hpp"
#include "IFabricaDados.hpp"
#include "IConsultaFiliaisComposta.hpp"
#include "demo/PoliticaLoteMultiplo.hpp"

#include <cstdio>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

using namespace autoestoque;

namespace {
struct ConsultaFake final : IConsultaFiliais {
    std::vector<OfertaFilial> ofertas;
    ConsultaFake() = default;
    explicit ConsultaFake(std::vector<OfertaFilial> dados) : ofertas(std::move(dados)) {}
    std::vector<OfertaFilial> consultar(const std::string&) const override { return ofertas; }
};
struct EnvioFake final : IEnvioPedidos {
    bool deveEnviar = true;
    std::vector<Pedido> enviados;
    bool enviar(const Pedido& pedido) override {
        if (deveEnviar) enviados.push_back(pedido);
        return deveEnviar;
    }
};
Produto produto(int quantidade = 5) { return {"SSD480", "FORN01", quantidade, 5, 20}; }
void exigir(bool condicao, const char* mensagem) {
    if (!condicao) throw std::runtime_error(mensagem);
}
} // namespace

// F01: quatro cenarios: filial elegivel, fora do raio, quantidade insuficiente e ordenacao.
void consultarDisponibilidadeFuncionalTest() {
    {
        ConsultaFake c({{"FILIAL-A", 4.0, 8}});
        EnvioFake e;
        auto s = IServicoReposicao::criar(c, e, 10, 3);
        const auto ofertas = s->consultarDisponibilidade(produto());
        exigir(ofertas.size() == 1 && ofertas[0].lojaId == "FILIAL-A", "F01-T01 filial elegivel");
    }
    {
        ConsultaFake c({{"FILIAL-B", 11.0, 10}});
        EnvioFake e;
        auto s = IServicoReposicao::criar(c, e, 10, 3);
        exigir(s->consultarDisponibilidade(produto()).empty(), "F01-T02 distancia maxima");
    }
    {
        ConsultaFake c({{"FILIAL-C", 4.0, 2}});
        EnvioFake e;
        auto s = IServicoReposicao::criar(c, e, 10, 3);
        exigir(s->consultarDisponibilidade(produto()).empty(), "F01-T03 quantidade razoavel");
    }
    {
        ConsultaFake c({{"FILIAL-B", 8.0, 10}, {"FILIAL-A", 3.0, 9}});
        EnvioFake e;
        auto s = IServicoReposicao::criar(c, e, 10, 3);
        const auto ofertas = s->consultarDisponibilidade(produto());
        exigir(ofertas.size() == 2 && ofertas.front().lojaId == "FILIAL-A", "F01-T04 ordenacao por proximidade");
    }
}

// F02: tres cenarios: no ponto de pedido, acima do ponto e sem filiais.
void sugerirTransferenciaFuncionalTest() {
    {
        ConsultaFake c({{"FILIAL-A", 4.0, 8}});
        EnvioFake e;
        auto s = IServicoReposicao::criar(c, e, 10, 3);
        const auto sugestao = s->sugerirTransferencia(produto(5));
        exigir(sugestao.disponivel && sugestao.lojaId == "FILIAL-A", "F02-T01 sugestao elegivel");
    }
    {
        ConsultaFake c({{"FILIAL-A", 4.0, 8}});
        EnvioFake e;
        auto s = IServicoReposicao::criar(c, e, 10, 3);
        exigir(!s->sugerirTransferencia(produto(6)).disponivel, "F02-T02 estoque acima do ponto");
    }
    {
        ConsultaFake c;
        EnvioFake e;
        auto s = IServicoReposicao::criar(c, e, 10, 3);
        exigir(!s->sugerirTransferencia(produto(5)).disponivel, "F02-T03 sem filial");
    }
}

// F03: seis cenarios: gerar, aguardar, recusar, estoque adequado, falha, dados invalidos.
void gerarPedidoAoFornecedorFuncionalTest() {
    {
        ConsultaFake c;
        EnvioFake e;
        auto s = IServicoReposicao::criar(c, e, 10, 3);
        const auto r = s->gerarPedidoAoFornecedor(produto(5), "MATRIZ", false);
        exigir(r.status == StatusPedido::Gerado && r.quantidadeSolicitada == 15 &&
               e.enviados.size() == 1 && e.enviados[0].fornecedorId == "FORN01", "F03-T01 gera pedido");
    }
    {
        ConsultaFake c({{"FILIAL-A", 4.0, 8}});
        EnvioFake e;
        auto s = IServicoReposicao::criar(c, e, 10, 3);
        const auto r = s->gerarPedidoAoFornecedor(produto(5), "MATRIZ", false);
        exigir(r.status == StatusPedido::AguardandoDecisao && e.enviados.empty(), "F03-T02 aguarda decisao");
    }
    {
        ConsultaFake c({{"FILIAL-A", 4.0, 8}});
        EnvioFake e;
        auto s = IServicoReposicao::criar(c, e, 10, 3);
        const auto r = s->gerarPedidoAoFornecedor(produto(5), "MATRIZ", true);
        exigir(r.status == StatusPedido::Gerado && e.enviados.size() == 1, "F03-T03 recusa permite pedido");
    }
    {
        ConsultaFake c;
        EnvioFake e;
        auto s = IServicoReposicao::criar(c, e, 10, 3);
        const auto r = s->gerarPedidoAoFornecedor(produto(6), "MATRIZ", false);
        exigir(r.status == StatusPedido::EstoqueAdequado && e.enviados.empty(), "F03-T04 estoque adequado");
    }
    {
        ConsultaFake c;
        EnvioFake e;
        e.deveEnviar = false;
        auto s = IServicoReposicao::criar(c, e, 10, 3);
        const auto r = s->gerarPedidoAoFornecedor(produto(5), "MATRIZ", false);
        exigir(r.status == StatusPedido::FalhaEnvio && e.enviados.empty(), "F03-T05 falha no envio");
    }
    {
        ConsultaFake c;
        EnvioFake e;
        auto s = IServicoReposicao::criar(c, e, 10, 3);
        const Produto invalido{"SSD480", "", 5, 5, 20};
        const auto r = s->gerarPedidoAoFornecedor(invalido, "MATRIZ", false);
        exigir(r.status == StatusPedido::DadosInvalidos && e.enviados.empty(), "F03-T06 dados invalidos");
    }
}

// F04: o estoque e os pedidos sobrevivem a um "reinicio" do sistema (banco em arquivo).
void persistenciaFuncionalTest() {
    const std::string arquivo = "funcional_persistencia_tmp.db";
    std::remove(arquivo.c_str());
    {
        auto fabrica = IFabricaDados::criarSqlite(arquivo);
        auto produtos = fabrica->criarProdutoRepositorio();
        auto ofertas = fabrica->criarOfertaRepositorio();
        auto pedidos = fabrica->criarPedidoRepositorio();
        auto estoque = IServicoEstoque::criar(*produtos);
        auto servico = IServicoReposicao::criar(*ofertas, *pedidos, 10, 3);

        estoque->cadastrarProduto(produto(8));
        exigir(estoque->registrarVenda("SSD480", 3), "F04-T01 venda registrada");
        const auto atual = estoque->obterProduto("SSD480");
        exigir(atual && atual->quantidadeAtual == 5, "F04-T02 saldo apos venda");
        const auto r = servico->gerarPedidoAoFornecedor(*atual, "MATRIZ", false);
        exigir(r.status == StatusPedido::Gerado && pedidos->listar().size() == 1, "F04-T03 pedido gravado");
    }
    {
        // Novo "processo": reabre o mesmo arquivo e confere o que foi gravado.
        auto fabrica = IFabricaDados::criarSqlite(arquivo);
        auto produtos = fabrica->criarProdutoRepositorio();
        auto pedidos = fabrica->criarPedidoRepositorio();
        const auto p = IServicoEstoque::criar(*produtos)->obterProduto("SSD480");
        exigir(p && p->quantidadeAtual == 5, "F04-T04 estoque persistido");
        const auto lista = pedidos->listar();
        exigir(lista.size() == 1 && lista[0].quantidade == 15 && lista[0].lojaSolicitante == "MATRIZ",
               "F04-T05 pedido persistido");
    }
    std::remove(arquivo.c_str());
}

// F05: consulta em rede feita de regioes, que sao feitas de filiais (Composite).
void redeCompostaFuncionalTest() {
    ConsultaFake itabira({{"ITABIRA", 3.0, 7}});
    ConsultaFake sp({{"SP", 9.0, 4}});
    ConsultaFake rj({{"RJ", 25.0, 9}});   // fora do raio de 10 km
    auto mg = IConsultaFiliaisComposta::criar("MG");
    mg->adicionar(std::make_shared<ConsultaFake>(itabira));
    auto sudeste = IConsultaFiliaisComposta::criar("Sudeste");
    sudeste->adicionar(mg);
    sudeste->adicionar(std::make_shared<ConsultaFake>(sp));
    auto brasil = IConsultaFiliaisComposta::criar("Brasil");
    brasil->adicionar(sudeste);
    brasil->adicionar(std::make_shared<ConsultaFake>(rj));

    EnvioFake e;
    auto s = IServicoReposicao::criar(*brasil, e, 10, 3);
    const auto ofertas = s->consultarDisponibilidade(produto());
    exigir(ofertas.size() == 2 && ofertas[0].lojaId == "ITABIRA" && ofertas[1].lojaId == "SP",
           "F05-T01 rede em tres niveis filtrada por raio");
    exigir(s->sugerirTransferencia(produto()).lojaId == "ITABIRA", "F05-T02 sugestao pela rede");
}

// F06: a aplicacao customiza a regra do framework (lote multiplo de 10).
void politicaCustomizadaFuncionalTest() {
    ConsultaFake c;
    EnvioFake e;
    auto padrao = IServicoReposicao::criar(c, e, ConfiguracaoReposicao{10, 3});
    exigir(padrao->gerarPedidoAoFornecedor(produto(5), "MATRIZ", false).quantidadeSolicitada == 15,
           "F06-T01 politica padrao pede 15");
    auto lote = IServicoReposicao::criar(c, e, ConfiguracaoReposicao{10, 3},
                                         std::make_shared<PoliticaLoteMultiploHandle>(10));
    const auto r = lote->gerarPedidoAoFornecedor(produto(5), "MATRIZ", false);
    exigir(r.status == StatusPedido::Gerado && r.quantidadeSolicitada == 20 &&
           e.enviados.back().quantidade == 20, "F06-T02 politica da aplicacao pede 20");
}

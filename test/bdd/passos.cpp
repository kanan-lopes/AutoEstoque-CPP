/*!
 * \file passos.cpp
 * \brief Step definitions: ligam o texto das features ao sistema real.
 */
#include "passos.hpp"

#include <cstdio>
#include "demo/PoliticaLoteMultiplo.hpp"

using namespace autoestoque;

namespace bdd {

namespace {
int inteiro(const std::string& s) { return std::stoi(s); }
double real(const std::string& s) { return std::stod(s); }

StatusPedido statusDe(const std::string& nome) {
    if (nome == "Gerado") return StatusPedido::Gerado;
    if (nome == "AguardandoDecisao") return StatusPedido::AguardandoDecisao;
    if (nome == "EstoqueAdequado") return StatusPedido::EstoqueAdequado;
    if (nome == "DadosInvalidos") return StatusPedido::DadosInvalidos;
    if (nome == "FalhaEnvio") return StatusPedido::FalhaEnvio;
    throw Falha("Status desconhecido: " + nome);
}

Produto obterProduto(Mundo& m, const std::string& sku) {
    const auto p = m.estoque->obterProduto(sku);
    esperar(p.has_value(), "Produto nao cadastrado no cenario: " + sku);
    return *p;
}
} // namespace

void registrarPassos(Executor<Mundo>& x) {
    const std::string S = "\"([^\"]*)\"";   // texto entre aspas
    const std::string N = "(\\d+)";         // inteiro
    const std::string R = "([0-9.]+)";      // real

    // ------------------------------------------------------------ Dado ----
    x.passo("o raio máximo é " + N + " km e a disponibilidade mínima é " + N + " unidades",
            [](Mundo& m, const Argumentos& a) { m.configuracao = {real(a[0]), inteiro(a[1])}; });

    x.passo("o produto " + S + " do fornecedor " + S + " tem " + N + " unidades, ponto de pedido " + N +
            " e estoque máximo " + N,
            [](Mundo& m, const Argumentos& a) {
                m.estoque->cadastrarProduto({a[0], a[1], inteiro(a[2]), inteiro(a[3]), inteiro(a[4])});
            });

    x.passo("a filial " + S + " está a " + R + " km e tem " + N + " unidades de " + S,
            [](Mundo& m, const Argumentos& a) {
                m.ofertas->salvar(a[3], {a[0], real(a[1]), inteiro(a[2])});
            });

    x.passo("a política de reposição exige lotes de " + N + " unidades",
            [](Mundo& m, const Argumentos& a) {
                m.politica = std::make_shared<PoliticaLoteMultiploHandle>(inteiro(a[0]));
            });

    x.passo("o banco de dados é o arquivo " + S,
            [](Mundo& m, const Argumentos& a) {
                std::remove(a[0].c_str());
                m.abrirBanco(a[0]);
            });

    x.passo("existe a rede " + S,
            [](Mundo& m, const Argumentos& a) { m.redes[a[0]] = IConsultaFiliaisComposta::criar(a[0]); });

    x.passo("a rede " + S + " contém a rede " + S,
            [](Mundo& m, const Argumentos& a) {
                esperar(m.redes.count(a[0]) && m.redes.count(a[1]), "Rede inexistente");
                m.redes[a[0]]->adicionar(m.redes[a[1]]);
            });

    x.passo("a rede " + S + " contém a filial " + S + " a " + R + " km com " + N + " unidades",
            [](Mundo& m, const Argumentos& a) {
                esperar(m.redes.count(a[0]) > 0, "Rede inexistente: " + a[0]);
                auto folha = std::make_shared<FolhaFixa>();
                folha->ofertas = {{a[1], real(a[2]), inteiro(a[3])}};
                m.redes[a[0]]->adicionar(folha);
            });

    // ----------------------------------------------------------- Quando ----
    x.passo("eu consulto as filiais para o produto " + S,
            [](Mundo& m, const Argumentos& a) {
                m.ultimaConsulta = m.reposicao()->consultarDisponibilidade(obterProduto(m, a[0]));
            });

    x.passo("eu consulto as filiais da rede " + S + " para o produto " + S,
            [](Mundo& m, const Argumentos& a) {
                esperar(m.redes.count(a[0]) > 0, "Rede inexistente: " + a[0]);
                m.redeAtual = m.redes[a[0]];
                m.ultimaConsulta = m.reposicao()->consultarDisponibilidade(obterProduto(m, a[1]));
            });

    x.passo("eu peço a sugestão de transferência para " + S,
            [](Mundo& m, const Argumentos& a) {
                m.ultimaSugestao = m.reposicao()->sugerirTransferencia(obterProduto(m, a[0]));
            });

    x.passo("eu gero o pedido ao fornecedor de " + S + " para a loja " + S,
            [](Mundo& m, const Argumentos& a) {
                m.ultimoPedido = m.reposicao()->gerarPedidoAoFornecedor(obterProduto(m, a[0]), a[1], false);
            });

    x.passo("eu gero o pedido ao fornecedor de " + S + " para a loja " + S + " recusando a transferência",
            [](Mundo& m, const Argumentos& a) {
                m.ultimoPedido = m.reposicao()->gerarPedidoAoFornecedor(obterProduto(m, a[0]), a[1], true);
            });

    x.passo("eu vendo " + N + " unidades de " + S,
            [](Mundo& m, const Argumentos& a) {
                m.ultimaVendaOk = m.estoque->registrarVenda(a[1], inteiro(a[0]));
            });

    x.passo("o sistema é reiniciado",
            [](Mundo& m, const Argumentos&) {
                const std::string caminho = m.caminhoBanco;
                esperar(caminho != ":memory:", "Reiniciar exige banco em arquivo");
                m.abrirBanco(caminho);   // novo "processo": reabre o mesmo arquivo
            });

    // ------------------------------------------------------------ Então ----
    x.passo("a consulta retorna " + N + " fili(?:al|ais)",
            [](Mundo& m, const Argumentos& a) {
                esperar(static_cast<int>(m.ultimaConsulta.size()) == inteiro(a[0]),
                        "esperava " + a[0] + " filiais, obteve " + std::to_string(m.ultimaConsulta.size()));
            });

    x.passo("a primeira filial da consulta é " + S,
            [](Mundo& m, const Argumentos& a) {
                esperar(!m.ultimaConsulta.empty() && m.ultimaConsulta[0].lojaId == a[0],
                        "primeira filial diferente de " + a[0]);
            });

    x.passo("a sugestão indica a filial " + S + " com " + N + " unidades",
            [](Mundo& m, const Argumentos& a) {
                esperar(m.ultimaSugestao.disponivel && m.ultimaSugestao.lojaId == a[0] &&
                        m.ultimaSugestao.quantidade == inteiro(a[1]), "sugestao diferente da esperada");
            });

    x.passo("não há sugestão de transferência",
            [](Mundo& m, const Argumentos&) { esperar(!m.ultimaSugestao.disponivel, "havia sugestao"); });

    x.passo("o pedido tem status " + S + " e " + N + " unidades",
            [](Mundo& m, const Argumentos& a) {
                esperar(m.ultimoPedido.status == statusDe(a[0]) &&
                        m.ultimoPedido.quantidadeSolicitada == inteiro(a[1]),
                        "pedido diferente do esperado (unidades=" +
                        std::to_string(m.ultimoPedido.quantidadeSolicitada) + ")");
            });

    x.passo("o pedido tem status " + S,
            [](Mundo& m, const Argumentos& a) {
                esperar(m.ultimoPedido.status == statusDe(a[0]), "status do pedido diferente de " + a[0]);
            });

    x.passo("há " + N + " pedidos? registrados? no banco",
            [](Mundo& m, const Argumentos& a) {
                esperar(static_cast<int>(m.pedidos->listar().size()) == inteiro(a[0]),
                        "quantidade de pedidos no banco: " + std::to_string(m.pedidos->listar().size()));
            });

    x.passo("o último pedido do banco é de " + N + " unidades de " + S + " ao fornecedor " + S,
            [](Mundo& m, const Argumentos& a) {
                const auto l = m.pedidos->listar();
                esperar(!l.empty() && l.back().quantidade == inteiro(a[0]) && l.back().sku == a[1] &&
                        l.back().fornecedorId == a[2], "ultimo pedido diferente do esperado");
            });

    x.passo("o estoque de " + S + " é " + N + " unidades",
            [](Mundo& m, const Argumentos& a) {
                esperar(obterProduto(m, a[0]).quantidadeAtual == inteiro(a[1]),
                        "estoque de " + a[0] + " = " + std::to_string(obterProduto(m, a[0]).quantidadeAtual));
            });

    x.passo("a venda é aceita",
            [](Mundo& m, const Argumentos&) { esperar(m.ultimaVendaOk, "venda recusada"); });

    x.passo("a venda é recusada",
            [](Mundo& m, const Argumentos&) { esperar(!m.ultimaVendaOk, "venda aceita"); });
}

} // namespace bdd

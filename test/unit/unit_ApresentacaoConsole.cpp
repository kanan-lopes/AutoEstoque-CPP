#include "unit_common.h"
#include "unit_ApresentacaoConsole.h"

#include <sstream>
#include "ApresentacaoConsole.hpp"
#include "GerenciadorConexao.hpp"
#include "IFabricaDados.hpp"

using namespace autoestoque;

namespace {
/// Executa um roteiro de comandos contra a pilha completa (banco em memória) e devolve a saída.
std::string roteiro(const std::string& comandos) {
    auto fabrica = IFabricaDados::criarSqlite(":memory:");
    auto produtos = fabrica->criarProdutoRepositorio();
    auto ofertas = fabrica->criarOfertaRepositorio();
    auto pedidos = fabrica->criarPedidoRepositorio();
    auto reposicao = IServicoReposicao::criar(*ofertas, *pedidos, 10.0, 3);
    auto estoque = IServicoEstoque::criar(*produtos);
    std::istringstream in(comandos);
    std::ostringstream out;
    ApresentacaoConsoleHandle tela(*reposicao, *estoque, *pedidos, *ofertas, in, out);
    assert(tela.executar() == 0);
    return out.str();
}
bool tem(const std::string& texto, const char* trecho) { return texto.find(trecho) != std::string::npos; }
}

void unit_ApresentacaoConsole_constructor(void) {
    auto fabrica = IFabricaDados::criarSqlite(":memory:");
    auto produtos = fabrica->criarProdutoRepositorio();
    auto ofertas = fabrica->criarOfertaRepositorio();
    auto pedidos = fabrica->criarPedidoRepositorio();
    auto reposicao = IServicoReposicao::criar(*ofertas, *pedidos, 10.0, 3);
    auto estoque = IServicoEstoque::criar(*produtos);
    std::istringstream in; std::ostringstream out;
    ApresentacaoConsoleHandle tela(*reposicao, *estoque, *pedidos, *ofertas, in, out);
    assert(tela.numReferencias() == 1);
    assert(IApresentacao::criarConsole(*reposicao, *estoque, *pedidos, *ofertas, in, out) != nullptr);
}

void unit_ApresentacaoConsole_executar(void) {
    // Fim da entrada encerra sem erro.
    assert(tem(roteiro(""), "Ate logo"));
    // Comando desconhecido e ajuda.
    const auto s1 = roteiro("xyz\najuda\nsair\n");
    assert(tem(s1, "desconhecido") && tem(s1, "Comandos:"));
    // Cadastro, listagem, venda e entrada.
    const auto s2 = roteiro("produto SSD480 FORN01 5 5 20\nprodutos\nvender SSD480 2\nreceber SSD480 10\nvender SSD480 99\nsair\n");
    assert(tem(s2, "SSD480 salvo") && tem(s2, "qtd=5") && tem(s2, "agora: 3") && tem(s2, "agora: 13") && tem(s2, "recusada"));
    // Fluxo F01-F03 com persistência de pedido.
    const auto s3 = roteiro(
        "produto SSD480 FORN01 5 5 20\n"
        "filiais SSD480\n"
        "filial SSD480 FILIAL-A 4 8\n"
        "filiais SSD480\ntransferir SSD480\n"
        "pedir SSD480 MATRIZ\npedir SSD480 MATRIZ recusar\npedidos\nsair\n");
    assert(tem(s3, "Nenhuma filial elegivel") && tem(s3, "FILIAL-A | 4 km | 8 un."));
    assert(tem(s3, "Transferir 8 un. de FILIAL-A") && tem(s3, "Aguardando decisao"));
    assert(tem(s3, "Pedido gerado: 15 un.") && tem(s3, "SSD480 | 15 un. | fornecedor=FORN01 | loja=MATRIZ"));
    // Erros de uso.
    const auto s4 = roteiro("produto X\npedir NADA L\nvender\nfilial\nsair\n");
    assert(tem(s4, "Uso: produto") && tem(s4, "SKU nao cadastrado") && tem(s4, "Uso: vender") && tem(s4, "Uso: filial"));
}

void run_unit_tests_ApresentacaoConsole(void) {
    unit_ApresentacaoConsole_constructor();
    unit_ApresentacaoConsole_executar();
}

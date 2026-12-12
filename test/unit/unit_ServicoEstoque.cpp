#include "unit_common.h"
#include "unit_ServicoEstoque.h"

#include <stdexcept>
#include "ServicoEstoqueImpl.hpp"

using namespace autoestoque;

void unit_ServicoEstoque_constructor(void) {
    unit::ProdutoRepoFake repo;
    ServicoEstoqueHandle s(repo);
    assert(s.numReferencias() == 1);
}

void unit_ServicoEstoque_criar(void) {
    unit::ProdutoRepoFake repo;
    assert(IServicoEstoque::criar(repo) != nullptr);
}

void unit_ServicoEstoque_cadastrarProduto(void) {
    unit::ProdutoRepoFake repo;
    ServicoEstoqueHandle s(repo);
    s.cadastrarProduto(unit::produto(5));
    assert(repo.dados.size() == 1);
    s.cadastrarProduto(unit::produto(9));                 // mesmo SKU: atualiza
    assert(repo.dados.size() == 1 && repo.dados[0].quantidadeAtual == 9);
    bool lancou = false;
    try { s.cadastrarProduto({"", "F", 1, 1, 1}); } catch (const std::invalid_argument&) { lancou = true; }
    assert(lancou && repo.dados.size() == 1);
}

void unit_ServicoEstoque_obterProduto(void) {
    unit::ProdutoRepoFake repo;
    ServicoEstoqueHandle s(repo);
    s.cadastrarProduto(unit::produto(5));
    assert(s.obterProduto("SSD480")->quantidadeAtual == 5);
    assert(!s.obterProduto("NADA").has_value());
}

void unit_ServicoEstoque_listarProdutos(void) {
    unit::ProdutoRepoFake repo;
    ServicoEstoqueHandle s(repo);
    assert(s.listarProdutos().empty());
    s.cadastrarProduto(unit::produto(5));
    assert(s.listarProdutos().size() == 1);
}

void unit_ServicoEstoque_registrarVenda(void) {
    unit::ProdutoRepoFake repo;
    ServicoEstoqueHandle s(repo);
    s.cadastrarProduto(unit::produto(5));
    assert(s.registrarVenda("SSD480", 2));
    assert(s.obterProduto("SSD480")->quantidadeAtual == 3);
    assert(!s.registrarVenda("SSD480", 4));               // saldo insuficiente
    assert(!s.registrarVenda("SSD480", 0));               // quantidade inválida
    assert(!s.registrarVenda("NADA", 1));                 // SKU inexistente
    assert(s.registrarVenda("SSD480", 3));                // pode zerar
    assert(s.obterProduto("SSD480")->quantidadeAtual == 0);
}

void unit_ServicoEstoque_registrarEntrada(void) {
    unit::ProdutoRepoFake repo;
    ServicoEstoqueHandle s(repo);
    s.cadastrarProduto(unit::produto(5));
    assert(s.registrarEntrada("SSD480", 15));
    assert(s.obterProduto("SSD480")->quantidadeAtual == 20);
    assert(!s.registrarEntrada("SSD480", -1));
    assert(!s.registrarEntrada("NADA", 1));
}

void run_unit_tests_ServicoEstoque(void) {
    unit_ServicoEstoque_constructor();
    unit_ServicoEstoque_criar();
    unit_ServicoEstoque_cadastrarProduto();
    unit_ServicoEstoque_obterProduto();
    unit_ServicoEstoque_listarProdutos();
    unit_ServicoEstoque_registrarVenda();
    unit_ServicoEstoque_registrarEntrada();
}

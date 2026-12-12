#include "unit_common.h"
#include "unit_ProdutoRepositorioSqlite.h"

#include "GerenciadorConexao.hpp"
#include "ProdutoRepositorioSqlite.hpp"

using namespace autoestoque;

namespace { void banco() { GerenciadorConexao::instancia().abrir(":memory:"); } }

void unit_ProdutoRepositorioSqlite_salvar(void) {
    banco();
    ProdutoRepositorioSqliteHandle r;
    r.salvar(unit::produto(5));
    assert(r.listar().size() == 1);
    r.salvar(unit::produto(12));                          // upsert
    assert(r.listar().size() == 1 && r.buscar("SSD480")->quantidadeAtual == 12);
}

void unit_ProdutoRepositorioSqlite_buscar(void) {
    banco();
    ProdutoRepositorioSqliteHandle r;
    r.salvar({"A'; DROP TABLE produto;--", "F", 1, 2, 3});     // parâmetros ligados: sem injeção de SQL
    const auto p = r.buscar("A'; DROP TABLE produto;--");
    assert(p && p->fornecedorId == "F" && p->quantidadeAtual == 1 && p->pontoPedido == 2 && p->estoqueMaximo == 3);
    assert(!r.buscar("INEXISTENTE").has_value());
    assert(r.listar().size() == 1);                              // a tabela continua existindo
}

void unit_ProdutoRepositorioSqlite_listar(void) {
    banco();
    ProdutoRepositorioSqliteHandle r;
    assert(r.listar().empty());
    r.salvar({"B", "F", 1, 1, 2});
    r.salvar({"A", "F", 1, 1, 2});
    const auto l = r.listar();
    assert(l.size() == 2 && l[0].sku == "A" && l[1].sku == "B");   // ordenado por SKU
}

void unit_ProdutoRepositorioSqlite_remover(void) {
    banco();
    ProdutoRepositorioSqliteHandle r;
    r.salvar(unit::produto(5));
    assert(r.remover("SSD480"));
    assert(!r.remover("SSD480"));
    assert(r.listar().empty());
}

void run_unit_tests_ProdutoRepositorioSqlite(void) {
    unit_ProdutoRepositorioSqlite_salvar();
    unit_ProdutoRepositorioSqlite_buscar();
    unit_ProdutoRepositorioSqlite_listar();
    unit_ProdutoRepositorioSqlite_remover();
}

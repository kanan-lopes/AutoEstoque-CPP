#include "unit_common.h"
#include "unit_FabricaDadosSqlite.h"

#include <cstdio>
#include <stdexcept>
#include "FabricaDadosSqlite.hpp"
#include "GerenciadorConexao.hpp"

using namespace autoestoque;

void unit_FabricaDadosSqlite_criarSqlite(void) {
    auto f = IFabricaDados::criarSqlite(":memory:");
    assert(f != nullptr && GerenciadorConexao::instancia().aberta());
    bool lancou = false;
    try { IFabricaDados::criarSqlite("/diretorio/que/nao/existe/x.db"); } catch (const std::runtime_error&) { lancou = true; }
    assert(lancou);

    // Persistência real: os dados sobrevivem ao fechamento do banco.
    const std::string arquivo = "unit_persistencia_tmp.db";
    std::remove(arquivo.c_str());
    {
        auto g = IFabricaDados::criarSqlite(arquivo);
        g->criarProdutoRepositorio()->salvar(unit::produto(7));
    }
    GerenciadorConexao::instancia().fechar();
    {
        auto g = IFabricaDados::criarSqlite(arquivo);
        const auto p = g->criarProdutoRepositorio()->buscar("SSD480");
        assert(p && p->quantidadeAtual == 7);
    }
    GerenciadorConexao::instancia().fechar();
    std::remove(arquivo.c_str());
}

void unit_FabricaDadosSqlite_criarProdutoRepositorio(void) {
    FabricaDadosSqliteHandle f(":memory:");
    auto r = f.criarProdutoRepositorio();
    assert(r != nullptr);
    r->salvar(unit::produto(5));
    assert(r->listar().size() == 1);
}

void unit_FabricaDadosSqlite_criarOfertaRepositorio(void) {
    FabricaDadosSqliteHandle f(":memory:");
    auto r = f.criarOfertaRepositorio();
    assert(r != nullptr);
    r->salvar("X", {"L", 1.0, 1});
    assert(r->consultar("X").size() == 1);
}

void unit_FabricaDadosSqlite_criarPedidoRepositorio(void) {
    FabricaDadosSqliteHandle f(":memory:");
    auto r = f.criarPedidoRepositorio();
    assert(r != nullptr);
    r->enviar({"X", "F", "L", 1});
    assert(r->listar().size() == 1);
}

void run_unit_tests_FabricaDadosSqlite(void) {
    unit_FabricaDadosSqlite_criarSqlite();
    unit_FabricaDadosSqlite_criarProdutoRepositorio();
    unit_FabricaDadosSqlite_criarOfertaRepositorio();
    unit_FabricaDadosSqlite_criarPedidoRepositorio();
}

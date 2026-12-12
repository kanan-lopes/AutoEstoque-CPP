#include "unit_common.h"
#include "unit_PedidoRepositorioSqlite.h"

#include "GerenciadorConexao.hpp"
#include "PedidoRepositorioSqlite.hpp"

using namespace autoestoque;

namespace { void banco() { GerenciadorConexao::instancia().abrir(":memory:"); } }

void unit_PedidoRepositorioSqlite_enviar(void) {
    banco();
    PedidoRepositorioSqliteHandle r;
    assert(r.enviar({"SSD480", "FORN01", "MATRIZ", 15}));
    assert(r.listar().size() == 1);
}

void unit_PedidoRepositorioSqlite_listar(void) {
    banco();
    PedidoRepositorioSqliteHandle r;
    assert(r.listar().empty());
    r.enviar({"A", "F1", "L1", 1});
    r.enviar({"B", "F2", "L2", 2});
    const auto l = r.listar();
    assert(l.size() == 2 && l[0].sku == "A" && l[1].sku == "B");      // ordem de inserção
    assert(l[1].fornecedorId == "F2" && l[1].lojaSolicitante == "L2" && l[1].quantidade == 2);
}

void run_unit_tests_PedidoRepositorioSqlite(void) {
    unit_PedidoRepositorioSqlite_enviar();
    unit_PedidoRepositorioSqlite_listar();
}

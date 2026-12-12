#include "unit_common.h"
#include "unit_OfertaRepositorioSqlite.h"

#include "GerenciadorConexao.hpp"
#include "OfertaRepositorioSqlite.hpp"

using namespace autoestoque;

namespace { void banco() { GerenciadorConexao::instancia().abrir(":memory:"); } }

void unit_OfertaRepositorioSqlite_salvar(void) {
    banco();
    OfertaRepositorioSqliteHandle r;
    r.salvar("SSD480", {"F1", 4.5, 8});
    r.salvar("SSD480", {"F1", 3.5, 9});                  // upsert por (sku, loja)
    const auto o = r.consultar("SSD480");
    assert(o.size() == 1 && o[0].distanciaKm == 3.5 && o[0].quantidade == 9);
}

void unit_OfertaRepositorioSqlite_consultar(void) {
    banco();
    OfertaRepositorioSqliteHandle r;
    assert(r.consultar("SSD480").empty());
    r.salvar("SSD480", {"B", 5.0, 1});
    r.salvar("SSD480", {"A", 5.0, 2});
    r.salvar("SSD480", {"C", 1.0, 3});
    r.salvar("OUTRO", {"Z", 0.1, 4});
    const auto o = r.consultar("SSD480");
    assert(o.size() == 3 && o[0].lojaId == "C" && o[1].lojaId == "A" && o[2].lojaId == "B");
}

void run_unit_tests_OfertaRepositorioSqlite(void) {
    unit_OfertaRepositorioSqlite_salvar();
    unit_OfertaRepositorioSqlite_consultar();
}

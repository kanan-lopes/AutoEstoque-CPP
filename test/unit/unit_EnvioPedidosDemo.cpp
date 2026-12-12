#include "unit_common.h"
#include "unit_EnvioPedidosDemo.h"

#include "demo/SimulacaoReposicao.hpp"

using namespace autoestoque;

void unit_EnvioPedidosDemo_enviar(void) {
    EnvioPedidosDemoHandle e;
    assert(e.enviar({"A", "F", "L", 1}));
    assert(e.enviar({"B", "F", "L", 2}));
}

void unit_EnvioPedidosDemo_pedidosRegistrados(void) {
    EnvioPedidosDemoHandle e;
    assert(e.pedidosRegistrados().empty());
    e.enviar({"A", "F", "L", 1});
    assert(e.pedidosRegistrados().size() == 1 && e.pedidosRegistrados()[0].sku == "A");
}

void run_unit_tests_EnvioPedidosDemo(void) {
    unit_EnvioPedidosDemo_enviar();
    unit_EnvioPedidosDemo_pedidosRegistrados();
}

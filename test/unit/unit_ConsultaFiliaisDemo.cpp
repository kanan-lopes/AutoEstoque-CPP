#include "unit_common.h"
#include "unit_ConsultaFiliaisDemo.h"

#include "demo/SimulacaoReposicao.hpp"

using namespace autoestoque;

void unit_ConsultaFiliaisDemo_consultar(void) {
    ConsultaFiliaisDemoHandle c;
    assert(c.consultar("SSD480").size() == 3);
    assert(c.consultar("OUTRO").empty());
}

void run_unit_tests_ConsultaFiliaisDemo(void) {
    unit_ConsultaFiliaisDemo_consultar();
}

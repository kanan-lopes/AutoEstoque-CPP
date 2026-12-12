#include "unit_common.h"
#include "unit_PoliticaLoteMultiplo.h"

#include <stdexcept>
#include "demo/PoliticaLoteMultiplo.hpp"

using namespace autoestoque;

void unit_PoliticaLoteMultiplo_constructor(void) {
    PoliticaLoteMultiploHandle p(5);
    assert(p.numReferencias() == 1);
    bool lancou = false;
    try { PoliticaLoteMultiploHandle invalida(0); } catch (const std::invalid_argument&) { lancou = true; }
    assert(lancou);
}

void unit_PoliticaLoteMultiplo_precisaRepor(void) {
    PoliticaLoteMultiploHandle p(5);
    assert(p.precisaRepor(unit::produto(5)));
    assert(!p.precisaRepor(unit::produto(6)));
}

void unit_PoliticaLoteMultiplo_quantidadeDoPedido(void) {
    PoliticaLoteMultiploHandle p(5);
    assert(p.quantidadeDoPedido(unit::produto(5)) == 15);    // falta 15: já múltiplo
    assert(p.quantidadeDoPedido(unit::produto(8)) == 15);    // falta 12: arredonda para 15
    assert(p.quantidadeDoPedido(unit::produto(20)) == 0);    // nada a pedir
}

void unit_PoliticaLoteMultiplo_lote(void) {
    assert(PoliticaLoteMultiploHandle(7).lote() == 7);
}

void run_unit_tests_PoliticaLoteMultiplo(void) {
    unit_PoliticaLoteMultiplo_constructor();
    unit_PoliticaLoteMultiplo_precisaRepor();
    unit_PoliticaLoteMultiplo_quantidadeDoPedido();
    unit_PoliticaLoteMultiplo_lote();
}

#include "unit_common.h"
#include "unit_PoliticaReposicaoPadrao.h"

#include "PoliticaReposicaoPadrao.hpp"

using namespace autoestoque;

void unit_PoliticaReposicaoPadrao_constructor(void) {
    PoliticaReposicaoPadraoHandle p;
    assert(p.numReferencias() == 1);
}

void unit_PoliticaReposicaoPadrao_criarPadrao(void) {
    auto p = IPoliticaReposicao::criarPadrao();
    assert(p != nullptr && p->precisaRepor(unit::produto(5)));
}

void unit_PoliticaReposicaoPadrao_precisaRepor(void) {
    PoliticaReposicaoPadraoHandle p;
    assert(p.precisaRepor(unit::produto(4)));     // abaixo do ponto
    assert(p.precisaRepor(unit::produto(5)));     // exatamente no ponto
    assert(!p.precisaRepor(unit::produto(6)));    // acima
}

void unit_PoliticaReposicaoPadrao_quantidadeDoPedido(void) {
    PoliticaReposicaoPadraoHandle p;
    assert(p.quantidadeDoPedido(unit::produto(5)) == 15);
    assert(p.quantidadeDoPedido(unit::produto(20)) == 0);
    assert(p.quantidadeDoPedido(unit::produto(25)) < 0);
}

void run_unit_tests_PoliticaReposicaoPadrao(void) {
    unit_PoliticaReposicaoPadrao_constructor();
    unit_PoliticaReposicaoPadrao_criarPadrao();
    unit_PoliticaReposicaoPadrao_precisaRepor();
    unit_PoliticaReposicaoPadrao_quantidadeDoPedido();
}

#include "unit_common.h"
#include "unit_tests.h"

using namespace autoestoque;

void unit_produtoValido(void) {
    assert(produtoValido({"A", "F", 5, 5, 20}));
    assert(produtoValido({"A", "F", 0, 0, 0}));            // limites zerados são válidos
    assert(!produtoValido({"", "F", 5, 5, 20}));           // sem SKU
    assert(!produtoValido({"A", "", 5, 5, 20}));           // sem fornecedor
    assert(!produtoValido({"A", "F", -1, 5, 20}));         // quantidade negativa
    assert(!produtoValido({"A", "F", 5, -1, 20}));         // ponto negativo
    assert(!produtoValido({"A", "F", 5, 10, 9}));          // máximo < ponto
}

void run_unit_tests_globals(void) {
    unit_produtoValido();
}

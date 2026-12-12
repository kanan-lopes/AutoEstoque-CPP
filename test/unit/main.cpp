#include "unit_tests.h"
#include "unit_Handle.hpp"
#include <exception>
#include <iostream>

int main() {
    try {
        executarTestesUnitarios();
        run_unit_tests_Handle();
        std::cout << "PASS: testes unitarios e Handle/Body aprovados\n";
    } catch (const std::exception& erro) {
        std::cerr << "FALHA nos testes unitarios: " << erro.what() << '\n';
        return 1;
    }
    return 0;
}

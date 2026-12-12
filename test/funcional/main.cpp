#include "funcional_tests.h"

#include <exception>
#include <iostream>

int main() {
    try {
        consultarDisponibilidadeFuncionalTest();
        std::cout << "PASS F01 - Consultar estoque em loja proxima\n";
        sugerirTransferenciaFuncionalTest();
        std::cout << "PASS F02 - Sugerir transferencia\n";
        gerarPedidoAoFornecedorFuncionalTest();
        std::cout << "PASS F03 - Gerar pedido ao fornecedor\n";
        persistenciaFuncionalTest();
        std::cout << "PASS F04 - Persistencia em SQLite\n";
        redeCompostaFuncionalTest();
        std::cout << "PASS F05 - Rede composta de filiais\n";
        politicaCustomizadaFuncionalTest();
        std::cout << "PASS F06 - Politica de reposicao customizada\n";
    } catch (const std::exception& erro) {
        std::cerr << "FALHA nos testes funcionais: " << erro.what() << '\n';
        return 1;
    }
    std::cout << "TOTAL: 6/6 testes funcionais aprovados\n";
    return 0;
}

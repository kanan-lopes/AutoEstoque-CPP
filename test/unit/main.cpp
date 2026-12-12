/*!
 * \file main.cpp
 * \brief Executa todos os testes unitários (um run_unit_tests_<Classe> por classe).
 */
#include <iostream>

#include "unit_tests.h"
#include "unit_Body.h"
#include "unit_Handle.h"
#include "unit_ServicoReposicao.h"
#include "unit_PoliticaReposicaoPadrao.h"
#include "unit_PoliticaLoteMultiplo.h"
#include "unit_ConsultaFiliaisComposta.h"
#include "unit_ServicoEstoque.h"
#include "unit_GerenciadorConexao.h"
#include "unit_ProdutoRepositorioSqlite.h"
#include "unit_OfertaRepositorioSqlite.h"
#include "unit_PedidoRepositorioSqlite.h"
#include "unit_FabricaDadosSqlite.h"
#include "unit_ApresentacaoConsole.h"
#include "unit_ConsultaFiliaisDemo.h"
#include "unit_EnvioPedidosDemo.h"

#define EXECUTAR(nome) do { run_unit_tests_##nome(); std::cout << "PASS unit " #nome "\n"; } while (0)

int main() {
    EXECUTAR(globals);
    EXECUTAR(Body);
    EXECUTAR(Handle);
    EXECUTAR(ServicoReposicao);
    EXECUTAR(PoliticaReposicaoPadrao);
    EXECUTAR(PoliticaLoteMultiplo);
    EXECUTAR(ConsultaFiliaisComposta);
    EXECUTAR(ServicoEstoque);
    EXECUTAR(GerenciadorConexao);
    EXECUTAR(ProdutoRepositorioSqlite);
    EXECUTAR(OfertaRepositorioSqlite);
    EXECUTAR(PedidoRepositorioSqlite);
    EXECUTAR(FabricaDadosSqlite);
    EXECUTAR(ApresentacaoConsole);
    EXECUTAR(ConsultaFiliaisDemo);
    EXECUTAR(EnvioPedidosDemo);
    std::cout << "TOTAL: todos os testes unitarios aprovados\n";
    return 0;
}

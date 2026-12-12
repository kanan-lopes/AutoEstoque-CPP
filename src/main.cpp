/*!
 * \file main.cpp
 * \brief Executável do produto: raiz de composição (composition root).
 *
 * É o único lugar que conhece as três camadas ao mesmo tempo. Cria os
 * componentes concretos através das fábricas e INJETA cada um deles nos
 * componentes que dependem dele:
 *
 * \verbatim
 *   apresentação (ae_apresentacao) --usa--> negócio (ae_negocio) --usa--> dados (ae_dados)
 * \endverbatim
 *
 * Uso: autoestoque [arquivo.db]   (padrão: autoestoque.db; ":memory:" para volátil)
 */
#include <iostream>
#include <string>

#include "IApresentacao.hpp"
#include "IFabricaDados.hpp"
#include "IServicoEstoque.hpp"
#include "IServicoReposicao.hpp"
#include "demo/PoliticaLoteMultiplo.hpp"

using namespace autoestoque;

/// Ponto de entrada do programa.
int main(int argc, char* argv[]) {
    const std::string caminhoBanco = (argc > 1) ? argv[1] : "autoestoque.db";

    try {
        // Camada de dados (Abstract Factory -> repositórios SQLite).
        auto fabrica = IFabricaDados::criarSqlite(caminhoBanco);
        auto produtos = fabrica->criarProdutoRepositorio();
        auto ofertas = fabrica->criarOfertaRepositorio();
        auto pedidos = fabrica->criarPedidoRepositorio();

        // Camada de negócio (Factory Method); o repositório de ofertas é uma
        // IConsultaFiliais e o de pedidos é uma IEnvioPedidos.
        // Inversão de controle: a aplicação injeta a política de reposição.
        auto politica = std::make_shared<PoliticaLoteMultiploHandle>(5);
        auto reposicao = IServicoReposicao::criar(*ofertas, *pedidos, ConfiguracaoReposicao{10.0, 3}, politica);
        auto estoque = IServicoEstoque::criar(*produtos);

        // Camada de apresentação.
        auto tela = IApresentacao::criarConsole(*reposicao, *estoque, *pedidos, *ofertas, std::cin, std::cout);
        return tela->executar();
    } catch (const std::exception& e) {
        std::cerr << "Erro fatal: " << e.what() << '\n';
        return 1;
    }
}

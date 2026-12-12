/*!
 * \file FabricaDadosSqlite.cpp
 * \brief Fábrica da família de repositórios SQLite.
 */
#include "FabricaDadosSqlite.hpp"

#include "GerenciadorConexao.hpp"
#include "OfertaRepositorioSqlite.hpp"
#include "PedidoRepositorioSqlite.hpp"
#include "ProdutoRepositorioSqlite.hpp"

namespace autoestoque {

std::unique_ptr<IFabricaDados> IFabricaDados::criarSqlite(const std::string& caminho) {
    return std::make_unique<FabricaDadosSqliteHandle>(caminho);
}

FabricaDadosSqliteBody::FabricaDadosSqliteBody(const std::string& caminho) {
    GerenciadorConexao::instancia().abrir(caminho);
}

std::unique_ptr<IProdutoRepositorio> FabricaDadosSqliteBody::criarProdutoRepositorio() const {
    return std::make_unique<ProdutoRepositorioSqliteHandle>();
}

std::unique_ptr<IOfertaRepositorio> FabricaDadosSqliteBody::criarOfertaRepositorio() const {
    return std::make_unique<OfertaRepositorioSqliteHandle>();
}

std::unique_ptr<IPedidoRepositorio> FabricaDadosSqliteBody::criarPedidoRepositorio() const {
    return std::make_unique<PedidoRepositorioSqliteHandle>();
}

} // namespace autoestoque

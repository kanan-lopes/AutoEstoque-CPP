/*!
 * \file IFabricaDados.hpp
 * \brief Abstract Factory da camada de dados.
 */
#pragma once

#include <memory>
#include <string>
#include "Exportacao.hpp"
#include "IOfertaRepositorio.hpp"
#include "IPedidoRepositorio.hpp"
#include "IProdutoRepositorio.hpp"

namespace autoestoque {

/*!
 * \brief Abstract Factory: cria a família de repositórios de um mesmo banco.
 *
 * Hoje existe a família SQLite; trocar de banco (MySQL, PostgreSQL) significa
 * apenas fornecer outra fábrica concreta, sem alterar negócio ou apresentação.
 */
class IFabricaDados {
public:
    virtual ~IFabricaDados() = default;

    /*!
     * \brief Cria a fábrica SQLite e abre (criando, se preciso) o banco.
     * \param caminho arquivo do banco, ou \c ":memory:" para banco volátil
     * \throws std::runtime_error se o banco não puder ser aberto
     */
    static AE_DADOS_API std::unique_ptr<IFabricaDados> criarSqlite(const std::string& caminho);

    /// Cria o repositório de produtos.
    virtual std::unique_ptr<IProdutoRepositorio> criarProdutoRepositorio() const = 0;
    /// Cria o repositório de ofertas por filial.
    virtual std::unique_ptr<IOfertaRepositorio> criarOfertaRepositorio() const = 0;
    /// Cria o repositório de pedidos.
    virtual std::unique_ptr<IPedidoRepositorio> criarPedidoRepositorio() const = 0;
};

} // namespace autoestoque

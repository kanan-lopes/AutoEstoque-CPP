/*!
 * \file FabricaDadosSqlite.hpp
 * \brief Fábrica concreta (Abstract Factory) da família SQLite (Handle/Body).
 */
#pragma once

#include "Exportacao.hpp"
#include "HandleBody.hpp"
#include "IFabricaDados.hpp"

namespace autoestoque {

/// Body: abre o banco via Singleton e cria os repositórios SQLite.
class AE_DADOS_API FabricaDadosSqliteBody : public Body {
public:
    /// \throws std::runtime_error se o banco não abrir.
    explicit FabricaDadosSqliteBody(const std::string& caminho);

    /// Cria o repositório de produtos SQLite.
    std::unique_ptr<IProdutoRepositorio> criarProdutoRepositorio() const;
    /// Cria o repositório de ofertas SQLite.
    std::unique_ptr<IOfertaRepositorio> criarOfertaRepositorio() const;
    /// Cria o repositório de pedidos SQLite.
    std::unique_ptr<IPedidoRepositorio> criarPedidoRepositorio() const;
};

/// Handle da fábrica SQLite.
class AE_DADOS_API FabricaDadosSqliteHandle final : public Handle<FabricaDadosSqliteBody>,
                                                    public IFabricaDados {
public:
    /// Abre o banco em \p caminho e cria o Body.
    explicit FabricaDadosSqliteHandle(const std::string& caminho)
        : Handle<FabricaDadosSqliteBody>(new FabricaDadosSqliteBody(caminho)) {}

    std::unique_ptr<IProdutoRepositorio> criarProdutoRepositorio() const override {
        return pImpl_->criarProdutoRepositorio();
    }
    std::unique_ptr<IOfertaRepositorio> criarOfertaRepositorio() const override {
        return pImpl_->criarOfertaRepositorio();
    }
    std::unique_ptr<IPedidoRepositorio> criarPedidoRepositorio() const override {
        return pImpl_->criarPedidoRepositorio();
    }
};

} // namespace autoestoque

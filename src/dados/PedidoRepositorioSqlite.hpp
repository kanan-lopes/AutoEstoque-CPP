/*!
 * \file PedidoRepositorioSqlite.hpp
 * \brief Data Mapper de Pedido para SQLite (Handle/Body).
 */
#pragma once

#include "Exportacao.hpp"
#include "HandleBody.hpp"
#include "IPedidoRepositorio.hpp"

namespace autoestoque {

/// Body: SQL e mapeamento linha <-> Pedido.
class AE_DADOS_API PedidoRepositorioSqliteBody : public Body {
public:
    /// Envia (ou registra) o pedido; \c true se aceito.
    bool enviar(const Pedido& pedido);
    /// Lista os registros.
    std::vector<Pedido> listar() const;
};

/// Handle do repositório de pedidos (também uma IEnvioPedidos).
class AE_DADOS_API PedidoRepositorioSqliteHandle final
    : public Handle<PedidoRepositorioSqliteBody>, public IPedidoRepositorio {
public:
    PedidoRepositorioSqliteHandle() = default;

    bool enviar(const Pedido& pedido) override { return pImpl_->enviar(pedido); }
    std::vector<Pedido> listar() const override { return pImpl_->listar(); }
};

} // namespace autoestoque

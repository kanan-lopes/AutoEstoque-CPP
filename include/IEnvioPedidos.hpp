/*!
 * \file IEnvioPedidos.hpp
 * \brief Porta de saída: envio de pedidos ao fornecedor.
 */
#pragma once

#include "TiposDominio.hpp"

namespace autoestoque {

/// Porta de saída para envio de pedidos de compra ao fornecedor padrão.
class IEnvioPedidos {
public:
    virtual ~IEnvioPedidos() = default;

    /*!
     * \brief Envia (ou registra) um pedido.
     * \param pedido pedido a enviar
     * \return \c true se o pedido foi aceito
     */
    virtual bool enviar(const Pedido& pedido) = 0;
};

} // namespace autoestoque

/*!
 * \file IPedidoRepositorio.hpp
 * \brief Porta de persistência de pedidos.
 */
#pragma once

#include <vector>
#include "IEnvioPedidos.hpp"

namespace autoestoque {

/*!
 * \brief Repositório de pedidos.
 *
 * Como o envio ao fornecedor é simulado neste produto, \c enviar() grava o
 * pedido na base; \c listar() devolve o histórico.
 */
class IPedidoRepositorio : public IEnvioPedidos {
public:
    ~IPedidoRepositorio() override = default;

    /// Pedidos gravados, do mais antigo para o mais recente.
    virtual std::vector<Pedido> listar() const = 0;
};

} // namespace autoestoque

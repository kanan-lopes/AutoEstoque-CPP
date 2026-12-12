#pragma once

#include <vector>
#include "IEnvioPedidos.hpp"

namespace autoestoque {

class IPedidoRepositorio : public IEnvioPedidos {
public:
    virtual ~IPedidoRepositorio() = default;

    virtual std::vector<Pedido> listar() const = 0;
};

} // namespace autoestoque

#pragma once

#include <memory>
#include <string>
#include "IProdutoRepositorio.hpp"
#include "IOfertaRepositorio.hpp"
#include "IPedidoRepositorio.hpp"
#include "Exportacao.hpp"

namespace autoestoque {

class IFabricaDados {
public:
    virtual ~IFabricaDados() = default;

    static AE_DADOS_API std::unique_ptr<IFabricaDados> criarSqlite(const std::string& caminho);
    virtual std::unique_ptr<IProdutoRepositorio> criarProdutoRepositorio() const = 0;
    virtual std::unique_ptr<IOfertaRepositorio> criarOfertaRepositorio() const = 0;
    virtual std::unique_ptr<IPedidoRepositorio> criarPedidoRepositorio() const = 0;
};

} // namespace autoestoque

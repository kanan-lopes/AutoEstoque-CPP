#pragma once

#include <optional>
#include <string>
#include <vector>
#include "TiposDominio.hpp"

namespace autoestoque {

class IProdutoRepositorio {
public:
    virtual ~IProdutoRepositorio() = default;

    virtual void salvar(const Produto& produto) = 0;
    virtual std::optional<Produto> buscar(const std::string& sku) const = 0;
    virtual std::vector<Produto> listar() const = 0;
    virtual bool remover(const std::string& sku) = 0;
};

} // namespace autoestoque

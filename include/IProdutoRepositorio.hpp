/*!
 * \file IProdutoRepositorio.hpp
 * \brief Porta de persistência de produtos (camada de dados).
 */
#pragma once

#include <optional>
#include <string>
#include <vector>
#include "TiposDominio.hpp"

namespace autoestoque {

/// Repositório de produtos (contrato do Data Mapper de Produto).
class IProdutoRepositorio {
public:
    virtual ~IProdutoRepositorio() = default;

    /// Insere o produto ou atualiza o existente com o mesmo SKU.
    virtual void salvar(const Produto& produto) = 0;

    /// Busca por SKU; vazio se não existir.
    virtual std::optional<Produto> buscar(const std::string& sku) const = 0;

    /// Todos os produtos, ordenados por SKU.
    virtual std::vector<Produto> listar() const = 0;

    /// Remove o produto; \c true se existia.
    virtual bool remover(const std::string& sku) = 0;
};

} // namespace autoestoque

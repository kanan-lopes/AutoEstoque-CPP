#pragma once

#include <memory>
#include <optional>
#include <string>
#include <vector>
#include "IProdutoRepositorio.hpp"
#include "Exportacao.hpp"

namespace autoestoque {

class IServicoEstoque {
public:
    virtual ~IServicoEstoque() = default;

    static AE_NEGOCIO_API std::unique_ptr<IServicoEstoque> criar(IProdutoRepositorio& repositorio);
    virtual void cadastrarProduto(const Produto& produto) = 0;
    virtual std::optional<Produto> obterProduto(const std::string& sku) const = 0;
    virtual std::vector<Produto> listarProdutos() const = 0;
    virtual bool registrarVenda(const std::string& sku, int quantidade) = 0;
    virtual bool registrarEntrada(const std::string& sku, int quantidade) = 0;
};

} // namespace autoestoque

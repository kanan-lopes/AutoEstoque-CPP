/*!
 * \file ServicoEstoqueImpl.hpp
 * \brief Implementação concreta (Handle/Body) do serviço de estoque.
 */
#pragma once

#include "Exportacao.hpp"
#include "HandleBody.hpp"
#include "IServicoEstoque.hpp"

namespace autoestoque {

/// Body: casos de uso de estoque sobre um IProdutoRepositorio injetado.
class AE_NEGOCIO_API ServicoEstoqueBody : public Body {
public:
    /// Usa o repositório injetado.
    explicit ServicoEstoqueBody(IProdutoRepositorio& repositorio);

    /// Valida e salva o produto.
    void cadastrarProduto(const Produto& produto);
    /// Busca o produto pelo SKU.
    std::optional<Produto> obterProduto(const std::string& sku) const;
    /// Lista todos os produtos.
    std::vector<Produto> listarProdutos() const;
    /// Baixa estoque; \c false se SKU inexistente ou saldo insuficiente.
    bool registrarVenda(const std::string& sku, int quantidade);
    /// Soma ao estoque; \c false se SKU inexistente.
    bool registrarEntrada(const std::string& sku, int quantidade);

private:
    /// Repositório de produtos injetado.
    IProdutoRepositorio& repositorio_;
};

/// Handle do serviço de estoque.
class AE_NEGOCIO_API ServicoEstoqueHandle final : public Handle<ServicoEstoqueBody>,
                                                  public IServicoEstoque {
public:
    /// Cria o Body com o repositório injetado.
    explicit ServicoEstoqueHandle(IProdutoRepositorio& repositorio)
        : Handle<ServicoEstoqueBody>(new ServicoEstoqueBody(repositorio)) {}

    void cadastrarProduto(const Produto& produto) override { pImpl_->cadastrarProduto(produto); }
    std::optional<Produto> obterProduto(const std::string& sku) const override {
        return pImpl_->obterProduto(sku);
    }
    std::vector<Produto> listarProdutos() const override { return pImpl_->listarProdutos(); }
    bool registrarVenda(const std::string& sku, int quantidade) override {
        return pImpl_->registrarVenda(sku, quantidade);
    }
    bool registrarEntrada(const std::string& sku, int quantidade) override {
        return pImpl_->registrarEntrada(sku, quantidade);
    }
};

} // namespace autoestoque

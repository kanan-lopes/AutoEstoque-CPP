/*!
 * \file IServicoEstoque.hpp
 * \brief Serviço de negócio para manter o cadastro e as movimentações de estoque.
 */
#pragma once

#include <memory>
#include <optional>
#include <string>
#include <vector>
#include "Exportacao.hpp"
#include "IProdutoRepositorio.hpp"
#include "TiposDominio.hpp"

namespace autoestoque {

/// Casos de uso de estoque; persiste através de um IProdutoRepositorio injetado.
class IServicoEstoque {
public:
    virtual ~IServicoEstoque() = default;

    /// Factory Method (o repositório é injetado, não criado aqui).
    static AE_NEGOCIO_API std::unique_ptr<IServicoEstoque> criar(IProdutoRepositorio& repositorio);

    /// Cadastra ou atualiza um produto. \throws std::invalid_argument se inválido.
    virtual void cadastrarProduto(const Produto& produto) = 0;

    /// Busca um produto pelo SKU.
    virtual std::optional<Produto> obterProduto(const std::string& sku) const = 0;

    /// Lista todos os produtos cadastrados.
    virtual std::vector<Produto> listarProdutos() const = 0;

    /// Baixa \p quantidade unidades; \c false se SKU inexistente ou saldo insuficiente.
    virtual bool registrarVenda(const std::string& sku, int quantidade) = 0;

    /// Soma \p quantidade unidades (recebimento); \c false se SKU inexistente.
    virtual bool registrarEntrada(const std::string& sku, int quantidade) = 0;
};

} // namespace autoestoque

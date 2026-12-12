/*!
 * \file ProdutoRepositorioSqlite.hpp
 * \brief Data Mapper de Produto para SQLite (Handle/Body).
 *
 * Data Mapper: a struct \c Produto do domínio não conhece o banco; esta classe
 * é a única que traduz entre linhas da tabela \c produto e objetos Produto.
 */
#pragma once

#include "Exportacao.hpp"
#include "HandleBody.hpp"
#include "IProdutoRepositorio.hpp"

namespace autoestoque {

/// Body: SQL e mapeamento linha <-> Produto.
class AE_DADOS_API ProdutoRepositorioSqliteBody : public Body {
public:
    /// Insere ou atualiza (upsert).
    void salvar(const Produto& produto);
    /// Busca por SKU.
    std::optional<Produto> buscar(const std::string& sku) const;
    /// Lista os registros.
    std::vector<Produto> listar() const;
    /// Remove por SKU; \c true se existia.
    bool remover(const std::string& sku);
};

/// Handle do repositório de produtos.
class AE_DADOS_API ProdutoRepositorioSqliteHandle final
    : public Handle<ProdutoRepositorioSqliteBody>, public IProdutoRepositorio {
public:
    ProdutoRepositorioSqliteHandle() = default;

    void salvar(const Produto& produto) override { pImpl_->salvar(produto); }
    std::optional<Produto> buscar(const std::string& sku) const override {
        return pImpl_->buscar(sku);
    }
    std::vector<Produto> listar() const override { return pImpl_->listar(); }
    bool remover(const std::string& sku) override { return pImpl_->remover(sku); }
};

} // namespace autoestoque

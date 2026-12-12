/*!
 * \file PoliticaReposicaoPadrao.hpp
 * \brief Política de reposição padrão (Handle/Body).
 */
#pragma once

#include "Exportacao.hpp"
#include "HandleBody.hpp"
#include "IPoliticaReposicao.hpp"

namespace autoestoque {

/// Body: repõe quando quantidade <= ponto de pedido, até o estoque máximo.
class AE_NEGOCIO_API PoliticaReposicaoPadraoBody : public Body {
public:
    /// O produto precisa de reposição?
    bool precisaRepor(const Produto& produto) const;
    /// Quantidade a pedir ao fornecedor.
    int quantidadeDoPedido(const Produto& produto) const;
};

/// Handle da política padrão.
class AE_NEGOCIO_API PoliticaReposicaoPadraoHandle final
    : public Handle<PoliticaReposicaoPadraoBody>, public IPoliticaReposicao {
public:
    /// Cria o corpo com construtor padrão (usa o \c Handle() do template).
    PoliticaReposicaoPadraoHandle() = default;

    bool precisaRepor(const Produto& produto) const override {
        return pImpl_->precisaRepor(produto);
    }
    int quantidadeDoPedido(const Produto& produto) const override {
        return pImpl_->quantidadeDoPedido(produto);
    }
};

} // namespace autoestoque

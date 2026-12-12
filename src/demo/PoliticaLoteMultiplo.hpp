/*!
 * \file PoliticaLoteMultiplo.hpp
 * \brief Exemplo de customização do framework por inversão de controle.
 *
 * Código da APLICAÇÃO (não do framework): fornecedores que só vendem em lotes
 * fechados. O serviço de reposição chama esta política em vez da padrão.
 * A regra é escolhida em tempo de compilação, ao instanciar a classe e
 * entregá-la a IServicoReposicao::criar.
 */
#pragma once

#include <stdexcept>
#include "HandleBody.hpp"
#include "IPoliticaReposicao.hpp"

namespace autoestoque {

/// Body: repõe quando atual <= ponto, pedindo múltiplos de \c lote até cobrir o máximo.
class PoliticaLoteMultiploBody : public Body {
public:
    /// \throws std::invalid_argument se \p lote <= 0.
    explicit PoliticaLoteMultiploBody(int lote) : lote_(lote) {
        if (lote_ <= 0) throw std::invalid_argument("Lote deve ser positivo");
    }
    /// O produto precisa de reposição?
    bool precisaRepor(const Produto& p) const { return p.quantidadeAtual <= p.pontoPedido; }
    /// Quantidade a pedir ao fornecedor.
    int quantidadeDoPedido(const Produto& p) const {
        const int falta = p.estoqueMaximo - p.quantidadeAtual;
        if (falta <= 0) return 0;
        return ((falta + lote_ - 1) / lote_) * lote_;
    }
    /// Tamanho do lote.
    int lote() const { return lote_; }

private:
    /// Tamanho do lote.
    int lote_;
};

/// Handle da política de lote múltiplo.
class PoliticaLoteMultiploHandle final : public Handle<PoliticaLoteMultiploBody>,
                                         public IPoliticaReposicao {
public:
    /// Cria a política com lotes de \p lote unidades.
    explicit PoliticaLoteMultiploHandle(int lote)
        : Handle<PoliticaLoteMultiploBody>(new PoliticaLoteMultiploBody(lote)) {}

    bool precisaRepor(const Produto& p) const override { return pImpl_->precisaRepor(p); }
    int quantidadeDoPedido(const Produto& p) const override { return pImpl_->quantidadeDoPedido(p); }
    /// Tamanho do lote.
    int lote() const { return pImpl_->lote(); }
};

} // namespace autoestoque

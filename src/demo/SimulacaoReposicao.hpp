/*!
 * \file SimulacaoReposicao.hpp
 * \brief Implementações demonstrativas das portas de saída (Handle/Body).
 *
 * Não acessam rede nem banco. São compiladas junto de quem as usa (executável
 * ou teste), não fazem parte dos componentes dinâmicos.
 */
#pragma once

#include <string>
#include <vector>
#include "HandleBody.hpp"
#include "IConsultaFiliais.hpp"
#include "IEnvioPedidos.hpp"

namespace autoestoque {

/// Body: catálogo demonstrativo com o SKU \c SSD480.
class ConsultaFiliaisDemoBody : public Body {
public:
    /// Lista as ofertas do produto \p sku.
    std::vector<OfertaFilial> consultar(const std::string& sku) const;
};

/// Handle da consulta demonstrativa.
class ConsultaFiliaisDemoHandle final : public Handle<ConsultaFiliaisDemoBody>,
                                        public IConsultaFiliais {
public:
    ConsultaFiliaisDemoHandle() = default;
    std::vector<OfertaFilial> consultar(const std::string& sku) const override {
        return pImpl_->consultar(sku);
    }
};

/// Body: registra pedidos apenas em memória.
class EnvioPedidosDemoBody : public Body {
public:
    /// Envia (ou registra) o pedido; \c true se aceito.
    bool enviar(const Pedido& pedido);
    /// Pedidos recebidos até agora (somente leitura).
    const std::vector<Pedido>& pedidosRegistrados() const noexcept;

private:
    /// Pedidos mantidos em memória / consultados.
    std::vector<Pedido> pedidos_;
};

/// Handle do envio demonstrativo.
class EnvioPedidosDemoHandle final : public Handle<EnvioPedidosDemoBody>, public IEnvioPedidos {
public:
    EnvioPedidosDemoHandle() = default;
    bool enviar(const Pedido& pedido) override { return pImpl_->enviar(pedido); }
    /// Pedidos recebidos até agora (somente leitura).
    const std::vector<Pedido>& pedidosRegistrados() const noexcept {
        return pImpl_->pedidosRegistrados();
    }
};

} // namespace autoestoque

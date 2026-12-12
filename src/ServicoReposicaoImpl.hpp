/*!
 * \file ServicoReposicaoImpl.hpp
 * \brief Implementação concreta (Handle/Body) do serviço de reposição.
 *
 * Cabeçalho INTERNO do componente \c ae_negocio (usado também pelos testes
 * unitários). Os clientes devem usar apenas IServicoReposicao::criar.
 */
#pragma once

#include <memory>
#include <utility>
#include "Exportacao.hpp"
#include "HandleBody.hpp"
#include "IServicoReposicao.hpp"

namespace autoestoque {

/*!
 * \brief Body: regras de reposição (F01, F02, F03).
 *
 * Guarda referências para as portas de saída (injeção de dependência) e a
 * política de reposição (inversão de controle).
 */
class AE_NEGOCIO_API ServicoReposicaoBody : public Body {
public:
    /// \throws std::invalid_argument se distância < 0 ou quantidade razoável <= 0.
    ServicoReposicaoBody(IConsultaFiliais& consulta, IEnvioPedidos& envio,
                         ConfiguracaoReposicao configuracao,
                         std::shared_ptr<IPoliticaReposicao> politica);

    /// F01: filiais elegíveis, da mais próxima à mais distante.
    std::vector<OfertaFilial> consultarDisponibilidade(const Produto& produto) const;
    /// F02: mostra a sugestão de transferência.
    SugestaoTransferencia sugerirTransferencia(const Produto& produto) const;
    /// F03: gera o pedido se necessário e sem transferência pendente.
    ResultadoPedido gerarPedidoAoFornecedor(const Produto& produto,
                                            const std::string& lojaSolicitante,
                                            bool transferenciaRecusada);

private:
    /// Porta de consulta de filiais.
    IConsultaFiliais& consulta_;
    /// Porta de envio de pedidos.
    IEnvioPedidos& envio_;
    /// Raio máximo e disponibilidade mínima.
    ConfiguracaoReposicao configuracao_;
    /// Política de reposição (inversão de controle).
    std::shared_ptr<IPoliticaReposicao> politica_;
};

/// Handle: implementa a interface e delega ao Body compartilhado.
class AE_NEGOCIO_API ServicoReposicaoHandle final : public Handle<ServicoReposicaoBody>,
                                                    public IServicoReposicao {
public:
    /// Cria o Body com as dependências e a política injetadas.
    ServicoReposicaoHandle(IConsultaFiliais& consulta, IEnvioPedidos& envio,
                           ConfiguracaoReposicao configuracao,
                           std::shared_ptr<IPoliticaReposicao> politica)
        : Handle<ServicoReposicaoBody>(
              new ServicoReposicaoBody(consulta, envio, configuracao, std::move(politica))) {}

    std::vector<OfertaFilial> consultarDisponibilidade(const Produto& produto) const override {
        return pImpl_->consultarDisponibilidade(produto);
    }
    SugestaoTransferencia sugerirTransferencia(const Produto& produto) const override {
        return pImpl_->sugerirTransferencia(produto);
    }
    ResultadoPedido gerarPedidoAoFornecedor(const Produto& produto, const std::string& loja,
                                            bool recusada) override {
        return pImpl_->gerarPedidoAoFornecedor(produto, loja, recusada);
    }
};

} // namespace autoestoque

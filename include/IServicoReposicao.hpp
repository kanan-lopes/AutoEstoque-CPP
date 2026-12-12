/*!
 * \file IServicoReposicao.hpp
 * \brief Serviço principal da camada de lógica de negócio (F01, F02 e F03).
 */
#pragma once

#include <memory>
#include <string>
#include <vector>
#include "Exportacao.hpp"
#include "TiposDominio.hpp"
#include "IConsultaFiliais.hpp"
#include "IEnvioPedidos.hpp"
#include "IPoliticaReposicao.hpp"

namespace autoestoque {

/*!
 * \brief Interface pública do serviço de reposição.
 *
 * A implementação concreta (Handle/Body) fica oculta no componente
 * \c ae_negocio; os clientes só enxergam esta interface e as fábricas.
 */
class IServicoReposicao {
public:
    virtual ~IServicoReposicao() = default;

    /// Factory Method: raio e disponibilidade mínima, política padrão.
    static AE_NEGOCIO_API std::unique_ptr<IServicoReposicao> criar(IConsultaFiliais& consulta,
                                                                  IEnvioPedidos& envio,
                                                                  double distanciaMaxKm,
                                                                  int quantidadeRazoavel);

    /// Factory Method: configuração completa, política padrão.
    static AE_NEGOCIO_API std::unique_ptr<IServicoReposicao> criar(IConsultaFiliais& consulta,
                                                                  IEnvioPedidos& envio,
                                                                  ConfiguracaoReposicao configuracao);

    /// Factory Method com inversão de controle: a aplicação injeta a política.
    static AE_NEGOCIO_API std::unique_ptr<IServicoReposicao> criar(IConsultaFiliais& consulta,
                                                                  IEnvioPedidos& envio,
                                                                  ConfiguracaoReposicao configuracao,
                                                                  std::shared_ptr<IPoliticaReposicao> politica);

    /// F01: retorna apenas filiais dentro da distância e da disponibilidade configuradas.
    virtual std::vector<OfertaFilial> consultarDisponibilidade(const Produto& produto) const = 0;

    /// F02: sugere loja com estoque, caso o produto esteja no ponto de pedido.
    virtual SugestaoTransferencia sugerirTransferencia(const Produto& produto) const = 0;

    /// F03: gera pedido ao fornecedor se necessário e sem transferência pendente de decisão.
    virtual ResultadoPedido gerarPedidoAoFornecedor(const Produto& produto,
                                                    const std::string& lojaSolicitante,
                                                    bool transferenciaRecusada) = 0;
};

} // namespace autoestoque

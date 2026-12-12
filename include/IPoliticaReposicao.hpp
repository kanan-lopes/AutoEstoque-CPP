/*!
 * \file IPoliticaReposicao.hpp
 * \brief Ponto de inversão de controle (IoC) do framework de reposição.
 */
#pragma once

#include <memory>
#include "Exportacao.hpp"
#include "TiposDominio.hpp"

namespace autoestoque {

/*!
 * \brief Regras de reposição customizáveis pela aplicação.
 *
 * O framework (serviço de reposição) controla o fluxo e CHAMA a política; a
 * aplicação cliente decide, em tempo de compilação, quais regras valem ao
 * derivar esta interface e entregá-la a IServicoReposicao::criar. É o mesmo
 * mecanismo usado pelo estudo de caso do professor (o usuário deriva
 * \c FluxImpl e o framework invoca \c execute()).
 */
class IPoliticaReposicao {
public:
    virtual ~IPoliticaReposicao() = default;

    /// Política padrão: repõe quando quantidade <= ponto de pedido, até o máximo.
    static AE_NEGOCIO_API std::shared_ptr<IPoliticaReposicao> criarPadrao();

    /// O produto precisa de reposição?
    virtual bool precisaRepor(const Produto& produto) const = 0;

    /// Quantas unidades pedir ao fornecedor (<= 0 indica pedido impossível).
    virtual int quantidadeDoPedido(const Produto& produto) const = 0;
};

} // namespace autoestoque

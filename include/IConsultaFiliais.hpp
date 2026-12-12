/*!
 * \file IConsultaFiliais.hpp
 * \brief Porta de saída: consulta de estoque nas filiais.
 */
#pragma once

#include <string>
#include <vector>
#include "TiposDominio.hpp"

namespace autoestoque {

/// Porta de saída para consulta de estoque nas filiais da rede.
class IConsultaFiliais {
public:
    virtual ~IConsultaFiliais() = default;

    /*!
     * \brief Lista as ofertas de um produto nas filiais.
     * \param sku código do produto
     * \return ofertas conhecidas (sem filtro de elegibilidade)
     */
    virtual std::vector<OfertaFilial> consultar(const std::string& sku) const = 0;
};

} // namespace autoestoque

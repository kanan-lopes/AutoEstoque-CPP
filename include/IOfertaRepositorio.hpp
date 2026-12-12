/*!
 * \file IOfertaRepositorio.hpp
 * \brief Porta de persistência das ofertas por filial.
 */
#pragma once

#include <string>
#include "IConsultaFiliais.hpp"

namespace autoestoque {

/// Repositório de ofertas; também é uma consulta de filiais (folha do Composite).
class IOfertaRepositorio : public IConsultaFiliais {
public:
    ~IOfertaRepositorio() override = default;

    /// Insere ou atualiza a oferta de \p sku na filial \c oferta.lojaId.
    virtual void salvar(const std::string& sku, const OfertaFilial& oferta) = 0;
};

} // namespace autoestoque

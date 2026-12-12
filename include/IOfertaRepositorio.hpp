#pragma once

#include <string>
#include "IConsultaFiliais.hpp"

namespace autoestoque {

class IOfertaRepositorio : public IConsultaFiliais {
public:
    virtual ~IOfertaRepositorio() = default;

    virtual void salvar(const std::string& sku, const OfertaFilial& oferta) = 0;
};

} // namespace autoestoque

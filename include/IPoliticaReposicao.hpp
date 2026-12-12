#pragma once

#include <memory>
#include "TiposDominio.hpp"
#include "Exportacao.hpp"

namespace autoestoque {

class IPoliticaReposicao {
public:
    virtual ~IPoliticaReposicao() = default;

    static AE_NEGOCIO_API std::shared_ptr<IPoliticaReposicao> criarPadrao();
    virtual bool precisaRepor(const Produto& produto) const = 0;
    virtual int quantidadeDoPedido(const Produto& produto) const = 0;
};

} // namespace autoestoque

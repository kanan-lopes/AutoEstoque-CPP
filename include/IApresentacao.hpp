#pragma once

#include <iosfwd>
#include <memory>
#include "IServicoReposicao.hpp"
#include "IServicoEstoque.hpp"
#include "IPedidoRepositorio.hpp"
#include "IOfertaRepositorio.hpp"
#include "Exportacao.hpp"

namespace autoestoque {

class IApresentacao {
public:
    virtual ~IApresentacao() = default;

    static AE_APRESENTACAO_API std::unique_ptr<IApresentacao> criarConsole(
        IServicoReposicao& reposicao, IServicoEstoque& estoque, IPedidoRepositorio& pedidos,
        IOfertaRepositorio& ofertas, std::istream& entrada, std::ostream& saida);
    virtual int executar() = 0;
};

} // namespace autoestoque

/*!
 * \file IApresentacao.hpp
 * \brief Contrato da camada de apresentação (versão console).
 */
#pragma once

#include <iosfwd>
#include <memory>
#include "Exportacao.hpp"
#include "IOfertaRepositorio.hpp"
#include "IPedidoRepositorio.hpp"
#include "IServicoEstoque.hpp"
#include "IServicoReposicao.hpp"

namespace autoestoque {

/// Interface de uma tela/aplicação de usuário.
class IApresentacao {
public:
    virtual ~IApresentacao() = default;

    /*!
     * \brief Cria a apresentação em console com injeção de dependências.
     *
     * A apresentação só conhece interfaces da camada de negócio (e o
     * repositórios de pedidos e de ofertas, para histórico e cadastro de filiais).
     */
    static AE_APRESENTACAO_API std::unique_ptr<IApresentacao>
    criarConsole(IServicoReposicao& reposicao, IServicoEstoque& estoque,
                 IPedidoRepositorio& pedidos, IOfertaRepositorio& ofertas,
                 std::istream& entrada, std::ostream& saida);

    /// Executa o laço de interação; devolve o código de saída do programa.
    virtual int executar() = 0;
};

} // namespace autoestoque

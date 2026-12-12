/*!
 * \file ApresentacaoConsole.hpp
 * \brief Camada de apresentação em modo texto (Handle/Body).
 */
#pragma once

#include <iosfwd>
#include "Exportacao.hpp"
#include "HandleBody.hpp"
#include "IApresentacao.hpp"

namespace autoestoque {

/// Body: interpreta comandos digitados e chama apenas interfaces de negócio.
class AE_APRESENTACAO_API ApresentacaoConsoleBody : public Body {
public:
    /// Cria a apresentação com as dependências injetadas.
    ApresentacaoConsoleBody(IServicoReposicao& reposicao, IServicoEstoque& estoque,
                            IPedidoRepositorio& pedidos, IOfertaRepositorio& ofertas,
                            std::istream& entrada, std::ostream& saida);

    /// Laço principal: lê comandos até \c sair ou fim da entrada.
    int executar();

private:
    /// Imprime a lista de comandos.
    void ajuda();
    /// Interpreta e executa uma linha de comando.
    void processar(const std::string& linha);

    /// Serviço de reposição (F01-F03).
    IServicoReposicao& reposicao_;
    /// Serviço de estoque.
    IServicoEstoque& estoque_;
    /// Pedidos mantidos em memória / consultados.
    IPedidoRepositorio& pedidos_;
    /// Repositório de ofertas por filial.
    IOfertaRepositorio& ofertas_;
    /// Fluxo de entrada dos comandos.
    std::istream& entrada_;
    /// Fluxo de saída das mensagens.
    std::ostream& saida_;
};

/// Handle da apresentação em console.
class AE_APRESENTACAO_API ApresentacaoConsoleHandle final
    : public Handle<ApresentacaoConsoleBody>, public IApresentacao {
public:
    /// Cria o Body com as dependências injetadas.
    ApresentacaoConsoleHandle(IServicoReposicao& reposicao, IServicoEstoque& estoque,
                              IPedidoRepositorio& pedidos, IOfertaRepositorio& ofertas,
                              std::istream& entrada, std::ostream& saida)
        : Handle<ApresentacaoConsoleBody>(
              new ApresentacaoConsoleBody(reposicao, estoque, pedidos, ofertas, entrada, saida)) {}

    int executar() override { return pImpl_->executar(); }
};

} // namespace autoestoque

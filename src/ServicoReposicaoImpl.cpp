/*!
 * \file ServicoReposicaoImpl.cpp
 * \brief Regras de reposição e fábricas de IServicoReposicao.
 */
#include "ServicoReposicaoImpl.hpp"

#include <algorithm>
#include <stdexcept>

namespace autoestoque {

std::unique_ptr<IServicoReposicao>
IServicoReposicao::criar(IConsultaFiliais& consulta, IEnvioPedidos& envio,
                         double distanciaMaxKm, int quantidadeRazoavel) {
    return criar(consulta, envio, ConfiguracaoReposicao{distanciaMaxKm, quantidadeRazoavel});
}

std::unique_ptr<IServicoReposicao>
IServicoReposicao::criar(IConsultaFiliais& consulta, IEnvioPedidos& envio,
                         ConfiguracaoReposicao configuracao) {
    return criar(consulta, envio, configuracao, IPoliticaReposicao::criarPadrao());
}

std::unique_ptr<IServicoReposicao>
IServicoReposicao::criar(IConsultaFiliais& consulta, IEnvioPedidos& envio,
                         ConfiguracaoReposicao configuracao,
                         std::shared_ptr<IPoliticaReposicao> politica) {
    return std::make_unique<ServicoReposicaoHandle>(consulta, envio, configuracao,
                                                    std::move(politica));
}

ServicoReposicaoBody::ServicoReposicaoBody(IConsultaFiliais& consulta, IEnvioPedidos& envio,
                                           ConfiguracaoReposicao configuracao,
                                           std::shared_ptr<IPoliticaReposicao> politica)
    : consulta_(consulta), envio_(envio), configuracao_(configuracao),
      politica_(std::move(politica)) {
    if (configuracao_.distanciaMaxKm < 0 || configuracao_.quantidadeRazoavel <= 0) {
        throw std::invalid_argument("Parâmetros de reposição inválidos");
    }
    if (!politica_) {
        throw std::invalid_argument("Política de reposição nula");
    }
}

std::vector<OfertaFilial>
ServicoReposicaoBody::consultarDisponibilidade(const Produto& produto) const {
    if (!produtoValido(produto)) return {};

    std::vector<OfertaFilial> ofertas;
    for (const auto& oferta : consulta_.consultar(produto.sku)) {
        if (oferta.distanciaKm >= 0 &&
            oferta.distanciaKm <= configuracao_.distanciaMaxKm &&
            oferta.quantidade >= configuracao_.quantidadeRazoavel) {
            ofertas.push_back(oferta);
        }
    }

    std::sort(ofertas.begin(), ofertas.end(), [](const auto& a, const auto& b) {
        if (a.distanciaKm != b.distanciaKm) return a.distanciaKm < b.distanciaKm;
        return a.lojaId < b.lojaId;
    });
    return ofertas;
}

SugestaoTransferencia
ServicoReposicaoBody::sugerirTransferencia(const Produto& produto) const {
    if (!produtoValido(produto) || !politica_->precisaRepor(produto)) {
        return {false, "", 0};
    }
    const auto ofertas = consultarDisponibilidade(produto);
    if (ofertas.empty()) return {false, "", 0};
    return {true, ofertas.front().lojaId, ofertas.front().quantidade};
}

ResultadoPedido
ServicoReposicaoBody::gerarPedidoAoFornecedor(const Produto& produto,
                                              const std::string& lojaSolicitante,
                                              bool transferenciaRecusada) {
    if (!produtoValido(produto) || lojaSolicitante.empty()) {
        return {StatusPedido::DadosInvalidos, 0};
    }
    if (!politica_->precisaRepor(produto)) {
        return {StatusPedido::EstoqueAdequado, 0};
    }
    if (sugerirTransferencia(produto).disponivel && !transferenciaRecusada) {
        return {StatusPedido::AguardandoDecisao, 0};
    }

    const int quantidade = politica_->quantidadeDoPedido(produto);
    if (quantidade <= 0) return {StatusPedido::DadosInvalidos, 0};

    const Pedido pedido{produto.sku, produto.fornecedorId, lojaSolicitante, quantidade};
    if (!envio_.enviar(pedido)) return {StatusPedido::FalhaEnvio, quantidade};
    return {StatusPedido::Gerado, quantidade};
}

} // namespace autoestoque

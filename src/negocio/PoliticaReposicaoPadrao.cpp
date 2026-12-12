/*!
 * \file PoliticaReposicaoPadrao.cpp
 * \brief Política de reposição padrão e sua fábrica.
 */
#include "PoliticaReposicaoPadrao.hpp"

namespace autoestoque {

std::shared_ptr<IPoliticaReposicao> IPoliticaReposicao::criarPadrao() {
    return std::make_shared<PoliticaReposicaoPadraoHandle>();
}

bool PoliticaReposicaoPadraoBody::precisaRepor(const Produto& produto) const {
    return produto.quantidadeAtual <= produto.pontoPedido;
}

int PoliticaReposicaoPadraoBody::quantidadeDoPedido(const Produto& produto) const {
    return produto.estoqueMaximo - produto.quantidadeAtual;
}

} // namespace autoestoque

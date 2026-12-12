/*!
 * \file TiposDominio.hpp
 * \brief Tipos de dados do domínio de reposição de estoque.
 */
#pragma once

#include <string>

namespace autoestoque {

/// Produto controlado em estoque.
struct Produto {
    std::string sku;          ///< código único do produto
    std::string fornecedorId; ///< fornecedor padrão
    int quantidadeAtual;      ///< unidades em estoque
    int pontoPedido;          ///< nível em que a reposição é indicada
    int estoqueMaximo;        ///< capacidade desejada de estoque
};

/// Oferta (disponibilidade) de um produto em uma filial.
struct OfertaFilial {
    std::string lojaId; ///< identificador da filial
    double distanciaKm; ///< distância até a loja solicitante
    int quantidade;     ///< unidades disponíveis na filial
};

/// Sugestão de transferência entre lojas.
struct SugestaoTransferencia {
    bool disponivel;     ///< há filial elegível?
    std::string lojaId;  ///< filial de origem sugerida
    int quantidade;      ///< unidades disponíveis nela
};

/// Pedido de compra ao fornecedor.
struct Pedido {
    std::string sku;             ///< produto pedido
    std::string fornecedorId;    ///< fornecedor destinatário
    std::string lojaSolicitante; ///< loja que originou o pedido
    int quantidade;              ///< unidades pedidas
};

/// Situação do resultado de \c gerarPedidoAoFornecedor.
enum class StatusPedido {
    Gerado,            ///< pedido enviado
    AguardandoDecisao, ///< há transferência elegível pendente de decisão
    EstoqueAdequado,   ///< não é necessário repor
    DadosInvalidos,    ///< produto ou loja inválidos
    FalhaEnvio         ///< o envio ao fornecedor falhou
};

/// Resultado da geração de pedido.
struct ResultadoPedido {
    StatusPedido status;     ///< situação
    int quantidadeSolicitada; ///< unidades pedidas (0 se não houve pedido)
};

/// Parâmetros de elegibilidade de filiais.
struct ConfiguracaoReposicao {
    double distanciaMaxKm; ///< raio máximo (km), inclusivo
    int quantidadeRazoavel; ///< disponibilidade mínima na filial
};

/// Invariante de domínio: um produto é válido se tem SKU, fornecedor e limites coerentes.
inline bool produtoValido(const Produto& p) {
    return !p.sku.empty() && !p.fornecedorId.empty() &&
           p.quantidadeAtual >= 0 && p.pontoPedido >= 0 &&
           p.estoqueMaximo >= p.pontoPedido;
}

} // namespace autoestoque

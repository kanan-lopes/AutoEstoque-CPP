/*!
 * \file ServicoEstoqueImpl.cpp
 * \brief Casos de uso de estoque e fábrica de IServicoEstoque.
 */
#include "ServicoEstoqueImpl.hpp"

#include <stdexcept>

namespace autoestoque {

std::unique_ptr<IServicoEstoque> IServicoEstoque::criar(IProdutoRepositorio& repositorio) {
    return std::make_unique<ServicoEstoqueHandle>(repositorio);
}

ServicoEstoqueBody::ServicoEstoqueBody(IProdutoRepositorio& repositorio)
    : repositorio_(repositorio) {}

void ServicoEstoqueBody::cadastrarProduto(const Produto& produto) {
    if (!produtoValido(produto)) throw std::invalid_argument("Produto inválido");
    repositorio_.salvar(produto);
}

std::optional<Produto> ServicoEstoqueBody::obterProduto(const std::string& sku) const {
    return repositorio_.buscar(sku);
}

std::vector<Produto> ServicoEstoqueBody::listarProdutos() const { return repositorio_.listar(); }

bool ServicoEstoqueBody::registrarVenda(const std::string& sku, int quantidade) {
    if (quantidade <= 0) return false;
    auto produto = repositorio_.buscar(sku);
    if (!produto || produto->quantidadeAtual < quantidade) return false;
    produto->quantidadeAtual -= quantidade;
    repositorio_.salvar(*produto);
    return true;
}

bool ServicoEstoqueBody::registrarEntrada(const std::string& sku, int quantidade) {
    if (quantidade <= 0) return false;
    auto produto = repositorio_.buscar(sku);
    if (!produto) return false;
    produto->quantidadeAtual += quantidade;
    repositorio_.salvar(*produto);
    return true;
}

} // namespace autoestoque

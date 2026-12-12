/*!
 * \file ProdutoRepositorioSqlite.cpp
 * \brief Mapeamento Produto <-> tabela \c produto.
 */
#include "ProdutoRepositorioSqlite.hpp"
#include "ComandoSqlite.hpp"

namespace autoestoque {

namespace {
Produto lerProduto(const ComandoSqlite& c) {
    return Produto{c.colTexto(0), c.colTexto(1), c.colInteiro(2), c.colInteiro(3), c.colInteiro(4)};
}
const char* kColunas = "sku, fornecedor_id, quantidade_atual, ponto_pedido, estoque_maximo";
} // namespace

void ProdutoRepositorioSqliteBody::salvar(const Produto& p) {
    ComandoSqlite c(
        "INSERT INTO produto(sku, fornecedor_id, quantidade_atual, ponto_pedido, estoque_maximo)"
        " VALUES(?1, ?2, ?3, ?4, ?5)"
        " ON CONFLICT(sku) DO UPDATE SET fornecedor_id=?2, quantidade_atual=?3,"
        " ponto_pedido=?4, estoque_maximo=?5");
    c.texto(1, p.sku).texto(2, p.fornecedorId).inteiro(3, p.quantidadeAtual)
     .inteiro(4, p.pontoPedido).inteiro(5, p.estoqueMaximo).executar();
}

std::optional<Produto> ProdutoRepositorioSqliteBody::buscar(const std::string& sku) const {
    ComandoSqlite c(std::string("SELECT ") + kColunas + " FROM produto WHERE sku = ?1");
    c.texto(1, sku);
    if (c.proximo()) return lerProduto(c);
    return std::nullopt;
}

std::vector<Produto> ProdutoRepositorioSqliteBody::listar() const {
    ComandoSqlite c(std::string("SELECT ") + kColunas + " FROM produto ORDER BY sku");
    std::vector<Produto> r;
    while (c.proximo()) r.push_back(lerProduto(c));
    return r;
}

bool ProdutoRepositorioSqliteBody::remover(const std::string& sku) {
    ComandoSqlite c("DELETE FROM produto WHERE sku = ?1");
    c.texto(1, sku).executar();
    return c.linhasAfetadas() > 0;
}

} // namespace autoestoque

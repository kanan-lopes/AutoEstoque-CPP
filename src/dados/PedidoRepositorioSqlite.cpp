/*!
 * \file PedidoRepositorioSqlite.cpp
 * \brief Mapeamento Pedido <-> tabela \c pedido.
 */
#include "PedidoRepositorioSqlite.hpp"
#include "ComandoSqlite.hpp"

namespace autoestoque {

bool PedidoRepositorioSqliteBody::enviar(const Pedido& p) {
    ComandoSqlite c(
        "INSERT INTO pedido(sku, fornecedor_id, loja_solicitante, quantidade) VALUES(?1, ?2, ?3, ?4)");
    c.texto(1, p.sku).texto(2, p.fornecedorId).texto(3, p.lojaSolicitante)
     .inteiro(4, p.quantidade).executar();
    return true;
}

std::vector<Pedido> PedidoRepositorioSqliteBody::listar() const {
    ComandoSqlite c(
        "SELECT sku, fornecedor_id, loja_solicitante, quantidade FROM pedido ORDER BY id");
    std::vector<Pedido> r;
    while (c.proximo()) {
        r.push_back(Pedido{c.colTexto(0), c.colTexto(1), c.colTexto(2), c.colInteiro(3)});
    }
    return r;
}

} // namespace autoestoque

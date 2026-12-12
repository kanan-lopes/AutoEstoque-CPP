/*!
 * \file OfertaRepositorioSqlite.cpp
 * \brief Mapeamento OfertaFilial <-> tabela \c oferta_filial.
 */
#include "OfertaRepositorioSqlite.hpp"
#include "ComandoSqlite.hpp"

namespace autoestoque {

void OfertaRepositorioSqliteBody::salvar(const std::string& sku, const OfertaFilial& o) {
    ComandoSqlite c(
        "INSERT INTO oferta_filial(sku, loja_id, distancia_km, quantidade) VALUES(?1, ?2, ?3, ?4)"
        " ON CONFLICT(sku, loja_id) DO UPDATE SET distancia_km=?3, quantidade=?4");
    c.texto(1, sku).texto(2, o.lojaId).real(3, o.distanciaKm).inteiro(4, o.quantidade).executar();
}

std::vector<OfertaFilial> OfertaRepositorioSqliteBody::consultar(const std::string& sku) const {
    ComandoSqlite c(
        "SELECT loja_id, distancia_km, quantidade FROM oferta_filial WHERE sku = ?1"
        " ORDER BY distancia_km, loja_id");
    c.texto(1, sku);
    std::vector<OfertaFilial> r;
    while (c.proximo()) r.push_back(OfertaFilial{c.colTexto(0), c.colReal(1), c.colInteiro(2)});
    return r;
}

} // namespace autoestoque

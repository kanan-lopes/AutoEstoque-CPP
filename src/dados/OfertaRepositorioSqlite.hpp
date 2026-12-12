/*!
 * \file OfertaRepositorioSqlite.hpp
 * \brief Data Mapper de OfertaFilial para SQLite (Handle/Body).
 */
#pragma once

#include "Exportacao.hpp"
#include "HandleBody.hpp"
#include "IOfertaRepositorio.hpp"

namespace autoestoque {

/// Body: SQL e mapeamento linha <-> OfertaFilial.
class AE_DADOS_API OfertaRepositorioSqliteBody : public Body {
public:
    /// Insere ou atualiza (upsert).
    void salvar(const std::string& sku, const OfertaFilial& oferta);
    /// Lista as ofertas do produto \p sku.
    std::vector<OfertaFilial> consultar(const std::string& sku) const;
};

/// Handle do repositório de ofertas (também uma IConsultaFiliais).
class AE_DADOS_API OfertaRepositorioSqliteHandle final
    : public Handle<OfertaRepositorioSqliteBody>, public IOfertaRepositorio {
public:
    OfertaRepositorioSqliteHandle() = default;

    void salvar(const std::string& sku, const OfertaFilial& oferta) override {
        pImpl_->salvar(sku, oferta);
    }
    std::vector<OfertaFilial> consultar(const std::string& sku) const override {
        return pImpl_->consultar(sku);
    }
};

} // namespace autoestoque

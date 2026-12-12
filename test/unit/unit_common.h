/*!
 * \file unit_common.h
 * \brief Utilitários comuns dos testes unitários (assert sempre ativo e dublês).
 *
 * Deve ser o PRIMEIRO include de cada arquivo de teste, para que \c assert
 * funcione mesmo se o projeto for compilado com -DNDEBUG.
 */
#ifndef UNIT_COMMON_H
#define UNIT_COMMON_H

#ifdef NDEBUG
#undef NDEBUG
#endif
#include <cassert>

#include <string>
#include <vector>
#include <optional>
#include <algorithm>

#include "IConsultaFiliais.hpp"
#include "IEnvioPedidos.hpp"
#include "IProdutoRepositorio.hpp"

namespace unit {

/// Consulta de filiais com respostas fixas.
struct ConsultaStub final : autoestoque::IConsultaFiliais {
    std::vector<autoestoque::OfertaFilial> ofertas;
    mutable int chamadas = 0;
    std::vector<autoestoque::OfertaFilial> consultar(const std::string&) const override {
        chamadas++;
        return ofertas;
    }
};

/// Envio de pedidos que registra o que recebeu.
struct EnvioStub final : autoestoque::IEnvioPedidos {
    bool resposta = true;
    std::vector<autoestoque::Pedido> enviados;
    bool enviar(const autoestoque::Pedido& p) override {
        if (resposta) enviados.push_back(p);
        return resposta;
    }
};

/// Repositório de produtos em memória (isola o serviço do banco).
struct ProdutoRepoFake final : autoestoque::IProdutoRepositorio {
    std::vector<autoestoque::Produto> dados;
    void salvar(const autoestoque::Produto& p) override {
        for (auto& x : dados) if (x.sku == p.sku) { x = p; return; }
        dados.push_back(p);
    }
    std::optional<autoestoque::Produto> buscar(const std::string& sku) const override {
        for (const auto& x : dados) if (x.sku == sku) return x;
        return std::nullopt;
    }
    std::vector<autoestoque::Produto> listar() const override { return dados; }
    bool remover(const std::string& sku) override {
        auto it = std::remove_if(dados.begin(), dados.end(),
                                 [&](const autoestoque::Produto& p) { return p.sku == sku; });
        const bool existia = it != dados.end();
        dados.erase(it, dados.end());
        return existia;
    }
};

/// Produto padrão dos testes: SSD480, ponto 5, máximo 20.
inline autoestoque::Produto produto(int quantidade = 5) {
    return {"SSD480", "FORN01", quantidade, 5, 20};
}

} // namespace unit

#endif

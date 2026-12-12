/*!
 * \file mundo.hpp
 * \brief Estado de um cenário BDD: a pilha completa (dados + negócio) em memória.
 */
#ifndef BDD_MUNDO_HPP
#define BDD_MUNDO_HPP

#include <cstdio>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "GerenciadorConexao.hpp"
#include "IConsultaFiliaisComposta.hpp"
#include "IFabricaDados.hpp"
#include "IServicoEstoque.hpp"
#include "IServicoReposicao.hpp"

namespace bdd {

/// Folha de consulta com ofertas fixas (usada para montar redes no cenário).
struct FolhaFixa final : autoestoque::IConsultaFiliais {
    std::vector<autoestoque::OfertaFilial> ofertas;
    std::vector<autoestoque::OfertaFilial> consultar(const std::string&) const override { return ofertas; }
};

/// Mundo do cenário: cada cenário começa com um banco novo e vazio.
class Mundo {
public:
    Mundo() { abrirBanco(":memory:"); }
    ~Mundo() {
        autoestoque::GerenciadorConexao::instancia().fechar();
        if (caminhoBanco != ":memory:") std::remove(caminhoBanco.c_str());  // limpa o arquivo do cenário
    }

    /// (Re)abre o banco e recria os repositórios, como num novo processo.
    void abrirBanco(const std::string& caminho) {
        caminhoBanco = caminho;
        fabrica = autoestoque::IFabricaDados::criarSqlite(caminho);
        produtos = fabrica->criarProdutoRepositorio();
        ofertas = fabrica->criarOfertaRepositorio();
        pedidos = fabrica->criarPedidoRepositorio();
        estoque = autoestoque::IServicoEstoque::criar(*produtos);
    }

    /// Serviço de reposição com a configuração/política do cenário e a fonte de consulta atual.
    std::unique_ptr<autoestoque::IServicoReposicao> reposicao() {
        autoestoque::IConsultaFiliais& fonte = redeAtual ? *redeAtual : static_cast<autoestoque::IConsultaFiliais&>(*ofertas);
        return autoestoque::IServicoReposicao::criar(fonte, *pedidos, configuracao, politica);
    }

    std::string caminhoBanco;
    std::unique_ptr<autoestoque::IFabricaDados> fabrica;
    std::unique_ptr<autoestoque::IProdutoRepositorio> produtos;
    std::unique_ptr<autoestoque::IOfertaRepositorio> ofertas;
    std::unique_ptr<autoestoque::IPedidoRepositorio> pedidos;
    std::unique_ptr<autoestoque::IServicoEstoque> estoque;

    autoestoque::ConfiguracaoReposicao configuracao{10.0, 3};
    std::shared_ptr<autoestoque::IPoliticaReposicao> politica = autoestoque::IPoliticaReposicao::criarPadrao();

    std::map<std::string, std::shared_ptr<autoestoque::IConsultaFiliaisComposta>> redes;
    std::shared_ptr<autoestoque::IConsultaFiliaisComposta> redeAtual;

    // Resultados da última ação ("Quando").
    std::vector<autoestoque::OfertaFilial> ultimaConsulta;
    autoestoque::SugestaoTransferencia ultimaSugestao{false, "", 0};
    autoestoque::ResultadoPedido ultimoPedido{autoestoque::StatusPedido::DadosInvalidos, 0};
    bool ultimaVendaOk = false;
};

} // namespace bdd

#endif

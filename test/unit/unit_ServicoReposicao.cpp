#include "unit_common.h"
#include "unit_ServicoReposicao.h"

#include <stdexcept>
#include "IServicoReposicao.hpp"
#include "ServicoReposicaoImpl.hpp"
#include "demo/PoliticaLoteMultiplo.hpp"

using namespace autoestoque;

namespace {
const ConfiguracaoReposicao kCfg{10.0, 3};
}

void unit_ServicoReposicao_constructor(void) {
    unit::ConsultaStub c; unit::EnvioStub e;
    ServicoReposicaoHandle ok(c, e, kCfg, IPoliticaReposicao::criarPadrao());
    assert(ok.numReferencias() == 1);

    auto lanca = [&](ConfiguracaoReposicao cfg, std::shared_ptr<IPoliticaReposicao> p) {
        try { ServicoReposicaoHandle h(c, e, cfg, p); } catch (const std::invalid_argument&) { return true; }
        return false;
    };
    assert(lanca({-1.0, 3}, IPoliticaReposicao::criarPadrao()));   // distância negativa
    assert(lanca({10.0, 0}, IPoliticaReposicao::criarPadrao()));   // quantidade razoável zero
    assert(lanca(kCfg, nullptr));                                   // política nula
}

void unit_ServicoReposicao_destructor(void) {
    unit::ConsultaStub c; unit::EnvioStub e;
    auto politica = IPoliticaReposicao::criarPadrao();
    {
        ServicoReposicaoHandle h(c, e, kCfg, politica);
        assert(politica.use_count() == 2);       // o corpo guarda uma referência
    }
    assert(politica.use_count() == 1);           // corpo destruído com o último handle
}

void unit_ServicoReposicao_criar(void) {
    unit::ConsultaStub c; unit::EnvioStub e;
    assert(IServicoReposicao::criar(c, e, 10.0, 3) != nullptr);
    assert(IServicoReposicao::criar(c, e, kCfg) != nullptr);
    assert(IServicoReposicao::criar(c, e, kCfg, IPoliticaReposicao::criarPadrao()) != nullptr);
    bool rejeitou = false;
    try { IServicoReposicao::criar(c, e, -1.0, 3); } catch (const std::invalid_argument&) { rejeitou = true; }
    assert(rejeitou);
}

void unit_ServicoReposicao_consultarDisponibilidade(void) {
    unit::ConsultaStub c; unit::EnvioStub e;
    auto s = IServicoReposicao::criar(c, e, kCfg);

    c.ofertas = {{"F1", 10.0, 3}};                                  // limites inclusivos
    assert(s->consultarDisponibilidade(unit::produto()).size() == 1);
    c.ofertas = {{"F1", 10.1, 8}};                                  // fora do raio
    assert(s->consultarDisponibilidade(unit::produto()).empty());
    c.ofertas = {{"F1", 4.0, 2}};                                   // quantidade insuficiente
    assert(s->consultarDisponibilidade(unit::produto()).empty());
    c.ofertas = {{"F1", -1.0, 8}};                                  // distância inválida
    assert(s->consultarDisponibilidade(unit::produto()).empty());
    c.ofertas = {{"B", 4.0, 5}, {"A", 4.0, 5}, {"C", 1.0, 5}};      // ordem: distância e desempate
    const auto r = s->consultarDisponibilidade(unit::produto());
    assert(r.size() == 3 && r[0].lojaId == "C" && r[1].lojaId == "A" && r[2].lojaId == "B");
    c.chamadas = 0;
    assert(s->consultarDisponibilidade({"", "F", 5, 5, 20}).empty() && c.chamadas == 0); // produto inválido
}

void unit_ServicoReposicao_sugerirTransferencia(void) {
    unit::ConsultaStub c; unit::EnvioStub e;
    auto s = IServicoReposicao::criar(c, e, kCfg);
    c.ofertas = {{"F1", 4.0, 8}};
    const auto sug = s->sugerirTransferencia(unit::produto(5));
    assert(sug.disponivel && sug.lojaId == "F1" && sug.quantidade == 8);
    assert(!s->sugerirTransferencia(unit::produto(6)).disponivel);   // acima do ponto
    c.ofertas.clear();
    assert(!s->sugerirTransferencia(unit::produto(5)).disponivel);   // sem filial
}

void unit_ServicoReposicao_gerarPedidoAoFornecedor(void) {
    unit::ConsultaStub c; unit::EnvioStub e;
    auto s = IServicoReposicao::criar(c, e, kCfg);

    auto r = s->gerarPedidoAoFornecedor(unit::produto(5), "MATRIZ", false);
    assert(r.status == StatusPedido::Gerado && r.quantidadeSolicitada == 15 && e.enviados.size() == 1);

    c.ofertas = {{"F1", 4.0, 8}};
    r = s->gerarPedidoAoFornecedor(unit::produto(5), "MATRIZ", false);
    assert(r.status == StatusPedido::AguardandoDecisao && e.enviados.size() == 1);
    r = s->gerarPedidoAoFornecedor(unit::produto(5), "MATRIZ", true);
    assert(r.status == StatusPedido::Gerado && e.enviados.size() == 2);

    r = s->gerarPedidoAoFornecedor(unit::produto(6), "MATRIZ", false);
    assert(r.status == StatusPedido::EstoqueAdequado);
    r = s->gerarPedidoAoFornecedor(unit::produto(5), "", false);
    assert(r.status == StatusPedido::DadosInvalidos);

    e.resposta = false;
    c.ofertas.clear();
    r = s->gerarPedidoAoFornecedor(unit::produto(5), "MATRIZ", false);
    assert(r.status == StatusPedido::FalhaEnvio && r.quantidadeSolicitada == 15);

    // Inversão de controle: uma política da aplicação muda o resultado do framework.
    unit::EnvioStub e2;
    auto custom = IServicoReposicao::criar(c, e2, kCfg, std::make_shared<PoliticaLoteMultiploHandle>(10));
    r = custom->gerarPedidoAoFornecedor(unit::produto(5), "MATRIZ", false);   // falta 15 -> lote 10 -> 20
    assert(r.status == StatusPedido::Gerado && r.quantidadeSolicitada == 20 && e2.enviados[0].quantidade == 20);
}

void run_unit_tests_ServicoReposicao(void) {
    unit_ServicoReposicao_constructor();
    unit_ServicoReposicao_destructor();
    unit_ServicoReposicao_criar();
    unit_ServicoReposicao_consultarDisponibilidade();
    unit_ServicoReposicao_sugerirTransferencia();
    unit_ServicoReposicao_gerarPedidoAoFornecedor();
}

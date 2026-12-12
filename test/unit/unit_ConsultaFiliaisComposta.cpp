#include "unit_common.h"
#include "unit_ConsultaFiliaisComposta.h"

#include <stdexcept>
#include "ConsultaFiliaisComposta.hpp"
#include "IServicoReposicao.hpp"

using namespace autoestoque;

namespace {
std::shared_ptr<unit::ConsultaStub> folha(std::vector<OfertaFilial> o) {
    auto f = std::make_shared<unit::ConsultaStub>();
    f->ofertas = std::move(o);
    return f;
}
}

void unit_ConsultaFiliaisComposta_constructor(void) {
    ConsultaFiliaisCompostaHandle c("rede");
    assert(c.numReferencias() == 1);
    assert(IConsultaFiliaisComposta::criar("x") != nullptr);       // fábrica
}

void unit_ConsultaFiliaisComposta_nome(void) {
    assert(ConsultaFiliaisCompostaHandle("Sudeste").nome() == "Sudeste");
}

void unit_ConsultaFiliaisComposta_quantidadeFilhos(void) {
    ConsultaFiliaisCompostaHandle c("rede");
    assert(c.quantidadeFilhos() == 0);
    c.adicionar(folha({}));
    c.adicionar(folha({}));
    assert(c.quantidadeFilhos() == 2);
    ConsultaFiliaisCompostaHandle copia(c);                        // Handle/Body: mesmo corpo
    copia.adicionar(folha({}));
    assert(c.quantidadeFilhos() == 3);
}

void unit_ConsultaFiliaisComposta_adicionar(void) {
    ConsultaFiliaisCompostaHandle c("rede");
    bool lancou = false;
    try { c.adicionar(nullptr); } catch (const std::invalid_argument&) { lancou = true; }
    assert(lancou && c.quantidadeFilhos() == 0);
}

void unit_ConsultaFiliaisComposta_consultar(void) {
    // Composto vazio não tem ofertas.
    assert(ConsultaFiliaisCompostaHandle("vazio").consultar("X").empty());

    // União de folhas.
    ConsultaFiliaisCompostaHandle rede("rede");
    rede.adicionar(folha({{"A", 1.0, 5}}));
    rede.adicionar(folha({{"B", 2.0, 6}}));
    assert(rede.consultar("X").size() == 2);

    // Loja repetida: vale a mais próxima.
    rede.adicionar(folha({{"A", 0.5, 9}}));
    const auto r = rede.consultar("X");
    assert(r.size() == 2);
    for (const auto& o : r) if (o.lojaId == "A") assert(o.distanciaKm == 0.5 && o.quantidade == 9);

    // Composição recursiva: Brasil > Sudeste > MG > {Itabira}
    auto mg = IConsultaFiliaisComposta::criar("MG");
    mg->adicionar(folha({{"ITABIRA", 3.0, 7}}));
    auto sudeste = IConsultaFiliaisComposta::criar("Sudeste");
    sudeste->adicionar(mg);
    sudeste->adicionar(folha({{"SP", 9.0, 4}}));
    auto brasil = IConsultaFiliaisComposta::criar("Brasil");
    brasil->adicionar(sudeste);
    brasil->adicionar(folha({{"RJ", 8.0, 2}}));
    assert(brasil->consultar("X").size() == 3);                   // ITABIRA, SP, RJ

    // Um composto também funciona como porta de consulta do serviço de reposição.
    unit::EnvioStub envio;
    auto servico = IServicoReposicao::criar(*brasil, envio, 10.0, 3);
    const auto sug = servico->sugerirTransferencia(unit::produto(5));
    assert(sug.disponivel && sug.lojaId == "ITABIRA");

    // Ciclo A contém B contém A: detectado, sem estouro de pilha.
    auto a = IConsultaFiliaisComposta::criar("A");
    auto b = IConsultaFiliaisComposta::criar("B");
    a->adicionar(b);
    b->adicionar(a);
    bool ciclo = false;
    try { a->consultar("X"); } catch (const std::logic_error&) { ciclo = true; }
    assert(ciclo);
    // O guarda é liberado: o composto continua utilizável após a exceção.
    auto c = IConsultaFiliaisComposta::criar("C");
    c->adicionar(folha({{"Z", 1.0, 1}}));
    assert(c->consultar("X").size() == 1);
}

void run_unit_tests_ConsultaFiliaisComposta(void) {
    unit_ConsultaFiliaisComposta_constructor();
    unit_ConsultaFiliaisComposta_nome();
    unit_ConsultaFiliaisComposta_quantidadeFilhos();
    unit_ConsultaFiliaisComposta_adicionar();
    unit_ConsultaFiliaisComposta_consultar();
}

/*!
 * Testes do template Handle e da sua aplicação às classes concretas do projeto
 * (o equivalente ao main.cpp do professor, com asserts no lugar de cout).
 */
#include "unit_common.h"
#include "unit_Handle.h"
#include "unit_HandleBodyTeste.h"

#include "ServicoReposicaoImpl.hpp"
#include "ServicoEstoqueImpl.hpp"
#include "ConsultaFiliaisComposta.hpp"
#include "PoliticaReposicaoPadrao.hpp"
#include "demo/SimulacaoReposicao.hpp"

using namespace unit_hb;
using namespace autoestoque;

int unit_hb::CorpoTeste::criados = 0;
int unit_hb::CorpoTeste::destruidos = 0;

void unit_Handle_constructor(void) {
    CorpoTeste::zerar();
    {
        HandleTeste a;               // new T implícito
        HandleTeste b(42);           // corpo construído com parâmetro
        assert(a.valor() == 0 && b.valor() == 42);
        assert(a.numReferencias() == 1 && b.numReferencias() == 1);
        assert(CorpoTeste::criados == 2 && CorpoTeste::destruidos == 0);
    }
}

void unit_Handle_destructor(void) {
    CorpoTeste::zerar();
    {
        HandleTeste a(1);
        {
            HandleTeste b(a);
            assert(CorpoTeste::destruidos == 0);
        }                                         // b morre: corpo continua vivo
        assert(CorpoTeste::destruidos == 0);
        assert(a.numReferencias() == 1);
    }                                             // a morre: corpo destruído
    assert(CorpoTeste::criados == 1 && CorpoTeste::destruidos == 1);
}

void unit_Handle_copyConstructor(void) {
    CorpoTeste::zerar();
    HandleTeste a(5);
    HandleTeste b(a);
    assert(CorpoTeste::criados == 1);             // cópia NÃO cria novo corpo
    assert(a.numReferencias() == 2 && b.numReferencias() == 2);
    b.definir(99);                                // o corpo é compartilhado
    assert(a.valor() == 99);
}

void unit_Handle_operatorAtribuicao(void) {
    CorpoTeste::zerar();
    {
        HandleTeste s3(7), s4(8);
        assert(CorpoTeste::criados == 2);
        s3 = s4;                                   // s3 larga o corpo 7 (destruído) e adota o 8
        assert(CorpoTeste::destruidos == 1);
        assert(s3.valor() == 8 && s3.numReferencias() == 2 && s4.numReferencias() == 2);

        HandleTeste& alias = s3;
        s3 = alias;                                // auto-atribuição não altera nada
        assert(s3.numReferencias() == 2 && CorpoTeste::destruidos == 1);
    }
    assert(CorpoTeste::criados == 2 && CorpoTeste::destruidos == 2);  // nada vazou
}

void unit_Handle_numReferencias(void) {
    HandleTeste a;
    assert(a.numReferencias() == 1);
    HandleTeste b(a);
    HandleTeste c(b);
    assert(a.numReferencias() == 3);
}

/// O mesmo idioma aplicado às classes concretas reais do produto.
void unit_Handle_concretasDoProjeto(void) {
    unit::ConsultaStub consulta;
    unit::EnvioStub envio;
    unit::ProdutoRepoFake repo;

    ServicoReposicaoHandle servico(consulta, envio, ConfiguracaoReposicao{10.0, 3},
                                   IPoliticaReposicao::criarPadrao());
    ServicoEstoqueHandle estoque(repo);
    ConsultaFiliaisCompostaHandle composta("rede");
    PoliticaReposicaoPadraoHandle politica;
    ConsultaFiliaisDemoHandle demo;
    EnvioPedidosDemoHandle envioDemo;

    assert(servico.numReferencias() == 1 && estoque.numReferencias() == 1);
    assert(composta.numReferencias() == 1 && politica.numReferencias() == 1);
    assert(demo.numReferencias() == 1 && envioDemo.numReferencias() == 1);

    {
        ServicoReposicaoHandle copia(servico);
        EnvioPedidosDemoHandle copiaEnvio(envioDemo);
        assert(servico.numReferencias() == 2 && envioDemo.numReferencias() == 2);
        copiaEnvio.enviar({"X", "F", "L", 1});
        assert(envioDemo.pedidosRegistrados().size() == 1);   // corpo compartilhado
    }
    assert(servico.numReferencias() == 1 && envioDemo.numReferencias() == 1);
}

void run_unit_tests_Handle(void) {
    unit_Handle_constructor();
    unit_Handle_destructor();
    unit_Handle_copyConstructor();
    unit_Handle_operatorAtribuicao();
    unit_Handle_numReferencias();
    unit_Handle_concretasDoProjeto();
}

/*!
 * Testes do template Body (contagem de referências) usando um corpo
 * instrumentado que conta quantas vezes foi criado e destruído.
 */
#include "unit_common.h"
#include "unit_Body.h"
#include "unit_HandleBodyTeste.h"

using namespace unit_hb;

void unit_Body_constructor(void) {
    CorpoTeste::zerar();
    CorpoTeste* c = new CorpoTeste(7);
    assert(c->refCount() == 0);          // zero referências ao nascer
    assert(CorpoTeste::criados == 1 && CorpoTeste::destruidos == 0);
    delete c;
}

void unit_Body_attach(void) {
    CorpoTeste* c = new CorpoTeste;
    c->attach();
    c->attach();
    assert(c->refCount() == 2);
    c->detach();
    c->detach();
}

void unit_Body_detach(void) {
    CorpoTeste::zerar();
    CorpoTeste* c = new CorpoTeste;
    c->attach();
    c->attach();
    c->detach();
    assert(c->refCount() == 1);
    assert(CorpoTeste::destruidos == 0);  // ainda há uma referência
    c->detach();                          // última: o corpo se autodestrói
    assert(CorpoTeste::destruidos == 1);
}

void unit_Body_refCount(void) {
    CorpoTeste* c = new CorpoTeste;
    assert(c->refCount() == 0);
    c->attach();
    assert(c->refCount() == 1);
    c->detach();
}

void unit_Body_destructor(void) {
    CorpoTeste::zerar();
    delete new CorpoTeste;
    assert(CorpoTeste::criados == 1 && CorpoTeste::destruidos == 1);
}

void run_unit_tests_Body(void) {
    unit_Body_constructor();
    unit_Body_attach();
    unit_Body_detach();
    unit_Body_refCount();
    unit_Body_destructor();
}

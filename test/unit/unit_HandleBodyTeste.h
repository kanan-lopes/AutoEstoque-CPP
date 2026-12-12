/*!
 * \file unit_HandleBodyTeste.h
 * \brief Par Handle/Body mínimo, instrumentado, para testar o template.
 *
 * Mostra, em pequeno, o mesmo uso do template que o projeto faz em suas
 * classes concretas: o Body deriva de Body; o Handle deriva de Handle<Body>.
 */
#ifndef UNIT_HANDLE_BODY_TESTE_H
#define UNIT_HANDLE_BODY_TESTE_H

#include "HandleBody.hpp"

namespace unit_hb {

/// Corpo que conta criações e destruições (análogo a numBodyCreated/Deleted).
class CorpoTeste : public Body {
public:
    explicit CorpoTeste(int v = 0) : valor(v) { ++criados; }
    ~CorpoTeste() override { ++destruidos; }
    static void zerar() { criados = 0; destruidos = 0; }

    int valor;
    static int criados;
    static int destruidos;
};

/// Handle que expõe o valor do corpo compartilhado.
class HandleTeste : public Handle<CorpoTeste> {
public:
    HandleTeste() : Handle<CorpoTeste>() {}                           // usa new T
    explicit HandleTeste(int v) : Handle<CorpoTeste>(new CorpoTeste(v)) {} // usa Handle(T*)
    int valor() const { return pImpl_->valor; }
    void definir(int v) { pImpl_->valor = v; }
};

} // namespace unit_hb

#endif

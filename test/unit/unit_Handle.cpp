#include "unit_Handle.hpp"
#include "HandleBody.hpp"

#include <stdexcept>

namespace {

struct CorpoTeste : autoestoque::Body {
    explicit CorpoTeste(int& destruicoes) : destruicoes(destruicoes) {}
    ~CorpoTeste() override { ++destruicoes; }
    int& destruicoes;
    int valor = 0;
};

class HandleTeste : public autoestoque::Handle<CorpoTeste> {
public:
    explicit HandleTeste(int& destruicoes) : Handle(new CorpoTeste(destruicoes)) {}
    int& valor() { return pImpl_->valor; }
};

void exigir(bool condicao, const char* mensagem) {
    if (!condicao) {
        throw std::runtime_error(mensagem);
    }
}

} // namespace

void run_unit_tests_Handle() {
    int destruicoes = 0;
    {
        HandleTeste primeiro(destruicoes);
        HandleTeste copia(primeiro);
        copia.valor() = 7;
        exigir(primeiro.numReferencias() == 2 && primeiro.valor() == 7,
               "Cópia do Handle deve compartilhar o Body");

        HandleTeste outro(destruicoes);
        outro = primeiro;
        exigir(destruicoes == 1 && outro.numReferencias() == 3,
               "Atribuição deve liberar o Body anterior");
        HandleTeste& alias = outro;
        outro = alias;
        exigir(outro.numReferencias() == 3 && outro.valor() == 7,
               "Autoatribuição deve preservar referências e estado");
    }
    exigir(destruicoes == 2, "O último Handle deve destruir o Body");
}

/*!
 * \file main.cpp
 * \brief Executa todas as features de um diretório e resume o resultado.
 *
 * Uso: testeBdd [diretorio_de_features]   (padrão: test/bdd/features)
 */
#include <iostream>

#include "bdd.hpp"
#include "mundo.hpp"
#include "passos.hpp"

int main(int argc, char* argv[]) {
    const std::string dir = (argc > 1) ? argv[1] : "test/bdd/features";

    bdd::Executor<bdd::Mundo> executor;
    bdd::registrarPassos(executor);

    const auto arquivos = bdd::listarFeatures(dir);
    if (arquivos.empty()) {
        std::cerr << "Nenhum arquivo .feature em " << dir << '\n';
        return 2;
    }

    int total = 0, falhas = 0;
    for (const auto& arquivo : arquivos) {
        for (const auto& cenario : bdd::lerFeature(arquivo)) {
            ++total;
            bdd::Mundo mundo;
            std::string erro;
            for (const auto& passo : cenario.passos) {
                try {
                    if (!executor.executar(mundo, passo)) { erro = "passo indefinido: " + passo; break; }
                } catch (const std::exception& e) {
                    erro = "passo falhou: " + passo + " -> " + e.what();
                    break;
                }
            }
            if (erro.empty()) {
                std::cout << "PASS [" << cenario.funcionalidade << "] " << cenario.titulo << '\n';
            } else {
                ++falhas;
                std::cout << "FAIL [" << cenario.funcionalidade << "] " << cenario.titulo << "\n     "
                          << erro << "\n     (" << cenario.arquivo << ":" << cenario.linha << ")\n";
            }
        }
    }
    std::cout << "BDD: " << (total - falhas) << "/" << total << " cenarios aprovados\n";
    return falhas == 0 ? 0 : 1;
}

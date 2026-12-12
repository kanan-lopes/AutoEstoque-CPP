/*!
 * \file bdd.hpp
 * \brief Mini-framework BDD: lê arquivos .feature (Gherkin em português ou inglês)
 *        e executa cada passo contra "step definitions" escritas em C++.
 *
 * Palavras-chave aceitas: Funcionalidade/Feature, Contexto/Background,
 * Cenário/Cenario/Scenario, Dado (que)/Given, Quando/When, Então/Entao/Then,
 * E/And, Mas/But. Linhas começando com # e tags (@) são ignoradas.
 */
#ifndef BDD_HPP
#define BDD_HPP

#include <functional>
#include <regex>
#include <stdexcept>
#include <string>
#include <vector>

namespace bdd {

/// Falha de verificação dentro de um passo.
struct Falha : std::runtime_error {
    using std::runtime_error::runtime_error;
};

/// Lança Falha se \p condicao for falsa.
inline void esperar(bool condicao, const std::string& mensagem) {
    if (!condicao) throw Falha(mensagem);
}

/// Resultado do passo: grupos capturados pela expressão regular (sem o grupo 0).
using Argumentos = std::vector<std::string>;

/// Registro e execução de passos sobre um "mundo" (estado do cenário) do tipo \c Mundo.
template <class Mundo>
class Executor {
public:
    using Acao = std::function<void(Mundo&, const Argumentos&)>;

    /// Registra um passo: \p padrao é uma regex que deve casar o texto inteiro do passo.
    void passo(const std::string& padrao, Acao acao) {
        passos_.push_back({std::regex(padrao), std::move(acao)});
    }

    /// Executa um texto de passo; \c false se nenhum passo registrado casa (passo indefinido).
    bool executar(Mundo& mundo, const std::string& texto) const {
        for (const auto& p : passos_) {
            std::smatch m;
            if (std::regex_match(texto, m, p.padrao)) {
                Argumentos args;
                for (size_t i = 1; i < m.size(); ++i) args.push_back(m[i].str());
                p.acao(mundo, args);
                return true;
            }
        }
        return false;
    }

private:
    struct Passo { std::regex padrao; Acao acao; };
    std::vector<Passo> passos_;
};

/// Um cenário lido de um arquivo .feature.
struct Cenario {
    std::string funcionalidade;
    std::string titulo;
    std::vector<std::string> passos; ///< contexto (background) + passos do cenário, já sem palavra-chave
    std::string arquivo;
    int linha = 0;
};

/// Lê um arquivo .feature e devolve seus cenários. \throws std::runtime_error se não abrir.
std::vector<Cenario> lerFeature(const std::string& caminho);

/// Lista os arquivos *.feature de um diretório (ordenados).
std::vector<std::string> listarFeatures(const std::string& diretorio);

} // namespace bdd

#endif

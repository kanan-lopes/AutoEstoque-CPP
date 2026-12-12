#include "bdd.hpp"

#include <algorithm>
#include <fstream>
#include <dirent.h>

namespace bdd {

namespace {

std::string aparar(const std::string& s) {
    const auto ini = s.find_first_not_of(" \t\r\n");
    if (ini == std::string::npos) return "";
    const auto fim = s.find_last_not_of(" \t\r\n");
    return s.substr(ini, fim - ini + 1);
}

bool comecaCom(const std::string& s, const std::string& prefixo) {
    return s.compare(0, prefixo.size(), prefixo) == 0;
}

/// Remove a palavra-chave do passo; devolve false se a linha não é um passo.
bool removerPalavraChave(const std::string& linha, std::string& texto) {
    static const char* chaves[] = {"Dado que ", "Dado ", "Quando ", "Então ", "Entao ", "E ", "Mas ",
                                   "Given ", "When ", "Then ", "And ", "But "};
    for (const char* c : chaves) {
        if (comecaCom(linha, c)) {
            texto = aparar(linha.substr(std::string(c).size()));
            return true;
        }
    }
    return false;
}

} // namespace

std::vector<Cenario> lerFeature(const std::string& caminho) {
    std::ifstream in(caminho);
    if (!in) throw std::runtime_error("Nao foi possivel abrir " + caminho);

    std::vector<Cenario> cenarios;
    std::vector<std::string> contexto;
    std::string funcionalidade;
    enum { Nada, NoContexto, NoCenario } estado = Nada;
    int numero = 0;
    std::string bruta;
    while (std::getline(in, bruta)) {
        ++numero;
        const std::string linha = aparar(bruta);
        if (linha.empty() || linha[0] == '#' || linha[0] == '@') continue;

        if (comecaCom(linha, "Funcionalidade:") || comecaCom(linha, "Feature:")) {
            funcionalidade = aparar(linha.substr(linha.find(':') + 1));
            estado = Nada;
        } else if (comecaCom(linha, "Contexto:") || comecaCom(linha, "Background:")) {
            estado = NoContexto;
        } else if (comecaCom(linha, "Cenário:") || comecaCom(linha, "Cenario:") ||
                   comecaCom(linha, "Scenario:")) {
            Cenario c;
            c.funcionalidade = funcionalidade;
            c.titulo = aparar(linha.substr(linha.find(':') + 1));
            c.passos = contexto;
            c.arquivo = caminho;
            c.linha = numero;
            cenarios.push_back(c);
            estado = NoCenario;
        } else {
            std::string texto;
            if (removerPalavraChave(linha, texto)) {
                if (estado == NoContexto) contexto.push_back(texto);
                else if (estado == NoCenario) cenarios.back().passos.push_back(texto);
            }
            // demais linhas (descrição "Como... quero... para...") são ignoradas
        }
    }
    return cenarios;
}

std::vector<std::string> listarFeatures(const std::string& diretorio) {
    std::vector<std::string> arquivos;
    if (DIR* d = opendir(diretorio.c_str())) {
        while (const dirent* e = readdir(d)) {
            const std::string nome = e->d_name;
            if (nome.size() > 8 && nome.compare(nome.size() - 8, 8, ".feature") == 0) {
                arquivos.push_back(diretorio + "/" + nome);
            }
        }
        closedir(d);
    }
    std::sort(arquivos.begin(), arquivos.end());
    return arquivos;
}

} // namespace bdd

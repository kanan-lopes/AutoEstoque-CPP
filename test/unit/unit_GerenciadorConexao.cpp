#include "unit_common.h"
#include "unit_GerenciadorConexao.h"

#include <stdexcept>
#include "GerenciadorConexao.hpp"

using namespace autoestoque;

void unit_GerenciadorConexao_instancia(void) {
    GerenciadorConexao& a = GerenciadorConexao::instancia();
    GerenciadorConexao& b = GerenciadorConexao::instancia();
    assert(&a == &b);                          // Singleton: sempre o mesmo objeto
}

void unit_GerenciadorConexao_abrir(void) {
    auto& g = GerenciadorConexao::instancia();
    g.abrir(":memory:");
    assert(g.aberta() && g.caminho() == ":memory:");
    g.abrir(":memory:");                       // reabrir é permitido
    assert(g.aberta());
    bool lancou = false;
    try { g.abrir("/diretorio/que/nao/existe/x.db"); } catch (const std::runtime_error&) { lancou = true; }
    assert(lancou && !g.aberta());             // falha deixa o singleton fechado
}

void unit_GerenciadorConexao_fechar(void) {
    auto& g = GerenciadorConexao::instancia();
    g.abrir(":memory:");
    g.fechar();
    assert(!g.aberta() && g.caminho().empty());
    g.fechar();                                // idempotente
}

void unit_GerenciadorConexao_aberta(void) {
    auto& g = GerenciadorConexao::instancia();
    g.fechar();
    assert(!g.aberta());
    g.abrir(":memory:");
    assert(g.aberta());
}

void unit_GerenciadorConexao_caminho(void) {
    auto& g = GerenciadorConexao::instancia();
    g.abrir(":memory:");
    assert(g.caminho() == ":memory:");
}

void unit_GerenciadorConexao_conexao(void) {
    auto& g = GerenciadorConexao::instancia();
    g.abrir(":memory:");
    assert(g.conexao() != nullptr);
    g.fechar();
    bool lancou = false;
    try { g.conexao(); } catch (const std::runtime_error&) { lancou = true; }
    assert(lancou);
}

void run_unit_tests_GerenciadorConexao(void) {
    unit_GerenciadorConexao_instancia();
    unit_GerenciadorConexao_abrir();
    unit_GerenciadorConexao_fechar();
    unit_GerenciadorConexao_aberta();
    unit_GerenciadorConexao_caminho();
    unit_GerenciadorConexao_conexao();
}

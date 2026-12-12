/*!
 * \file GerenciadorConexao.cpp
 * \brief Singleton da conexão SQLite e criação do esquema.
 */
#include "GerenciadorConexao.hpp"

#include <stdexcept>
#include "sqlite3.h"

namespace autoestoque {

GerenciadorConexao::GerenciadorConexao() : db_(nullptr) {}

GerenciadorConexao::~GerenciadorConexao() { fechar(); }

GerenciadorConexao& GerenciadorConexao::instancia() {
    static GerenciadorConexao unica;
    return unica;
}

void GerenciadorConexao::abrir(const std::string& caminho) {
    fechar();
    sqlite3* novo = nullptr;
    if (sqlite3_open(caminho.c_str(), &novo) != SQLITE_OK) {
        const std::string erro = novo ? sqlite3_errmsg(novo) : "sem memória";
        sqlite3_close(novo);
        throw std::runtime_error("Falha ao abrir o banco '" + caminho + "': " + erro);
    }
    db_ = novo;
    caminho_ = caminho;
    criarEsquema();
}

void GerenciadorConexao::fechar() {
    if (db_) {
        sqlite3_close(db_);
        db_ = nullptr;
    }
    caminho_.clear();
}

bool GerenciadorConexao::aberta() const { return db_ != nullptr; }

const std::string& GerenciadorConexao::caminho() const { return caminho_; }

sqlite3* GerenciadorConexao::conexao() const {
    if (!db_) throw std::runtime_error("Banco de dados não está aberto");
    return db_;
}

void GerenciadorConexao::criarEsquema() {
    static const char* ddl =
        "CREATE TABLE IF NOT EXISTS produto("
        " sku TEXT PRIMARY KEY,"
        " fornecedor_id TEXT NOT NULL,"
        " quantidade_atual INTEGER NOT NULL,"
        " ponto_pedido INTEGER NOT NULL,"
        " estoque_maximo INTEGER NOT NULL);"
        "CREATE TABLE IF NOT EXISTS oferta_filial("
        " sku TEXT NOT NULL,"
        " loja_id TEXT NOT NULL,"
        " distancia_km REAL NOT NULL,"
        " quantidade INTEGER NOT NULL,"
        " PRIMARY KEY (sku, loja_id));"
        "CREATE TABLE IF NOT EXISTS pedido("
        " id INTEGER PRIMARY KEY AUTOINCREMENT,"
        " sku TEXT NOT NULL,"
        " fornecedor_id TEXT NOT NULL,"
        " loja_solicitante TEXT NOT NULL,"
        " quantidade INTEGER NOT NULL);";
    char* erro = nullptr;
    if (sqlite3_exec(db_, ddl, nullptr, nullptr, &erro) != SQLITE_OK) {
        const std::string msg = erro ? erro : "erro desconhecido";
        sqlite3_free(erro);
        fechar();
        throw std::runtime_error("Falha ao criar o esquema: " + msg);
    }
}

} // namespace autoestoque

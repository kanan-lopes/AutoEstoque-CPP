/*!
 * \file ComandoSqlite.hpp
 * \brief Utilitário interno: comando SQL preparado com liberação automática (RAII).
 */
#pragma once

#include <stdexcept>
#include <string>
#include "GerenciadorConexao.hpp"
#include "sqlite3.h"

namespace autoestoque {

/// Comando preparado sobre a conexão do Singleton; finaliza no destrutor.
class ComandoSqlite {
public:
    /// \throws std::runtime_error se o SQL for inválido ou o banco estiver fechado.
    explicit ComandoSqlite(const std::string& sql)
        : db_(GerenciadorConexao::instancia().conexao()), stmt_(nullptr) {
        if (sqlite3_prepare_v2(db_, sql.c_str(), -1, &stmt_, nullptr) != SQLITE_OK) {
            throw std::runtime_error(std::string("SQL inválido: ") + sqlite3_errmsg(db_));
        }
    }
    ~ComandoSqlite() { sqlite3_finalize(stmt_); }
    ComandoSqlite(const ComandoSqlite&) = delete;
    ComandoSqlite& operator=(const ComandoSqlite&) = delete;

    /// Liga um parâmetro de texto ao marcador \p i (base 1).
    ComandoSqlite& texto(int i, const std::string& v) {
        sqlite3_bind_text(stmt_, i, v.c_str(), -1, SQLITE_TRANSIENT);
        return *this;
    }
    /// Liga um parâmetro inteiro ao marcador \p i (base 1).
    ComandoSqlite& inteiro(int i, int v) { sqlite3_bind_int(stmt_, i, v); return *this; }
    /// Liga um parâmetro real ao marcador \p i (base 1).
    ComandoSqlite& real(int i, double v) { sqlite3_bind_double(stmt_, i, v); return *this; }

    /// Avança uma linha: \c true se há linha, \c false ao terminar.
    bool proximo() {
        const int rc = sqlite3_step(stmt_);
        if (rc == SQLITE_ROW) return true;
        if (rc == SQLITE_DONE) return false;
        throw std::runtime_error(std::string("Erro SQL: ") + sqlite3_errmsg(db_));
    }

    /// Executa um comando sem retorno de linhas.
    void executar() { while (proximo()) {} }

    /// Linhas alteradas pelo último INSERT/UPDATE/DELETE da conexão.
    int linhasAfetadas() const { return sqlite3_changes(db_); }

    /// Lê a coluna \p c da linha atual como texto.
    std::string colTexto(int c) const {
        const unsigned char* t = sqlite3_column_text(stmt_, c);
        return t ? reinterpret_cast<const char*>(t) : std::string();
    }
    /// Lê a coluna \p c da linha atual como inteiro.
    int colInteiro(int c) const { return sqlite3_column_int(stmt_, c); }
    /// Lê a coluna \p c da linha atual como real.
    double colReal(int c) const { return sqlite3_column_double(stmt_, c); }

private:
    /// Conexão nativa (nula se fechada).
    sqlite3* db_;
    /// Comando preparado.
    sqlite3_stmt* stmt_;
};

} // namespace autoestoque

/*!
 * \file GerenciadorConexao.hpp
 * \brief Padrão Singleton: única conexão SQLite do processo.
 *
 * Cabeçalho INTERNO do componente \c ae_dados (também usado nos testes).
 */
#pragma once

#include <string>
#include "Exportacao.hpp"

struct sqlite3;

namespace autoestoque {

/*!
 * \brief Singleton que possui a conexão com o banco SQLite.
 *
 * Todos os repositórios obtêm a conexão aqui, de modo que existe exatamente
 * uma conexão aberta por processo. O esquema do banco é criado em \c abrir().
 * A cópia é proibida; o construtor é privado.
 */
class AE_DADOS_API GerenciadorConexao {
public:
    /// Instância única (criada na primeira chamada).
    static GerenciadorConexao& instancia();

    /*!
     * \brief Abre o banco (fechando o anterior, se houver) e garante o esquema.
     * \param caminho arquivo SQLite ou \c ":memory:"
     * \throws std::runtime_error em falha de abertura
     */
    void abrir(const std::string& caminho);

    /// Fecha a conexão (sem efeito se já fechada).
    void fechar();

    /// A conexão está aberta?
    bool aberta() const;

    /// Caminho do banco aberto (vazio se fechado).
    const std::string& caminho() const;

    /// Conexão nativa. \throws std::runtime_error se estiver fechada.
    sqlite3* conexao() const;

    GerenciadorConexao(const GerenciadorConexao&) = delete;
    GerenciadorConexao& operator=(const GerenciadorConexao&) = delete;

private:
    GerenciadorConexao();
    ~GerenciadorConexao();

    /// Cria as tabelas, se ainda não existirem.
    void criarEsquema();

    /// Conexão nativa (nula se fechada).
    sqlite3* db_;
    /// Caminho do banco aberto.
    std::string caminho_;
};

} // namespace autoestoque

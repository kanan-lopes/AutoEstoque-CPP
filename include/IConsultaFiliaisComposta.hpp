/*!
 * \file IConsultaFiliaisComposta.hpp
 * \brief Padrão Composite aplicado à consulta de filiais.
 */
#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include "Exportacao.hpp"
#include "IConsultaFiliais.hpp"

namespace autoestoque {

/*!
 * \brief Composite: uma consulta de filiais feita de outras consultas.
 *
 * Papéis do padrão:
 *  - Component : IConsultaFiliais;
 *  - Leaf      : qualquer consulta simples (SQLite, demo, fake);
 *  - Composite : esta interface. Como é também uma IConsultaFiliais, uma rede
 *    pode conter regiões, que contêm sub-regiões, que contêm lojas, e assim
 *    por diante, em qualquer profundidade (análogo a "Sistemas feitos de
 *    Sistemas" do estudo de caso do professor).
 *
 * Se a mesma loja aparecer em mais de um filho, vale a oferta de menor distância.
 */
class IConsultaFiliaisComposta : public IConsultaFiliais {
public:
    ~IConsultaFiliaisComposta() override = default;

    /// Fábrica: cria um composto vazio chamado \p nome.
    static AE_NEGOCIO_API std::shared_ptr<IConsultaFiliaisComposta> criar(const std::string& nome);

    /// Nome do nó (rede, região...).
    virtual std::string nome() const = 0;

    /// Quantidade de filhos diretos.
    virtual std::size_t quantidadeFilhos() const = 0;

    /// Adiciona um filho (folha ou outro composto). \throws std::invalid_argument se nulo.
    virtual void adicionar(std::shared_ptr<IConsultaFiliais> filho) = 0;
};

} // namespace autoestoque

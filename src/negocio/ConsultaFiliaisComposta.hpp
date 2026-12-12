/*!
 * \file ConsultaFiliaisComposta.hpp
 * \brief Composite de consultas de filiais (Handle/Body).
 */
#pragma once

#include <memory>
#include <vector>
#include "Exportacao.hpp"
#include "HandleBody.hpp"
#include "IConsultaFiliaisComposta.hpp"

namespace autoestoque {

/// Body: guarda os filhos e agrega os resultados de todos eles.
class AE_NEGOCIO_API ConsultaFiliaisCompostaBody : public Body {
public:
    /// Cria um composto vazio chamado \p nome.
    explicit ConsultaFiliaisCompostaBody(std::string nome);

    /// Nome do nó (rede, região...).
    std::string nome() const;
    /// Quantidade de filhos diretos.
    std::size_t quantidadeFilhos() const;
    /// Adiciona um filho. \throws std::invalid_argument se nulo.
    void adicionar(std::shared_ptr<IConsultaFiliais> filho);

    /// \throws std::logic_error se houver ciclo na composição.
    std::vector<OfertaFilial> consultar(const std::string& sku) const;

private:
    /// Nome do nó.
    std::string nome_;
    /// Filhos (folhas ou outros compostos).
    std::vector<std::shared_ptr<IConsultaFiliais>> filhos_;
    mutable bool emConsulta_; ///< guarda contra ciclos (A contém B contém A)
};

/// Handle do Composite.
class AE_NEGOCIO_API ConsultaFiliaisCompostaHandle final
    : public Handle<ConsultaFiliaisCompostaBody>, public IConsultaFiliaisComposta {
public:
    /// Cria o Body do composto chamado \p nome.
    explicit ConsultaFiliaisCompostaHandle(const std::string& nome)
        : Handle<ConsultaFiliaisCompostaBody>(new ConsultaFiliaisCompostaBody(nome)) {}

    std::string nome() const override { return pImpl_->nome(); }
    std::size_t quantidadeFilhos() const override { return pImpl_->quantidadeFilhos(); }
    void adicionar(std::shared_ptr<IConsultaFiliais> filho) override {
        pImpl_->adicionar(std::move(filho));
    }
    std::vector<OfertaFilial> consultar(const std::string& sku) const override {
        return pImpl_->consultar(sku);
    }
};

} // namespace autoestoque

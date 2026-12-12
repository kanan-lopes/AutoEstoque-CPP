#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include "IConsultaFiliais.hpp"
#include "Exportacao.hpp"

namespace autoestoque {

class IConsultaFiliaisComposta : public IConsultaFiliais {
public:
    virtual ~IConsultaFiliaisComposta() = default;

    static AE_NEGOCIO_API std::shared_ptr<IConsultaFiliaisComposta> criar(const std::string& nome);
    virtual std::string nome() const = 0;
    virtual std::size_t quantidadeFilhos() const = 0;
    virtual void adicionar(std::shared_ptr<IConsultaFiliais> filho) = 0;
};

} // namespace autoestoque

/*!
 * \file ConsultaFiliaisComposta.cpp
 * \brief Implementação do Composite de consultas de filiais.
 */
#include "ConsultaFiliaisComposta.hpp"

#include <map>
#include <stdexcept>

namespace autoestoque {

std::shared_ptr<IConsultaFiliaisComposta> IConsultaFiliaisComposta::criar(const std::string& nome) {
    return std::make_shared<ConsultaFiliaisCompostaHandle>(nome);
}

ConsultaFiliaisCompostaBody::ConsultaFiliaisCompostaBody(std::string nome)
    : nome_(std::move(nome)), emConsulta_(false) {}

std::string ConsultaFiliaisCompostaBody::nome() const { return nome_; }

std::size_t ConsultaFiliaisCompostaBody::quantidadeFilhos() const { return filhos_.size(); }

void ConsultaFiliaisCompostaBody::adicionar(std::shared_ptr<IConsultaFiliais> filho) {
    if (!filho) throw std::invalid_argument("Filho nulo no composto de filiais");
    filhos_.push_back(std::move(filho));
}

std::vector<OfertaFilial> ConsultaFiliaisCompostaBody::consultar(const std::string& sku) const {
    if (emConsulta_) throw std::logic_error("Ciclo detectado na composição de filiais");

    struct Guarda {
        bool& flag;
        explicit Guarda(bool& f) : flag(f) { flag = true; }
        ~Guarda() { flag = false; }
    } guarda(emConsulta_);

    // Loja repetida em vários filhos: prevalece a oferta mais próxima.
    std::map<std::string, OfertaFilial> melhores;
    for (const auto& filho : filhos_) {
        for (const auto& oferta : filho->consultar(sku)) {
            auto it = melhores.find(oferta.lojaId);
            if (it == melhores.end() || oferta.distanciaKm < it->second.distanciaKm) {
                melhores[oferta.lojaId] = oferta;
            }
        }
    }

    std::vector<OfertaFilial> resultado;
    resultado.reserve(melhores.size());
    for (const auto& par : melhores) resultado.push_back(par.second);
    return resultado;
}

} // namespace autoestoque

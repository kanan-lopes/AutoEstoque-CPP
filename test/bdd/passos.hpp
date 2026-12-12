/*!
 * \file passos.hpp
 * \brief Registro das step definitions do AutoEstoque.
 */
#ifndef BDD_PASSOS_HPP
#define BDD_PASSOS_HPP

#include "bdd.hpp"
#include "mundo.hpp"

namespace bdd {
/// Registra todos os passos no executor.
void registrarPassos(Executor<Mundo>& executor);
}

#endif

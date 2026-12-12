/*!
 * \file Exportacao.hpp
 * \brief Macros de exportação/importação de símbolos das bibliotecas dinâmicas.
 *
 * O produto é entregue como um executável e três componentes dinâmicos
 * (DLLs no Windows, SOs no Linux):
 *
 *  - \c ae_dados        : camada de persistência (SQLite + Data Mapper);
 *  - \c ae_negocio      : camada de lógica de negócio;
 *  - \c ae_apresentacao : camada de apresentação (console ou GUI Qt).
 *
 * Cada componente define \c AE_CONSTRUINDO_<NOME> ao ser compilado; quem apenas
 * o utiliza (outro componente, o executável ou os testes) importa os símbolos.
 */
#pragma once

#if defined(_WIN32)
#  define AE_SIMBOLO_EXPORTA __declspec(dllexport)
#  define AE_SIMBOLO_IMPORTA __declspec(dllimport)
#else
/// Exporta o símbolo da DLL/SO.
#  define AE_SIMBOLO_EXPORTA __attribute__((visibility("default")))
/// Importa o símbolo da DLL/SO.
#  define AE_SIMBOLO_IMPORTA
#endif

#if defined(AE_CONSTRUINDO_DADOS)
#  define AE_DADOS_API AE_SIMBOLO_EXPORTA
#else
/// Exporta/importa símbolos do componente ae_dados.
#  define AE_DADOS_API AE_SIMBOLO_IMPORTA
#endif

#if defined(AE_CONSTRUINDO_NEGOCIO)
#  define AE_NEGOCIO_API AE_SIMBOLO_EXPORTA
#else
/// Exporta/importa símbolos do componente ae_negocio.
#  define AE_NEGOCIO_API AE_SIMBOLO_IMPORTA
#endif

#if defined(AE_CONSTRUINDO_APRESENTACAO)
#  define AE_APRESENTACAO_API AE_SIMBOLO_EXPORTA
#else
/// Exporta/importa símbolos do componente de apresentação.
#  define AE_APRESENTACAO_API AE_SIMBOLO_IMPORTA
#endif

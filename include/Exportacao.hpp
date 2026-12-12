#pragma once

#if defined(_WIN32) && !defined(AE_LIGACAO_ESTATICA)
#  define AE_EXPORTAR __declspec(dllexport)
#  define AE_IMPORTAR __declspec(dllimport)
#else
#  define AE_EXPORTAR
#  define AE_IMPORTAR
#endif

#ifdef AE_CONSTRUINDO_DADOS
#  define AE_DADOS_API AE_EXPORTAR
#else
#  define AE_DADOS_API AE_IMPORTAR
#endif

#ifdef AE_CONSTRUINDO_NEGOCIO
#  define AE_NEGOCIO_API AE_EXPORTAR
#else
#  define AE_NEGOCIO_API AE_IMPORTAR
#endif

#ifdef AE_CONSTRUINDO_APRESENTACAO
#  define AE_APRESENTACAO_API AE_EXPORTAR
#else
#  define AE_APRESENTACAO_API AE_IMPORTAR
#endif

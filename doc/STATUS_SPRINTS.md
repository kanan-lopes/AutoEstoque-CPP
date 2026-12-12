# Status por sprint

Legenda: ✅ feito e testado · 🟡 parcial / depende de ação do grupo · ❌ não feito

| Sprint / critério | Situação | Onde |
|---|---|---|
| **5** Documento de requisitos, histórias BDD, testes funcionais automatizados | ✅ cenários BDD **executáveis** (20) + 6 testes funcionais | `test/bdd/features/*.feature`, `test/funcional/` |
| **5** Histórico de commits equilibrado entre os membros | 🟡 não verificável pelo código — conferir no GitHub (`git shortlog -sn`) | repositório |
| **6** Estrutura `src/ bin/ test/{unit,funcional}` + 1 `main.cpp` por conjunto | ✅ | raiz |
| **6** `unit_<Classe>.h/.cpp`, `unit_<Classe>_<metodo>()`, `run_unit_tests_<Classe>()`, `unit_tests.*` para globais | ✅ 16 grupos | `test/unit/` |
| **6** API por interfaces separadas das classes concretas | ✅ | `include/` × `src/` |
| **6** 3 camadas como componentes coesos e fracamente acoplados | ✅ | `src/{dados,negocio,apresentacao}` |
| **6 (bônus)** Múltiplos usuários remotos e simultâneos | ❌ ver `ARQUITETURA.md` | — |
| **7** Componentização (DLL/SO) + fábricas | ✅ 3 componentes + exe | `Makefile`, `qt/*.pro` |
| **8** Handle/Body em todas as classes concretas + teste unitário | ✅ | `include/HandleBody.hpp`, `doc/HANDLE_BODY.md`, `test/unit/unit_{Body,Handle}.cpp` |
| **9 (bônus)** Composite | ✅ (consulta de filiais em rede/região/filial) | `IConsultaFiliaisComposta` |
| **10.1** Documentação de código (Doxygen) | ✅ `make docs`, 0 avisos | `Doxyfile` |
| **10.2** GUI funcional | ✅ Qt, ligada ao banco SQLite | `qt/`, `src/gui/` |
| **10.3** Interfaces de código separadas | ✅ | `include/` |
| **10.4** Inversão de controle (customização em tempo de compilação) | ✅ `IPoliticaReposicao` | ver `ARQUITETURA.md` |
| **10.5** Injeção de objetos, exe + 3 DLLs | ✅ | `src/main.cpp`, `qt/main.cpp` |
| **10.6** Patterns: Singleton, Factory/Abstract Factory, Composite, Data Mapper | ✅ | tabela em `ARQUITETURA.md` |
| **10.7** Banco relacional | ✅ SQLite | `src/dados/` |
| **10.8a** BDD no nível funcional | ✅ (runner Gherkin próprio em C++) | `test/bdd/` |
| **10.8b** QTest no nível da GUI | ✅ 15 casos | `test/gui/` |

## Como o grupo deve conferir antes de entregar

1. `make test` (unit + funcional + BDD) e, com Qt, abrir `qt/AutoEstoque.pro` e rodar `testeGui`.
2. `make docs` e abrir `doc/api/html/index.html`.
3. Commits: cada integrante deve ter commits reais (`git shortlog -sn`). Este pacote foi
   gerado em lote; **distribuam os commits e as issues de acordo com quem fez cada parte**.

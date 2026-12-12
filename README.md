# AutoEstoque — Reposição de estoque em 3 camadas (C++17)

Sistema de reposição de estoque com **três funcionalidades**:

- **F01** — consultar disponibilidade de um produto em filiais próximas;
- **F02** — sugerir transferência entre lojas quando o produto atinge o ponto de pedido;
- **F03** — gerar pedido ao fornecedor, respeitando a decisão sobre a transferência;

mais **persistência em SQLite** (estoque, ofertas das filiais e pedidos), **rede de filiais em
hierarquia** (Composite) e **política de reposição customizável** (inversão de controle).

Entregue como **executável + 3 componentes dinâmicos** (DLL/SO): dados, negócio e apresentação.
Detalhes em [doc/ARQUITETURA.md](doc/ARQUITETURA.md); o idioma Handle/Body em
[doc/HANDLE_BODY.md](doc/HANDLE_BODY.md); o que está pronto por sprint em
[doc/STATUS_SPRINTS.md](doc/STATUS_SPRINTS.md).

## Organização

```text
AutoEstoque-CPP/
├── include/                 # API pública: só interfaces, tipos e HandleBody.hpp
├── src/
│   ├── main.cpp             # executável de console (raiz de composição / injeção)
│   ├── dados/               # componente ae_dados: Singleton, Data Mappers, Abstract Factory (SQLite)
│   ├── negocio/             # componente ae_negocio: serviços, política padrão, Composite
│   ├── apresentacao/        # componente ae_apresentacao: interface de console
│   ├── gui/                 # componente ae_apresentacao_gui: janela Qt (+ .ui)
│   └── demo/                # dublês e exemplo de política do cliente (compilados com quem usa)
├── qt/                      # projetos qmake: AutoEstoque.pro (raiz), componentes, executável da GUI
├── test/
│   ├── unit/                # unit_<Classe>.h/.cpp  +  unit_tests.* (globais)  +  main.cpp
│   ├── funcional/           # 6 testes funcionais (F01–F06)
│   ├── bdd/                 # runner Gherkin + features/*.feature (aceitação BDD)
│   └── gui/                 # testes de aceitação da GUI (QtTest)
├── doc/                     # arquitetura, Handle/Body, status, cenários da GUI, Gitflow
├── Doxyfile  Makefile  bin/
```

## Build e execução (g++ e GNU Make — Linux, ou MinGW/MSYS2 no Windows)

Instale os cabeçalhos e a biblioteca de desenvolvimento do SQLite antes de compilar.

- Debian/Ubuntu: `sudo apt install libsqlite3-dev`.
- MSYS2 MinGW64: `pacman -S mingw-w64-x86_64-sqlite3`. Use o terminal MinGW64.
  A DLL do SQLite deve estar no `PATH` também ao executar o programa.

Para uma instalação em um diretório customizado, passe `SQLITE_CPPFLAGS=-I/caminho/include`
e `SQLITE_LIBS="-L/caminho/lib -lsqlite3"` ao Makefile. No Qt Creator, veja
[Integração Qt](doc/INTEGRACAO_QT.md) para configurar os caminhos do kit.

```bash
make                       # bin/autoestoque + libae_dados / libae_negocio / libae_apresentacao
./bin/autoestoque          # console; banco em ./autoestoque.db  (ou: ./bin/autoestoque outro.db)
make test                  # unitários + funcionais + BDD
make unit | make funcional | make bdd
make docs                  # Doxygen -> doc/api/html/index.html
make clean
```

No Windows (MSYS2 MinGW64): `mingw32-make` e `mingw32-make test`; as DLLs ficam em `bin/` junto do `.exe`.

Comandos do console (`ajuda` lista todos): `produto`, `produtos`, `filial`, `filiais`, `transferir`,
`pedir <sku> <loja> [recusar]`, `vender`, `receber`, `pedidos`, `sair`.

## Interface gráfica e testes da GUI (Qt 6 / qmake)

Abra **`qt/AutoEstoque.pro`** no Qt Creator (kit Qt 6 Desktop) e compile tudo: gera as 3 bibliotecas, o
`AutoEstoqueQt` e o `testeGui` em `bin/`. Pelo terminal: `cd qt && qmake AutoEstoque.pro && make`
(`mingw32-make` no Windows). Veja [doc/INTEGRACAO_QT.md](doc/INTEGRACAO_QT.md).

## Rastreabilidade de testes

| O quê | Arquivo | Quantidade |
|---|---|---|
| Unitários (1 função por método, 1 `run_unit_tests_*` por classe) | `test/unit/` | 16 grupos |
| Funcionais F01–F06 | `test/funcional/funcional_tests.cpp` | 6 |
| Aceitação BDD (Gherkin em português) | `test/bdd/features/*.feature` | 20 cenários |
| Aceitação da GUI (QtTest) | `test/gui/test_gui.cpp` | 15 casos (+ init/cleanup) |

Os testes unitários e funcionais usam `assert`/exceções e são compilados com a biblioteca SQLite do sistema.

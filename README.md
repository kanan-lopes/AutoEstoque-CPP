# AutoEstoque — API C++ de Reposição de Estoque & Interface Qt

Implementação da camada de lógica de negócio desacoplada com **um serviço** (`IServicoReposicao`) e **três funcionalidades principais**, conforme a especificação API v2:

- **F01** — Consultar disponibilidade de produto em filiais próximas (`consultarDisponibilidade`).
- **F02** — Sugerir transferência entre lojas quando o produto atingir o ponto de pedido (`sugerirTransferencia`).
- **F03** — Gerar pedido ao fornecedor se necessário, respeitando a decisão sobre transferência (`gerarPedidoAoFornecedor`).

## Arquitetura e Desacoplamento

- **Contratos Públicos (`include/`):** Toda a comunicação com a regra de negócio ocorre exclusivamente através da interface abstrata `IServicoReposicao` e dos modelos de domínio definidos em `TiposDominio.hpp`.
- **Factory Method:** A criação do serviço concreto (`ServicoReposicaoImpl`, encapsulado em `src/`) é feita exclusivamente via `IServicoReposicao::criar(consulta, envio, config)`, ocultando detalhes internos de implementação dos clientes (CLI, GUI e suítes de teste).
- **Inversão de Dependência:** As integrações externas com outras lojas e fornecedores são abstraídas por `IConsultaFiliais` e `IEnvioPedidos`. A demonstração e os testes utilizam implementações simuladas, sem comunicação real de rede ou envio real de e-mail.

Todas as integrações externas são **simuladas**: `ConsultaFiliaisDemo` fornece dados locais e `EnvioPedidosDemo` armazena pedidos em memória. Nenhum e-mail, compra, transferência física ou requisição de rede é realizada.

## Diretórios e entradas

```text
AutoEstoque-CPP/
├── bin/                          # .o, .exe e demais binários (ignorados no Git)
├── include/                      # Contratos públicos e tipos de domínio
│   ├── IServicoReposicao.hpp     # Interface do serviço e Factory Method
│   ├── IConsultaFiliais.hpp      # Abstração de consulta às filiais
│   ├── IEnvioPedidos.hpp         # Abstração de envio de pedidos ao fornecedor
│   └── TiposDominio.hpp          # Estruturas (Produto, OfertaFilial, Pedido, etc.) e enums
├── src/
│   ├── main.cpp                  # Executável de demonstração em linha de comando (CLI)
│   ├── ServicoReposicaoImpl.hpp  # Declaração da implementação concreta
│   ├── ServicoReposicaoImpl.cpp  # Implementação concreta da lógica de reposição
│   ├── demo/
│   │   ├── SimulacaoReposicao.hpp
│   │   └── SimulacaoReposicao.cpp
│   └── gui/
│       ├── mainwindow.hpp        # Janela principal Qt (desacoplada via IServicoReposicao)
│       ├── mainwindow.cpp
│       └── mainwindow.ui
├── qt/
│   ├── main.cpp                  # Ponto de entrada da aplicação gráfica (GUI)
│   └── AutoEstoqueQt.pro         # Projeto qmake da aplicação Qt
├── test/
│   ├── funcional/               # três funções cobrindo 13 cenários
│   │   ├── main.cpp
│   │   ├── funcional_tests.h
│   │   └── funcional_tests.cpp
│   ├── unit/
│   │   ├── main.cpp
│   │   ├── unit_tests.h
│   │   └── unit_tests.cpp
│   └── gui/
│       ├── GuiTests.pro          # Projeto qmake dos testes automatizados da GUI
│       └── test_gui.cpp
├── doc/
│   ├── INTEGRACAO_QT.md
│   ├── CENARIOS_GUI_QT.md
│   └── GUIA_GITFLOW.md
├── Makefile                     # testes C++ independentes do Qt
└── .gitignore

```

## Build e Execução

### 1. Núcleo de Negócio, CLI e Testes Automatizados (`g++` e GNU Make)

```bash
make
./bin/autoestoque
make funcional
make unit
make test
make clean

```

No Windows com MinGW/MSYS2 (`mingw32-make`), os executáveis gerados são:

* `bin/autoestoque.exe` — Demonstração via terminal (CLI)
* `bin/teste_funcional.exe` — Testes funcionais das regras F01–F03
* `bin/teste_unitario.exe` — Testes unitários isolados de validação e limites

### 2. Interface Gráfica e Testes de GUI (`Qt 6 / qmake`)

**Pelo Qt Creator:**

* Abra `qt/AutoEstoqueQt.pro` para compilar e executar a interface gráfica interativa (`bin/AutoEstoqueQt.exe`).
* Abra `test/gui/GuiTests.pro` para compilar e executar a suíte de testes automatizados da interface com `QtTest` (`bin/testeGui.exe`).

**Pelo terminal (com a pasta `bin` do Qt no `PATH`):**

```bash
# Aplicação gráfica
cd qt
qmake AutoEstoqueQt.pro
mingw32-make
../bin/AutoEstoqueQt.exe

# Testes automatizados da GUI
cd ../test/gui
qmake GuiTests.pro
mingw32-make
../../bin/testeGui.exe

```

## Rastreabilidade de Testes

| Camada / Funcionalidade | Arquivo de Teste | Cobertura |
| --- | --- | --- |
| **F01** (Consulta de filiais) | `test/funcional/funcional_tests.cpp` | `consultarDisponibilidadeFuncionalTest()` (T01–T04) |
| **F02** (Sugestão de transferência) | `test/funcional/funcional_tests.cpp` | `sugerirTransferenciaFuncionalTest()` (T01–T03) |
| **F03** (Pedido ao fornecedor) | `test/funcional/funcional_tests.cpp` | `gerarPedidoAoFornecedorFuncionalTest()` (T01–T06) |
| **Regras e validações isoladas** | `test/unit/unit_tests.cpp` | Testes unitários de fronteira e validação da API |
| **Interface Gráfica (`MainWindow`)** | `test/gui/test_gui.cpp` | 16 casos de teste via `QtTest` cobrindo F01–F03 e estado da UI |

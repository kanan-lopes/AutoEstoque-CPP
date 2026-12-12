# Integração Qt (GUI) com as três camadas

A GUI é uma **apresentação** alternativa: `src/gui/` compila no componente `ae_apresentacao_gui`
(Qt Widgets + `mainwindow.ui`). Ela só conhece as interfaces `IConsultaFiliais`, `IEnvioPedidos` e
`IServicoReposicao`; quem fornece as implementações é o executável `qt/main.cpp`.

| Arquivo | Papel |
|---|---|
| `qt/AutoEstoque.pro` | projeto raiz (subdirs): 3 bibliotecas + executável + testes da GUI |
| `qt/ae_dados.pro`, `qt/ae_negocio.pro`, `qt/ae_apresentacao_gui.pro` | componentes dinâmicos |
| `qt/AutoEstoqueQt.pro`, `qt/main.cpp` | executável: abre o SQLite, semeia filiais de demonstração, injeta as portas na `MainWindow` |
| `test/gui/GuiTests.pro`, `test/gui/test_gui.cpp` | testes de aceitação com QtTest |

O componente de dados usa a biblioteca SQLite instalada. Instale o pacote de desenvolvimento
correspondente ao compilador do kit. Se o Qt Creator estiver fora do ambiente do MSYS2,
configure `SQLITE_INCLUDE_DIR` e `SQLITE_LIB_DIR` no ambiente de compilação do projeto
(por exemplo, `C:/msys64/mingw64/include` e `C:/msys64/mingw64/lib` para MinGW64).
Para executar no Windows, inclua a pasta `bin` dessa instalação no `PATH` do ambiente de execução.

Banco da GUI: variável de ambiente `AUTOESTOQUE_DB` ou `autoestoque.db` ao lado do executável.

## Passo a passo (Qt Creator, Windows/MinGW)

1. Abrir `qt/AutoEstoque.pro`; escolher um kit Qt 6 Desktop (MinGW); Compilar tudo.
2. Tudo é gerado em `bin/` (DLLs e executáveis juntos; o Windows procura as DLLs na pasta do `.exe`).
3. Executar `AutoEstoqueQt`; executar `testeGui` para os testes automatizados.

Pelo terminal (Qt no `PATH`): `cd qt && qmake AutoEstoque.pro && mingw32-make` e depois
`..\bin\testeGui.exe`.

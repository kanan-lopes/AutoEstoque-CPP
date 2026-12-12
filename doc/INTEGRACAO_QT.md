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

Banco da GUI: variável de ambiente `AUTOESTOQUE_DB` ou `autoestoque.db` ao lado do executável.

## Passo a passo (Qt Creator, Windows/MinGW)

Instale o SQLite no mesmo ambiente do compilador e do Qt. No MSYS2 UCRT64:
`pacman -S --needed mingw-w64-ucrt-x86_64-sqlite3`. Execute a GUI e os testes nesse ambiente.

1. Abrir `qt/AutoEstoque.pro`; escolher um kit Qt 6 Desktop (MinGW); Compilar tudo.
2. Tudo é gerado em `bin/` (DLLs e executáveis juntos; o Windows procura as DLLs na pasta do `.exe`).
3. Executar `AutoEstoqueQt`; executar `testeGui` para os testes automatizados.

Pelo terminal (Qt no `PATH`): `cd qt && qmake AutoEstoque.pro && mingw32-make` e depois
`..\bin\testeGui.exe`.

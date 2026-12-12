# Arquitetura do AutoEstoque

## Visão em 3 camadas / 3 componentes dinâmicos + executável

```mermaid
flowchart LR
  EXE["autoestoque / AutoEstoqueQt<br/>(raiz de composição: cria e INJETA)"]
  AP["ae_apresentacao<br/>(console)  |  ae_apresentacao_gui (Qt)"]
  NE["ae_negocio<br/>serviços + política + Composite"]
  DA["ae_dados<br/>SQLite + Data Mappers + Singleton"]
  EXE --> AP
  EXE --> NE
  EXE --> DA
  AP -. "só interfaces (include/)" .-> NE
  NE -. "só interfaces (include/)" .-> DA
```

| Componente | Linux | Windows | Conteúdo |
|---|---|---|---|
| Dados | `libae_dados.so` | `ae_dados.dll` | `GerenciadorConexao` (Singleton), repositórios SQLite (Data Mapper), `FabricaDadosSqlite` (Abstract Factory), SQLite instalado como dependência externa |
| Negócio | `libae_negocio.so` | `ae_negocio.dll` | `ServicoReposicao`, `ServicoEstoque`, política padrão, `ConsultaFiliaisComposta` |
| Apresentação | `libae_apresentacao.so` (console) / `libae_apresentacao_gui.so` (Qt) | idem `.dll` | interface com o usuário |
| Executável | `bin/autoestoque` / `bin/AutoEstoqueQt` | `.exe` | só `main`: monta as peças |

**Baixo acoplamento.** Os componentes não têm dependência de *link* entre si (exceção declarada:
a GUI chama a fábrica `IServicoReposicao::criar`, então liga com `ae_negocio`). Falam apenas pelas
interfaces de `include/`. Trocar SQLite por MySQL = nova `IFabricaDados`; trocar a tela = nova
`IApresentacao`; nada muda nas outras camadas.

## Injeção de objetos e inversão de controle

* **Injeção (DI).** `src/main.cpp` (e `qt/main.cpp`) são os únicos que conhecem as três camadas:
  criam os repositórios via `IFabricaDados`, entregam-nos ao `IServicoReposicao::criar(...)` e
  entregam os serviços à apresentação. Nenhuma classe cria suas próprias dependências.
* **Inversão de controle em tempo de compilação.** `IPoliticaReposicao` é o ponto de extensão do
  "framework": o serviço decide *quando* chamar (`precisaRepor`, `quantidadeDoPedido`), a aplicação
  decide *o quê*. Exemplo: `src/demo/PoliticaLoteMultiplo.hpp` (fornecedor que vende em lotes),
  usado em `src/main.cpp`; a política padrão é `PoliticaReposicaoPadrao`.

## Padrões de projeto

| Padrão | Onde |
|---|---|
| **Singleton** | `GerenciadorConexao` (`src/dados/`) — única conexão SQLite |
| **Factory Method** | `IServicoReposicao::criar`, `IServicoEstoque::criar`, `IPoliticaReposicao::criarPadrao`, `IApresentacao::criarConsole`, `IConsultaFiliaisComposta::criar` |
| **Abstract Factory** | `IFabricaDados` → família de repositórios SQLite (`criarSqlite`) |
| **Composite** | `IConsultaFiliaisComposta`: rede → região → filiais, em qualquer profundidade (sprint 9) |
| **Data Mapper** | `ProdutoRepositorioSqlite`, `OfertaRepositorioSqlite`, `PedidoRepositorioSqlite`: o domínio (`Produto`...) não conhece SQL |
| **Handle/Body (Bridge)** | todas as classes concretas — ver [HANDLE_BODY.md](HANDLE_BODY.md) |
| **Strategy / IoC** | `IPoliticaReposicao` |

## Persistência

SQLite vinculado ao componente `ae_dados` como biblioteca externa. Instale o pacote de desenvolvimento
correspondente ao compilador (ver README). Tabelas `produto`, `oferta_filial` e `pedido`, criadas
por `GerenciadorConexao::abrir`. SQL sempre com parâmetros ligados (sem concatenação).
O envio ao fornecedor continua **simulado**: `IPedidoRepositorio::enviar` grava o pedido.

## Limitações conhecidas (honestidade)

* **Múltiplos usuários remotos e simultâneos (bônus da sprint 6): NÃO implementado.** A arquitetura
  permite (as camadas já estão separadas; bastaria um servidor expondo `IServicoReposicao`/
  `IServicoEstoque` e um cliente como nova `IApresentacao`), mas não existe código de rede.
* O Singleton mantém **uma** conexão por processo; `abrir()` fecha a anterior.
* A suíte foi executada no Linux (g++ 13, Qt 6.4). O build para Windows (MinGW) foi **compilado e
  linkado** com sucesso (cross-compilação), mas os binários Windows não puderam ser executados aqui.

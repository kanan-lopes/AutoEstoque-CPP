# Sprint 8 — Handle/Body (Bridge)

## 1. Como aplicar o template à interface `System` do professor?

O `.rar` do professor traz uma implementação **sem** o template: `SystemBody` e `SystemHandle`
repetem à mão a contagem de referências, o construtor de cópia, o `operator=` e o destrutor.
Com o template, cada responsabilidade vai para o lugar certo:

| Papel | Sem template (arquivo do professor) | Com template (`include/HandleBody.hpp`) |
|---|---|---|
| Interface | `System` (abstrata) | `System` (não muda) |
| Body | `SystemBody` com `refCount_`, `attach()`, `detach()` próprios | `class SystemBody : public Body` — só estado e lógica |
| Handle | `SystemHandle : public System` com cópia/atribuição/destrutor manuais | `class SystemHandle : public Handle<SystemBody>, public System` — só delega (`pImpl_->...`) |

Aplicado ao AutoEstoque (mesma receita, nomes do domínio):

```cpp
class ServicoReposicaoBody : public Body { /* regras F01-F03, referências às portas */ };

class ServicoReposicaoHandle final : public Handle<ServicoReposicaoBody>,
                                     public IServicoReposicao {
    ServicoReposicaoHandle(consulta, envio, cfg, politica)
        : Handle<ServicoReposicaoBody>(new ServicoReposicaoBody(consulta, envio, cfg, politica)) {}
    std::vector<OfertaFilial> consultarDisponibilidade(const Produto& p) const override
        { return pImpl_->consultarDisponibilidade(p); }   // delegação
    ...
};
```

### Extensões feitas no template (documentadas em `HandleBody.hpp`)

1. **Construtor protegido `Handle(T* body)`.** O original só faz `new T` (corpo com construtor
   padrão). Os nossos corpos recebem parâmetros (portas injetadas, caminho de banco...).
2. **`numReferencias()`**, para o teste unitário verificar a contagem.
3. `Handle()` em vez de `Handle<T>()` como declarador do construtor (exigido a partir do C++20).

### Pontos do exemplo do professor que precisam de atenção ao compilar fora do Windows

* `#include "sistema.h"` não bate com o arquivo `Sistema.h` (Linux diferencia maiúsculas).
* Falta `#include <string>` onde se usa `std::string`.

## 2. Faz sentido aplicar Handle/Body às **interfaces**?

**Não.** Uma interface é uma classe abstrata sem estado: não há o que compartilhar nem o que
contar. O idioma serve para separar *identidade leve e copiável* (Handle) de *estado e
comportamento compartilhados* (Body). O Handle **implementa** a interface; quem usa a interface
(`IServicoReposicao&`, `IConsultaFiliais*`) continua sem saber que existe um Body. Por isso o
idioma foi aplicado a todas as **classes concretas** e a nenhuma interface.

## 3. Onde foi aplicado

| Interface | Body | Handle | Componente |
|---|---|---|---|
| `IServicoReposicao` | `ServicoReposicaoBody` | `ServicoReposicaoHandle` | ae_negocio |
| `IServicoEstoque` | `ServicoEstoqueBody` | `ServicoEstoqueHandle` | ae_negocio |
| `IPoliticaReposicao` | `PoliticaReposicaoPadraoBody` | `PoliticaReposicaoPadraoHandle` | ae_negocio |
| `IConsultaFiliaisComposta` | `ConsultaFiliaisCompostaBody` | `ConsultaFiliaisCompostaHandle` | ae_negocio |
| `IProdutoRepositorio` | `ProdutoRepositorioSqliteBody` | `ProdutoRepositorioSqliteHandle` | ae_dados |
| `IOfertaRepositorio` | `OfertaRepositorioSqliteBody` | `OfertaRepositorioSqliteHandle` | ae_dados |
| `IPedidoRepositorio` | `PedidoRepositorioSqliteBody` | `PedidoRepositorioSqliteHandle` | ae_dados |
| `IFabricaDados` | `FabricaDadosSqliteBody` | `FabricaDadosSqliteHandle` | ae_dados |
| `IApresentacao` | `ApresentacaoConsoleBody` | `ApresentacaoConsoleHandle` | ae_apresentacao |
| `IConsultaFiliais` (demo) | `ConsultaFiliaisDemoBody` | `ConsultaFiliaisDemoHandle` | src/demo |
| `IEnvioPedidos` (demo) | `EnvioPedidosDemoBody` | `EnvioPedidosDemoHandle` | src/demo |
| `IPoliticaReposicao` (exemplo de IoC) | `PoliticaLoteMultiploBody` | `PoliticaLoteMultiploHandle` | src/demo |

### Classes que de propósito **não** usam o idioma

* `GerenciadorConexao` — **Singleton**: não pode ser copiado; existe uma só instância.
* `ComandoSqlite` — utilitário RAII interno, vive numa única função e não é compartilhado.
* `MainWindow` — widget Qt; o ciclo de vida é da árvore de objetos do Qt (`QObject`).
* `Produto`, `OfertaFilial`, `Pedido`... — tipos de valor (structs) do domínio.

## 4. Teste unitário do uso do template (tarefa 2 da sprint)

`test/unit/unit_Body.cpp` e `unit_Handle.cpp` (equivalentes ao `main.cpp` do professor, com `assert`
no lugar de `cout`) usam um corpo instrumentado (`CorpoTeste`) que conta criações e destruições
(análogo a `numBodyCreated/numBodyDeleted`). Verificam:

* corpo nasce com 0 referências; `attach/detach/refCount`; destruição na última referência;
* construtor padrão e com parâmetro; **cópia compartilha o corpo** (não cria outro);
* `operator=` larga o corpo antigo (que é destruído), adota o novo e trata auto-atribuição;
* destrutor: o corpo só morre com o último handle; nada vaza (criados == destruídos);
* `unit_Handle_concretasDoProjeto`: o mesmo idioma nas classes reais do produto
  (`ServicoReposicaoHandle`, `ServicoEstoqueHandle`, `ConsultaFiliaisCompostaHandle`,
  `PoliticaReposicaoPadraoHandle`, demos) — `numReferencias()` e compartilhamento de estado.

Rodar: `make unit`.

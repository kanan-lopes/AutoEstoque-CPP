Feature: Reposição de estoque
  Scenario Outline: Decisão de reposição e persistência do pedido
    Given um produto com <estoque> unidades, ponto de pedido 5 e máximo 20
    And uma filial com <distancia> km e <disponivel> unidades
    When solicito um pedido com transferência <decisao>
    Then o estado é <status> e o banco contém <quantidade> unidades pedidas

    Examples:
      | estoque | distancia | disponivel | decisao   | status     | quantidade |
      | 5       | 10        | 3          | pendente  | Aguardando | 0          |
      | 5       | 10        | 3          | recusada  | Gerado     | 15         |
      | 5       | 11        | 8          | pendente  | Gerado     | 15         |
      | 4       | 4         | 2          | pendente  | Gerado     | 16         |
      | 6       | 4         | 8          | pendente  | Adequado   | 0          |
      | 0       | 0         | 0          | pendente  | Gerado     | 20         |

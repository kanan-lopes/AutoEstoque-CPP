# language: pt
Funcionalidade: F01 - Consultar disponibilidade em filiais próximas
  Como gerente de loja
  Quero ver quais filiais próximas têm o produto em quantidade razoável
  Para decidir se vale pedir uma transferência

  Contexto:
    Dado que o raio máximo é 10 km e a disponibilidade mínima é 3 unidades
    E o produto "SSD480" do fornecedor "FORN01" tem 5 unidades, ponto de pedido 5 e estoque máximo 20

  Cenário: Filial próxima com estoque suficiente é listada
    Dado que a filial "FILIAL-A" está a 4 km e tem 8 unidades de "SSD480"
    Quando eu consulto as filiais para o produto "SSD480"
    Então a consulta retorna 1 filial
    E a primeira filial da consulta é "FILIAL-A"

  Cenário: Filial fora do raio não é listada
    Dado que a filial "FILIAL-B" está a 11 km e tem 10 unidades de "SSD480"
    Quando eu consulto as filiais para o produto "SSD480"
    Então a consulta retorna 0 filiais

  Cenário: Filial exatamente no limite do raio é listada
    Dado que a filial "FILIAL-L" está a 10 km e tem 3 unidades de "SSD480"
    Quando eu consulto as filiais para o produto "SSD480"
    Então a consulta retorna 1 filial

  Cenário: Filial com pouca quantidade não é listada
    Dado que a filial "FILIAL-C" está a 4 km e tem 2 unidades de "SSD480"
    Quando eu consulto as filiais para o produto "SSD480"
    Então a consulta retorna 0 filiais

  Cenário: As filiais são ordenadas da mais próxima para a mais distante
    Dado que a filial "FILIAL-B" está a 8 km e tem 10 unidades de "SSD480"
    E a filial "FILIAL-A" está a 3 km e tem 9 unidades de "SSD480"
    Quando eu consulto as filiais para o produto "SSD480"
    Então a consulta retorna 2 filiais
    E a primeira filial da consulta é "FILIAL-A"

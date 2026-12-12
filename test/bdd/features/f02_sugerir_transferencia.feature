# language: pt
Funcionalidade: F02 - Sugerir transferência entre lojas
  Como gerente de loja
  Quero receber uma sugestão de transferência quando o produto atinge o ponto de pedido
  Para evitar comprar do fornecedor quando outra loja pode ceder o produto

  Cenário: Produto no ponto de pedido com filial elegível recebe sugestão
    Dado que o raio máximo é 10 km e a disponibilidade mínima é 3 unidades
    E o produto "SSD480" do fornecedor "FORN01" tem 5 unidades, ponto de pedido 5 e estoque máximo 20
    E a filial "FILIAL-A" está a 4 km e tem 8 unidades de "SSD480"
    Quando eu peço a sugestão de transferência para "SSD480"
    Então a sugestão indica a filial "FILIAL-A" com 8 unidades

  Cenário: Produto acima do ponto de pedido não recebe sugestão
    Dado que o produto "SSD480" do fornecedor "FORN01" tem 6 unidades, ponto de pedido 5 e estoque máximo 20
    E a filial "FILIAL-A" está a 4 km e tem 8 unidades de "SSD480"
    Quando eu peço a sugestão de transferência para "SSD480"
    Então não há sugestão de transferência

  Cenário: Sem filial elegível não há sugestão
    Dado que o produto "SSD480" do fornecedor "FORN01" tem 5 unidades, ponto de pedido 5 e estoque máximo 20
    Quando eu peço a sugestão de transferência para "SSD480"
    Então não há sugestão de transferência

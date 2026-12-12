# language: pt
Funcionalidade: F06 - Política de reposição customizada pela aplicação
  Como desenvolvedor da aplicação
  Quero trocar a regra de quantidade do pedido sem alterar o framework
  Para atender fornecedores que vendem apenas em lotes fechados (inversão de controle)

  Contexto:
    Dado que o raio máximo é 10 km e a disponibilidade mínima é 3 unidades
    E o produto "SSD480" do fornecedor "FORN01" tem 5 unidades, ponto de pedido 5 e estoque máximo 20

  Cenário: A política padrão pede até o estoque máximo
    Quando eu gero o pedido ao fornecedor de "SSD480" para a loja "MATRIZ"
    Então o pedido tem status "Gerado" e 15 unidades

  Cenário: A política de lotes arredonda a quantidade para cima
    Dado que a política de reposição exige lotes de 10 unidades
    Quando eu gero o pedido ao fornecedor de "SSD480" para a loja "MATRIZ"
    Então o pedido tem status "Gerado" e 20 unidades
    E o último pedido do banco é de 20 unidades de "SSD480" ao fornecedor "FORN01"

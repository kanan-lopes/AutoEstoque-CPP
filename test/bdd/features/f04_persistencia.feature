# language: pt
Funcionalidade: F04 - Persistência de estoque e pedidos
  Como gerente de loja
  Quero que o estoque e os pedidos fiquem gravados em banco de dados
  Para não perder informações quando o sistema for reiniciado

  Cenário: A venda baixa o estoque e a quantidade sobrevive ao reinício
    Dado que o banco de dados é o arquivo "bdd_persistencia_tmp.db"
    E o produto "SSD480" do fornecedor "FORN01" tem 8 unidades, ponto de pedido 5 e estoque máximo 20
    Quando eu vendo 3 unidades de "SSD480"
    Então a venda é aceita
    E o estoque de "SSD480" é 5 unidades
    Quando o sistema é reiniciado
    Então o estoque de "SSD480" é 5 unidades

  Cenário: O pedido gerado sobrevive ao reinício
    Dado que o banco de dados é o arquivo "bdd_persistencia_tmp.db"
    E o raio máximo é 10 km e a disponibilidade mínima é 3 unidades
    E o produto "SSD480" do fornecedor "FORN01" tem 5 unidades, ponto de pedido 5 e estoque máximo 20
    Quando eu gero o pedido ao fornecedor de "SSD480" para a loja "MATRIZ"
    E o sistema é reiniciado
    Então há 1 pedido registrado no banco
    E o último pedido do banco é de 15 unidades de "SSD480" ao fornecedor "FORN01"

  Cenário: Não é possível vender mais do que o saldo
    Dado que o produto "SSD480" do fornecedor "FORN01" tem 2 unidades, ponto de pedido 5 e estoque máximo 20
    Quando eu vendo 3 unidades de "SSD480"
    Então a venda é recusada
    E o estoque de "SSD480" é 2 unidades

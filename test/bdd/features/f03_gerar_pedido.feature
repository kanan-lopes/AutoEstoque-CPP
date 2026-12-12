# language: pt
Funcionalidade: F03 - Gerar pedido ao fornecedor
  Como gerente de loja
  Quero gerar o pedido de reposição ao fornecedor quando necessário
  Para manter o estoque entre o ponto de pedido e o máximo

  Contexto:
    Dado que o raio máximo é 10 km e a disponibilidade mínima é 3 unidades

  Cenário: Pedido é gerado até o estoque máximo quando não há transferência possível
    Dado que o produto "SSD480" do fornecedor "FORN01" tem 5 unidades, ponto de pedido 5 e estoque máximo 20
    Quando eu gero o pedido ao fornecedor de "SSD480" para a loja "MATRIZ"
    Então o pedido tem status "Gerado" e 15 unidades
    E há 1 pedido registrado no banco

  Cenário: Com transferência possível o sistema aguarda a decisão
    Dado que o produto "SSD480" do fornecedor "FORN01" tem 5 unidades, ponto de pedido 5 e estoque máximo 20
    E a filial "FILIAL-A" está a 4 km e tem 8 unidades de "SSD480"
    Quando eu gero o pedido ao fornecedor de "SSD480" para a loja "MATRIZ"
    Então o pedido tem status "AguardandoDecisao"
    E há 0 pedidos registrados no banco

  Cenário: Recusar a transferência libera o pedido
    Dado que o produto "SSD480" do fornecedor "FORN01" tem 5 unidades, ponto de pedido 5 e estoque máximo 20
    E a filial "FILIAL-A" está a 4 km e tem 8 unidades de "SSD480"
    Quando eu gero o pedido ao fornecedor de "SSD480" para a loja "MATRIZ" recusando a transferência
    Então o pedido tem status "Gerado" e 15 unidades

  Cenário: Estoque acima do ponto de pedido não gera pedido
    Dado que o produto "SSD480" do fornecedor "FORN01" tem 6 unidades, ponto de pedido 5 e estoque máximo 20
    Quando eu gero o pedido ao fornecedor de "SSD480" para a loja "MATRIZ"
    Então o pedido tem status "EstoqueAdequado"
    E há 0 pedidos registrados no banco

  Cenário: Loja solicitante vazia é dado inválido
    Dado que o produto "SSD480" do fornecedor "FORN01" tem 5 unidades, ponto de pedido 5 e estoque máximo 20
    Quando eu gero o pedido ao fornecedor de "SSD480" para a loja ""
    Então o pedido tem status "DadosInvalidos"

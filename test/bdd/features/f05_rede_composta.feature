# language: pt
Funcionalidade: F05 - Consultar uma rede de filiais organizada em regiões
  Como diretor da rede
  Quero organizar filiais em regiões, e regiões em redes maiores
  Para que a consulta de disponibilidade percorra toda a hierarquia (Composite)

  Cenário: A consulta percorre regiões aninhadas em três níveis
    Dado que o raio máximo é 10 km e a disponibilidade mínima é 3 unidades
    E o produto "SSD480" do fornecedor "FORN01" tem 5 unidades, ponto de pedido 5 e estoque máximo 20
    E existe a rede "Brasil"
    E existe a rede "Sudeste"
    E existe a rede "MG"
    E a rede "MG" contém a filial "ITABIRA" a 3 km com 7 unidades
    E a rede "Sudeste" contém a rede "MG"
    E a rede "Sudeste" contém a filial "SAO-PAULO" a 9 km com 4 unidades
    E a rede "Brasil" contém a rede "Sudeste"
    E a rede "Brasil" contém a filial "MANAUS" a 500 km com 50 unidades
    Quando eu consulto as filiais da rede "Brasil" para o produto "SSD480"
    Então a consulta retorna 2 filiais
    E a primeira filial da consulta é "ITABIRA"

  Cenário: Rede sem filiais elegíveis devolve consulta vazia
    Dado que o produto "SSD480" do fornecedor "FORN01" tem 5 unidades, ponto de pedido 5 e estoque máximo 20
    E existe a rede "Vazia"
    Quando eu consulto as filiais da rede "Vazia" para o produto "SSD480"
    Então a consulta retorna 0 filiais

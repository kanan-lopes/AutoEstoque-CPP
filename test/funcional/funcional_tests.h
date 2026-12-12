#ifndef AUTOESTOQUE_FUNCIONAL_TESTS_H
#define AUTOESTOQUE_FUNCIONAL_TESTS_H

// Um teste funcional por funcionalidade do produto.
void consultarDisponibilidadeFuncionalTest(); // F01
void sugerirTransferenciaFuncionalTest();     // F02
void gerarPedidoAoFornecedorFuncionalTest();  // F03
void persistenciaFuncionalTest();             // F04 - estoque e pedidos em banco SQLite
void redeCompostaFuncionalTest();             // F05 - consulta em rede de regioes (Composite)
void politicaCustomizadaFuncionalTest();      // F06 - inversao de controle da politica

#endif

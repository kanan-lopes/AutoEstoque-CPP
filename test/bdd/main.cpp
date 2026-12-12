#include "IFabricaDados.hpp"
#include "IServicoReposicao.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

using namespace autoestoque;

namespace {

void verificarExemplo(std::string linha) {
    for (char& caractere : linha) {
        if (caractere == '|') caractere = ' ';
    }
    std::istringstream campos(linha);
    Produto produto{"SSD480", "FORN01", 0, 5, 20};
    OfertaFilial oferta{"FILIAL", 0, 0};
    std::string decisao, esperado, excedente;
    int quantidade;
    if (!(campos >> produto.quantidadeAtual >> oferta.distanciaKm >> oferta.quantidade
                 >> decisao >> esperado >> quantidade) ||
        (campos >> excedente) || (decisao != "pendente" && decisao != "recusada")) {
        throw std::runtime_error("Exemplo BDD inválido");
    }

    auto fabrica = IFabricaDados::criarSqlite(":memory:");
    auto ofertas = fabrica->criarOfertaRepositorio();
    auto pedidos = fabrica->criarPedidoRepositorio();
    ofertas->salvar(produto.sku, oferta);
    auto servico = IServicoReposicao::criar(*ofertas, *pedidos, 10.0, 3);
    const auto resultado = servico->gerarPedidoAoFornecedor(produto, "MATRIZ", decisao == "recusada");
    const auto gravados = pedidos->listar();
    const bool estadoCorreto =
        (esperado == "Gerado" && resultado.status == StatusPedido::Gerado) ||
        (esperado == "Aguardando" && resultado.status == StatusPedido::AguardandoDecisao) ||
        (esperado == "Adequado" && resultado.status == StatusPedido::EstoqueAdequado);
    const bool bancoCorreto = quantidade == 0 ? gravados.empty() :
        gravados.size() == 1 && gravados.front().quantidade == quantidade &&
        gravados.front().sku == produto.sku;
    if (!estadoCorreto || !bancoCorreto) {
        throw std::runtime_error("Estado ou pedido persistido diverge do cenário");
    }
}

} // namespace

int main(int argc, char* argv[]) {
    const auto arquivo = std::filesystem::path(argc > 1 ? argv[1] : "test/bdd/features") /
                         "reposicao.feature";
    std::ifstream entrada(arquivo);
    if (!entrada) {
        std::cerr << "Não foi possível abrir " << arquivo << '\n';
        return 1;
    }

    std::string linha;
    int numeroLinha = 0;
    int exemplos = 0;
    try {
        while (std::getline(entrada, linha)) {
            ++numeroLinha;
            const auto inicio = linha.find_first_not_of(" \t");
            if (inicio == std::string::npos || linha[inicio] != '|') continue;
            if (linha.find("| estoque |") != std::string::npos) continue;
            verificarExemplo(linha);
            ++exemplos;
        }
        if (exemplos == 0) throw std::runtime_error("Nenhum exemplo executado");
    } catch (const std::exception& erro) {
        std::cerr << arquivo << ':' << numeroLinha << ": " << erro.what() << '\n';
        return 1;
    }
    std::cout << "PASS: " << exemplos << " exemplos BDD aprovados\n";
}

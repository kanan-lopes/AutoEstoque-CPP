#include "IServicoReposicao.hpp"

#include "demo/SimulacaoReposicao.hpp"
#include "gui/mainwindow.hpp"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    // As interfaces externas são simuladas nesta versão da aplicação Qt.
    autoestoque::ConsultaFiliaisDemo consulta;
    autoestoque::EnvioPedidosDemo envio;

class EnvioDemonstracao final : public IEnvioPedidos {
public:
    bool enviar(const Pedido& pedido) override {
        std::cout << "[SIMULACAO] Pedido: SKU=" << pedido.sku
                  << ", unidades=" << pedido.quantidade
                  << ", fornecedor=" << pedido.fornecedorId << '\n';
        return true;
    }
};

int main() {
    ConsultaDemonstracao consulta;
    EnvioDemonstracao envio;

    // Instanciação via Factory Method e manipulação exclusiva pela interface IServicoReposicao
    auto servico = IServicoReposicao::criar(consulta, envio, ConfiguracaoReposicao{10.0, 3});
    const Produto produto{"SSD480", "FORN01", 5, 5, 20};

    const auto ofertas = servico->consultarDisponibilidade(produto);
    std::cout << "F01: ofertas elegiveis = " << ofertas.size() << '\n';

    const auto sugestao = servico->sugerirTransferencia(produto);
    std::cout << "F02: transferencia = "
              << (sugestao.disponivel ? sugestao.lojaId : "indisponivel") << '\n';

    const auto resultado = servico->gerarPedidoAoFornecedor(produto, "MATRIZ", false);
    std::cout << "F03: status = "
              << (resultado.status == StatusPedido::AguardandoDecisao
                      ? "aguardando decisao" : "outro status") << '\n';
    return 0;
}

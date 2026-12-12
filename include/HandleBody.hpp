/*!
 * \file HandleBody.hpp
 * \brief Idioma Handle/Body (padrão Bridge) com contagem de referências.
 *
 * Template original do Prof. Tiago Garcia de Senna Carneiro (UFOP), baseado na
 * classe \c teCounted de Ricardo Cartaxo e Gilberto Câmara (TerraLib).
 *
 * Adaptações feitas pelo grupo (marcadas como "EXTENSÃO"):
 *  - construtor protegido \c Handle(T*) para criar corpos que exigem
 *    parâmetros (o template original só sabia fazer \c new T);
 *  - \c numReferencias() para permitir a verificação em testes unitários;
 *  - \c Handle() em vez de \c Handle<T>() como declarador de construtor
 *    (forma exigida a partir do C++20).
 *
 * \par Como usar
 * \code
 * class FooBody : public Body { ... lógica e estado ... };
 * class FooHandle : public Handle<FooBody>, public IFoo {
 *     FooHandle(args) : Handle<FooBody>(new FooBody(args)) {}
 *     int op() override { return pImpl_->op(); }   // delegação
 * };
 * \endcode
 *
 * O Handle é um objeto leve, copiável; todas as cópias compartilham o mesmo
 * Body. O Body é destruído quando o último Handle desaparece.
 * Interfaces (classes abstratas, sem estado) NÃO recebem o idioma: quem o
 * recebe é a classe concreta que as implementa.
 */
#if ! defined( HANDLE_BODY )
#define HANDLE_BODY

/*!
 * \brief Referência leve (handle) para um corpo (body) com contagem de referências.
 * \tparam T tipo do corpo; deve derivar de Body.
 */
template <class T>
class Handle
{
public:
    /// Construtor padrão: cria um corpo T com construtor padrão.
    Handle() {
        pImpl_ = new T;
        pImpl_->attach();
    }

    /// Destrutor: libera uma referência (o corpo morre com a última).
    virtual ~Handle() { pImpl_->detach(); }

    /// Construtor de cópia: compartilha o corpo e conta mais uma referência.
    Handle(const Handle& hd) : pImpl_(hd.pImpl_) { pImpl_->attach(); }

    /// Operador de atribuição: passa a compartilhar o corpo de \p hd.
    Handle& operator=(const Handle& hd) {
        if (this != &hd) {
            hd.pImpl_->attach();
            pImpl_->detach();
            pImpl_ = hd.pImpl_;
        }
        return *this;
    }

    /// EXTENSÃO: número de handles que compartilham o corpo atual.
    int numReferencias() const { return pImpl_->refCount(); }

protected:
    /// EXTENSÃO: assume a posse de um corpo já construído (com parâmetros).
    explicit Handle(T* body) : pImpl_(body) { pImpl_->attach(); }

    /// Referência para a implementação.
    T* pImpl_;
};

/*!
 * \brief Corpo com contagem de referências (baseado em \c teCounted, TerraLib).
 */
class Body
{
public:
    /// Zero referências enquanto o objeto está sendo construído.
    Body() : refCount_(0) {}

    /// Aumenta o número de referências a este objeto.
    void attach() { refCount_++; }

    /// Diminui o número de referências; destrói o objeto quando chega a zero.
    void detach() {
        if (--refCount_ == 0) {
            delete this;
        }
    }

    /// Número de referências a este objeto.
    int refCount() const { return refCount_; }

    /// Destrutor virtual.
    virtual ~Body() {}

private:
    /// Cópia proibida.
    Body(const Body&);

    /// Atribuição proibida (não altera a contagem).
    Body& operator=(const Body&) { return *this; }

    int refCount_; ///< número de referências a este corpo
};

#endif

#pragma once

#include <cstddef>
#include <cassert>

namespace autoestoque {

class Body {
public:
    Body() = default;
    Body(const Body&) = delete;
    Body& operator=(const Body&) = delete;
    virtual ~Body() = default;

    void attach() noexcept { ++referencias_; }

    void detach() noexcept {
        assert(referencias_ > 0);
        if (--referencias_ == 0) {
            delete this;
        }
    }

    std::size_t refCount() const noexcept { return referencias_; }

private:
    std::size_t referencias_ = 0;
};

template <class T>
class Handle {
public:
    Handle() : Handle(new T) {}

    Handle(const Handle& outro) noexcept : Handle(outro.pImpl_) {}

    Handle& operator=(const Handle& outro) noexcept {
        T* novo = outro.pImpl_;
        novo->attach();
        pImpl_->detach();
        pImpl_ = novo;
        return *this;
    }

    virtual ~Handle() { pImpl_->detach(); }

    std::size_t numReferencias() const noexcept { return pImpl_->refCount(); }

protected:
    explicit Handle(T* corpo) noexcept : pImpl_(corpo) {
        assert(pImpl_);
        pImpl_->attach();
    }

    T* pImpl_;
};

} // namespace autoestoque

// com_ptr.h (linux_native R2/R3, 21.12.2026) - the part of Microsoft::WRL::ComPtr the DX11 host uses, for the Linux build on DXVK-native
// (wrl is Windows only). Same meaning: holds one reference; & and GetAddressOf hand out the slot (& releases first, as WRL's does).
#pragma once
#include <cstddef>
#include <utility>

namespace bspcom {
template <class T> class ComPtr;
// what &ptr gives, as in WRL: a T** (the old reference released), a void**, or the ComPtr itself (for As(&p) and the like)
template <class C> class ComPtrRef {
    C* p_;
public:
    using I = typename C::InterfaceType;
    explicit ComPtrRef(C* p) : p_(p) {}
    operator I**() { return p_->ReleaseAndGetAddressOf(); }
    operator void**() { return reinterpret_cast<void**>(p_->ReleaseAndGetAddressOf()); }
    operator C*() { return p_; }
    I* operator*() { return p_->Get(); }
    I* const* GetAddressOf() const { return p_->GetAddressOf(); }
    I** ReleaseAndGetAddressOf() { return p_->ReleaseAndGetAddressOf(); }
};
template <class T> class ComPtr {
    T* p_ = nullptr;
    template <class U> friend class ComPtr;
public:
    using InterfaceType = T;
    ComPtr() = default;
    ComPtr(std::nullptr_t) {}
    ComPtr(T* p) : p_(p) { if (p_) p_->AddRef(); }
    ComPtr(const ComPtr& o) : p_(o.p_) { if (p_) p_->AddRef(); }
    template <class U> ComPtr(const ComPtr<U>& o) : p_(o.p_) { if (p_) p_->AddRef(); }
    ComPtr(ComPtr&& o) noexcept : p_(o.p_) { o.p_ = nullptr; }
    ~ComPtr() { Reset(); }
    ComPtr& operator=(const ComPtr& o) { if (o.p_) o.p_->AddRef(); Reset(); p_ = o.p_; return *this; }
    ComPtr& operator=(ComPtr&& o) noexcept { if (this != &o) { Reset(); p_ = o.p_; o.p_ = nullptr; } return *this; }
    ComPtr& operator=(T* p) { if (p) p->AddRef(); Reset(); p_ = p; return *this; }
    ComPtr& operator=(std::nullptr_t) { Reset(); return *this; }
    T* Get() const { return p_; }
    T* operator->() const { return p_; }
    explicit operator bool() const { return p_ != nullptr; }
    ComPtrRef<ComPtr<T>> operator&() { return ComPtrRef<ComPtr<T>>(this); }
    const ComPtr* operator&() const { return this; }
    T* const* GetAddressOf() const { return &p_; }
    T** GetAddressOf() { return &p_; }
    T** ReleaseAndGetAddressOf() { Reset(); return &p_; }
    uint32_t Reset() { uint32_t n = 0; if (p_) { T* q = p_; p_ = nullptr; n = q->Release(); } return n; }
    void Attach(T* p) { Reset(); p_ = p; }
    T* Detach() { T* q = p_; p_ = nullptr; return q; }
    void Swap(ComPtr& o) { std::swap(p_, o.p_); }
    template <class U> HRESULT As(ComPtr<U>* o) const { return p_->QueryInterface(__uuidof(U), reinterpret_cast<void**>(o->ReleaseAndGetAddressOf())); }
    template <class U> HRESULT As(ComPtrRef<ComPtr<U>> o) const { return As(static_cast<ComPtr<U>*>(o)); }
    HRESULT CopyTo(T** o) const { if (p_) p_->AddRef(); *o = p_; return 0; }
    bool operator==(const ComPtr& o) const { return p_ == o.p_; }
    bool operator!=(const ComPtr& o) const { return p_ != o.p_; }
    bool operator==(std::nullptr_t) const { return p_ == nullptr; }
    bool operator!=(std::nullptr_t) const { return p_ != nullptr; }
};
}  // namespace bspcom

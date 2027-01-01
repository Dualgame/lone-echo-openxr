#pragma once

namespace NRadEngine {

template <class A, class R> class CCallback {
public:
    void *self;
    TMethod<R (CCallback::*)(A) const> fn;

protected:
    template <R (*F)(A)> R Proxy(A p) const { return F(p); }
    template <class T, R (T::*F)(A)> R Proxy(A p) const { return (((T *)self)->*F)(p); }

public:
    CCallback(void * = 0) : self(0), fn(0) {}
    R operator()(A p) const { return Valid() ? (this->*fn)(p) : R(); }
    unsigned int Valid() const { return fn != 0; }
    void *Self() const { return self; }
    template <R (*F)(A)> static CCallback Create() {
        CCallback c;
        c.self = 0;
        c.fn = &CCallback::template Proxy<F>;
        return c;
    }
    template <class T, R (T::*F)(A)> static CCallback Create(T *o) {
        CCallback c;
        c.self = o;
        c.fn = &CCallback::template Proxy<T, F>;
        return c;
    }
};

}

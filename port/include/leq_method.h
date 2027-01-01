// TMethod<R (C::*)(A...)>: a pointer to member function in 8 bytes, as in MSVC, so that every structure keeps its Lone Echo PC layout.
// AAPCS64 stores {address or vtable offset, adjustment * 2 + virtual} in 16 bytes: bits 0..47 hold the first word, bits 48..63 the second.
#pragma once
// SIZE = 24 where MSVC took the class for one of unknown inheritance (declared but not yet defined): the rest is padding.
template <class M, int SIZE = 8> struct TMethod {
    unsigned long long packed;
    struct { unsigned char b[SIZE - 8]; } pad;  // zero size for 8 (GNU extension)
    TMethod() = default;
    TMethod(M m) {
        struct { unsigned long long fn; long long adj; } raw;
        static_assert(sizeof(M) == sizeof(raw), "TMethod: pointer to member function");
        __builtin_memcpy(&raw, &m, sizeof(raw));
        if ((raw.fn >> 48) || raw.adj != (short)raw.adj) __builtin_trap();
        packed = raw.fn | (unsigned long long)raw.adj << 48;
    }
    operator M() const {
        struct { unsigned long long fn; long long adj; } raw = {packed & 0xffffffffffffull, (long long)packed >> 48};
        M m;
        __builtin_memcpy(&m, &raw, sizeof(raw));
        return m;
    }
};
// The function that a call through the pointer reaches
template <class M, int SIZE> const void *MethodAddress(const TMethod<M, SIZE> &m, const void *object) {
    const long long adj = (long long)m.packed >> 48;
    const unsigned long long fn = m.packed & 0xffffffffffffull;
    return adj & 1 ? *(const void *const *)(*(const char *const *)((const char *)object + (adj >> 1)) + fn) : (const void *)fn;
}

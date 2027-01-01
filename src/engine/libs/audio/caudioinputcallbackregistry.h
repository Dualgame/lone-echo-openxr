#pragma once

#include "engine/libs/containers/cmap.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/presence/cpresence.h"
#include "engine/libs/threading/cspinlockptr.h"
#include <stddef.h>
#ifndef RADX_PMEM
#define RADX_PMEM
struct __pmem8 { void *a; }; struct __pmem16 { void *a, *b; }; struct __pmem24 { void *a, *b, *c; };
#endif
namespace NRadEngine { class CAudioInputCallback; }
namespace NRadEngine { struct SAudioInputFormat; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine { class CSpinLock; }
namespace NRadEngine {
class CAudioInputCallback {
public:
    template <class D, class K> friend class CSimpleKey;
    void *self;
    unsigned __int64 context;
    TMethod<unsigned __int64 (CAudioInputCallback::*)(void *, unsigned __int64) const> fn;
protected:
    CAudioInputCallback();
    template <class T, unsigned __int64 (T::*F)(void *, unsigned __int64, unsigned __int64)> unsigned __int64 Proxy(void *, unsigned __int64) const;
public:
    template <class T, unsigned __int64 (T::*F)(void *, unsigned __int64, unsigned __int64)> static CAudioInputCallback Create(T *, unsigned __int64);
    unsigned __int64 operator()(void *, unsigned __int64) const;
};
}
static_assert(sizeof(::NRadEngine::CAudioInputCallback) == 24, "sizeof NRadEngine::CAudioInputCallback");
static_assert(offsetof(::NRadEngine::CAudioInputCallback, self) == 0, "offsetof NRadEngine::CAudioInputCallback::self");
static_assert(offsetof(::NRadEngine::CAudioInputCallback, context) == 8, "offsetof NRadEngine::CAudioInputCallback::context");
static_assert(offsetof(::NRadEngine::CAudioInputCallback, fn) == 16, "offsetof NRadEngine::CAudioInputCallback::fn");
namespace NRadEngine {
struct SAudioInputFormat {
public:
    enum EDataType : unsigned int { eInt = 0, eFloat = 1 };
    unsigned int samplerate;
    unsigned int bitspersample;
    ::NRadEngine::SAudioInputFormat::EDataType datatype;
    ::NRadEngine::SPad<4> pad;
};
}
static_assert(sizeof(::NRadEngine::SAudioInputFormat) == 16, "sizeof NRadEngine::SAudioInputFormat");
static_assert(offsetof(::NRadEngine::SAudioInputFormat, samplerate) == 0, "offsetof NRadEngine::SAudioInputFormat::samplerate");
static_assert(offsetof(::NRadEngine::SAudioInputFormat, bitspersample) == 4, "offsetof NRadEngine::SAudioInputFormat::bitspersample");
static_assert(offsetof(::NRadEngine::SAudioInputFormat, datatype) == 8, "offsetof NRadEngine::SAudioInputFormat::datatype");
static_assert(offsetof(::NRadEngine::SAudioInputFormat, pad) == 12, "offsetof NRadEngine::SAudioInputFormat::pad");
namespace NRadEngine {
class CAudioInputCallbackRegistry : public ::NRadEngine::CPresence {
public:
    ::NRadEngine::CSpinLockPtr lock;
    ::NRadEngine::CMap<unsigned int,::NRadEngine::CAudioInputCallback> callbacks;
    ::NRadEngine::CMap<unsigned int,::NRadEngine::SAudioInputFormat> formats;
    ::NRadEngine::CMap<unsigned int,unsigned int> ready;
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64) const;
    static const ::NRadEngine::CPresenceInit &DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
    CAudioInputCallbackRegistry(const CPresenceInit &init) : CPresence(init), lock(), callbacks(), formats(), ready() {}
    virtual ~CAudioInputCallbackRegistry() {}
    virtual void Register(unsigned int, const ::NRadEngine::CAudioInputCallback &, const ::NRadEngine::SAudioInputFormat &);
    virtual void Unregister(unsigned int);
    const ::NRadEngine::CAudioInputCallback * Callback(unsigned int) const;
    const ::NRadEngine::SAudioInputFormat * Format(unsigned int) const;
    unsigned int Ready(unsigned int) const;
    void SetReady(unsigned int);
    ::NRadEngine::CSpinLock & Lock();
};
}
static_assert(sizeof(::NRadEngine::CAudioInputCallbackRegistry) == 264, "sizeof NRadEngine::CAudioInputCallbackRegistry");
static_assert(offsetof(::NRadEngine::CAudioInputCallbackRegistry, lock) == 56, "offsetof NRadEngine::CAudioInputCallbackRegistry::lock");
static_assert(offsetof(::NRadEngine::CAudioInputCallbackRegistry, callbacks) == 72, "offsetof NRadEngine::CAudioInputCallbackRegistry::callbacks");
static_assert(offsetof(::NRadEngine::CAudioInputCallbackRegistry, formats) == 136, "offsetof NRadEngine::CAudioInputCallbackRegistry::formats");
static_assert(offsetof(::NRadEngine::CAudioInputCallbackRegistry, ready) == 200, "offsetof NRadEngine::CAudioInputCallbackRegistry::ready");
namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CAudioInputCallbackRegistry::Category_() { return RAD_SYM("CPresence"); }
}

namespace NRadEngine {
inline ::NRadEngine::CSymbol64 CAudioInputCallbackRegistry::Identity_() { return RAD_SYM("CAudioInputCallbackRegistry"); }
}
namespace NRadEngine {
inline void CAudioInputCallbackRegistry::StaticParentInfo(::NRadEngine::CSymbol64 &category, ::NRadEngine::CSymbol64 &identity, unsigned __int64 depth) { if (!depth) { category = ::NRadEngine::CPresence::Category_(); identity = ::NRadEngine::CPresence::Identity_(); } else ::NRadEngine::CPresence::StaticParentInfo(category, identity, depth - 1); }
}

inline ::NRadEngine::CSpinLock &NRadEngine::CAudioInputCallbackRegistry::Lock() { return *lock; }

namespace NRadEngine {
inline CAudioInputCallback::CAudioInputCallback() {}
inline unsigned __int64 CAudioInputCallback::operator()(void *buffer, unsigned __int64 frames) const { return (this->*fn)(buffer, frames); }
template <class T, unsigned __int64 (T::*F)(void *, unsigned __int64, unsigned __int64)>
inline unsigned __int64 CAudioInputCallback::Proxy(void *buf, unsigned __int64 size) const { return (((T *)self)->*F)(buf, size, context); }
template <class T, unsigned __int64 (T::*F)(void *, unsigned __int64, unsigned __int64)>
inline CAudioInputCallback CAudioInputCallback::Create(T *self, unsigned __int64 context) {
    CAudioInputCallback c;
    c.self = self;
    c.context = context;
    c.fn = &CAudioInputCallback::template Proxy<T, F>;
    return c;
}
}

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
inline unsigned int CAudioInputCallbackRegistry::IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
}

namespace NRadEngine {
inline void CAudioInputCallbackRegistry::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}

#include "engine/libs/essentials/csymbol64.h"
inline unsigned int NRadEngine::CAudioInputCallbackRegistry::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CAudioInputCallbackRegistry::Category_() && a1 == ::NRadEngine::CAudioInputCallbackRegistry::Identity_()) return 1; return ::NRadEngine::CPresence::StaticIsA(a0, a1); }

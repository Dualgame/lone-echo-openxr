#pragma once

#include "engine/libs/audio/caudioinputcallbackregistry.h"
class AkAudioBuffer;
struct AkAudioFormat;
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceInit; }
namespace NRadEngine {
class CWwiseAudioInputCallbackRegistry : public ::NRadEngine::CAudioInputCallbackRegistry {
public:
protected:
    static void AkExecCallback(unsigned RAD_LONG, ::AkAudioBuffer *);
    static void AkGetFormatCallback(unsigned RAD_LONG, ::AkAudioFormat &);
public:
    static ::NRadEngine::CSymbol64 Category_();
    static ::NRadEngine::CSymbol64 Identity_();
    static unsigned int StaticIsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    virtual unsigned int IsA(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    static void StaticParentInfo(::NRadEngine::CSymbol64 &, ::NRadEngine::CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(CSymbol64 &a0, CSymbol64 &a1, unsigned __int64 a2) const { StaticParentInfo(a0, a1, a2); }
    static const ::NRadEngine::CPresenceInit &DefaultInit() { static ::NRadEngine::CPresenceInit init(Category_(), Identity_()); return init; }
    CWwiseAudioInputCallbackRegistry(const ::NRadEngine::CPresenceInit &);
    virtual ~CWwiseAudioInputCallbackRegistry();
};
}
static_assert(sizeof(::NRadEngine::CWwiseAudioInputCallbackRegistry) == 264, "sizeof NRadEngine::CWwiseAudioInputCallbackRegistry");
namespace NRadEngine {
inline void CWwiseAudioInputCallbackRegistry::StaticParentInfo(::NRadEngine::CSymbol64 &category, ::NRadEngine::CSymbol64 &identity, unsigned __int64 depth) { if (!depth) { category = ::NRadEngine::CAudioInputCallbackRegistry::Category_(); identity = ::NRadEngine::CAudioInputCallbackRegistry::Identity_(); } else ::NRadEngine::CAudioInputCallbackRegistry::StaticParentInfo(category, identity, depth - 1); }
}

namespace NRadEngine {
inline CWwiseAudioInputCallbackRegistry::~CWwiseAudioInputCallbackRegistry() {}
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CWwiseAudioInputCallbackRegistry::Category_() { return ::NRadEngine::CAudioInputCallbackRegistry::Category_(); }
inline ::NRadEngine::CSymbol64 NRadEngine::CWwiseAudioInputCallbackRegistry::Identity_() { return RAD_SYM("CWwiseAudioInputCallbackRegistry"); }
inline unsigned int NRadEngine::CWwiseAudioInputCallbackRegistry::StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CWwiseAudioInputCallbackRegistry::Category_() && a1 == ::NRadEngine::CWwiseAudioInputCallbackRegistry::Identity_()) return 1; return ::NRadEngine::CAudioInputCallbackRegistry::StaticIsA(a0, a1); }

namespace NRadEngine {
inline unsigned int CWwiseAudioInputCallbackRegistry::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
}

#pragma once

#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/gstypes_win7.h"
#include "engine/libs/numerics/c2vector.h"
#include <stddef.h>
namespace NRadEngine { struct SGRasterizerStateDesc; }
namespace NRadEngine { struct SGThreadContext; }
namespace NRadEngine { struct SGRasterizerState; }
namespace NRadEngine {
struct SGRasterizerStateDesc {
public:
    enum ECullMode : int { eCW = 0, eCCW = 1, eCullNone = 2, kNumCullMode = 3 };
    ::NRadEngine::SGRasterizerStateDesc::ECullMode cullmode;
    unsigned int wireframe;
    int depthbias;
    unsigned int enablezclip;
    unsigned int programmablesampling;
    unsigned int interleavedsampling;
    unsigned int numsamples;
    ::NRadEngine::C2Vector samplepositions[16];
    SGRasterizerStateDesc(ECullMode cull = eCW, unsigned int wire = 0, int bias = 0, unsigned int zclip = 0)
        : cullmode(cull), wireframe(wire), depthbias(bias), enablezclip(zclip), programmablesampling(0), interleavedsampling(0), numsamples(1)
    {
        for (unsigned __int64 i = 0; i < 16; i++)
            samplepositions[i] = C2Vector(0.5f, 0.5f);
    }
};
}
static_assert(sizeof(::NRadEngine::SGRasterizerStateDesc) == 156, "sizeof NRadEngine::SGRasterizerStateDesc");
static_assert(offsetof(::NRadEngine::SGRasterizerStateDesc, cullmode) == 0, "offsetof NRadEngine::SGRasterizerStateDesc::cullmode");
static_assert(offsetof(::NRadEngine::SGRasterizerStateDesc, wireframe) == 4, "offsetof NRadEngine::SGRasterizerStateDesc::wireframe");
static_assert(offsetof(::NRadEngine::SGRasterizerStateDesc, depthbias) == 8, "offsetof NRadEngine::SGRasterizerStateDesc::depthbias");
static_assert(offsetof(::NRadEngine::SGRasterizerStateDesc, enablezclip) == 12, "offsetof NRadEngine::SGRasterizerStateDesc::enablezclip");
static_assert(offsetof(::NRadEngine::SGRasterizerStateDesc, programmablesampling) == 16, "offsetof NRadEngine::SGRasterizerStateDesc::programmablesampling");
static_assert(offsetof(::NRadEngine::SGRasterizerStateDesc, interleavedsampling) == 20, "offsetof NRadEngine::SGRasterizerStateDesc::interleavedsampling");
static_assert(offsetof(::NRadEngine::SGRasterizerStateDesc, numsamples) == 24, "offsetof NRadEngine::SGRasterizerStateDesc::numsamples");
static_assert(offsetof(::NRadEngine::SGRasterizerStateDesc, samplepositions) == 28, "offsetof NRadEngine::SGRasterizerStateDesc::samplepositions");
namespace NRadEngine {
class CGRasterizerState {
public:
    ::NRadEngine::SGRasterizerState rsstate;
    ::NRadEngine::SGRasterizerStateDesc statedesc;
    ::NRadEngine::SPad<4> pad_;
    CGRasterizerState() : pad_(0) {}
    ~CGRasterizerState();
    void Initialize(const ::NRadEngine::SGRasterizerStateDesc &);
    void Shutdown();
    void Apply(::NRadEngine::SGThreadContext &) const;
    const ::NRadEngine::SGRasterizerState & State() const;
    const ::NRadEngine::SGRasterizerStateDesc & StateDesc() const;
#ifndef LEQ_ANDROID  // the Vulkan twins (leq_backend.h)
    void Initialize_Vk(const ::NRadEngine::SGRasterizerStateDesc &);
    void Shutdown_Vk();
    void Apply_Vk(::NRadEngine::SGThreadContext &) const;
#endif
};
}
static_assert(sizeof(::NRadEngine::CGRasterizerState) == 168, "sizeof NRadEngine::CGRasterizerState");
static_assert(offsetof(::NRadEngine::CGRasterizerState, rsstate) == 0, "offsetof NRadEngine::CGRasterizerState::rsstate");
static_assert(offsetof(::NRadEngine::CGRasterizerState, statedesc) == 8, "offsetof NRadEngine::CGRasterizerState::statedesc");
static_assert(offsetof(::NRadEngine::CGRasterizerState, pad_) == 164, "offsetof NRadEngine::CGRasterizerState::pad_");

namespace NRadEngine {
inline CGRasterizerState::~CGRasterizerState() {}
}
namespace NRadEngine {
}

namespace NRadEngine {
}

#pragma once

#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/gstypes_win7.h"
#include <stddef.h>
namespace NRadEngine { struct SGDepthStencilStateDesc; }
namespace NRadEngine { struct SGThreadContext; }
namespace NRadEngine { struct SGDepthStencilState; }
namespace NRadEngine {
struct SGStencilStateDesc {
public:
    enum EStencilOp : int { eKeep = 0, eZero = 1, eReplace = 2, eIncrementClamp = 3, eDecrementClamp = 4, eIncrementWrap = 5, eDecrementWrap = 6, eInvert = 7, kNumStencilOp = 8 };
    enum EStencilFunc : int { eNever = 0, eLess = 1, eEqual = 2, eLessEqual = 3, eGreater = 4, eNotEqual = 5, eGreaterEqual = 6, eAlways = 7, kNumTestFunc = 8 };
    ::NRadEngine::SGStencilStateDesc::EStencilOp failop;
    ::NRadEngine::SGStencilStateDesc::EStencilOp depthfailop;
    ::NRadEngine::SGStencilStateDesc::EStencilOp passop;
    ::NRadEngine::SGStencilStateDesc::EStencilFunc func;
    SGStencilStateDesc();
};
}
static_assert(sizeof(::NRadEngine::SGStencilStateDesc) == 16, "sizeof NRadEngine::SGStencilStateDesc");
static_assert(offsetof(::NRadEngine::SGStencilStateDesc, failop) == 0, "offsetof NRadEngine::SGStencilStateDesc::failop");
static_assert(offsetof(::NRadEngine::SGStencilStateDesc, depthfailop) == 4, "offsetof NRadEngine::SGStencilStateDesc::depthfailop");
static_assert(offsetof(::NRadEngine::SGStencilStateDesc, passop) == 8, "offsetof NRadEngine::SGStencilStateDesc::passop");
static_assert(offsetof(::NRadEngine::SGStencilStateDesc, func) == 12, "offsetof NRadEngine::SGStencilStateDesc::func");
namespace NRadEngine {
struct SGDepthStencilStateDesc {
public:
    enum EDepthFunc : int { eNever = 0, eLess = 1, eEqual = 2, eLessEqual = 3, eGreater = 4, eNotEqual = 5, eGreaterEqual = 6, eAlways = 7, kNumTestFunc = 8 };
    enum EStencilMode : int { eStencilOff = 0, eStencilOneSided = 1, eStencilTwoSided = 2, kNumStencilMode = 3 };
    unsigned int depthtest;
    unsigned int depthwrite;
    ::NRadEngine::SGDepthStencilStateDesc::EDepthFunc depthtestfunc;
    ::NRadEngine::SGDepthStencilStateDesc::EStencilMode stencilmode;
    ::NRadEngine::SGStencilStateDesc frontstencilstate;
    ::NRadEngine::SGStencilStateDesc backstencilstate;
    unsigned char readmask;
    unsigned char writemask;
    unsigned char stencilref;
    ::NRadEngine::SPad<1> padding;
    SGDepthStencilStateDesc();
};
}
static_assert(sizeof(::NRadEngine::SGDepthStencilStateDesc) == 52, "sizeof NRadEngine::SGDepthStencilStateDesc");
static_assert(offsetof(::NRadEngine::SGDepthStencilStateDesc, depthtest) == 0, "offsetof NRadEngine::SGDepthStencilStateDesc::depthtest");
static_assert(offsetof(::NRadEngine::SGDepthStencilStateDesc, depthwrite) == 4, "offsetof NRadEngine::SGDepthStencilStateDesc::depthwrite");
static_assert(offsetof(::NRadEngine::SGDepthStencilStateDesc, depthtestfunc) == 8, "offsetof NRadEngine::SGDepthStencilStateDesc::depthtestfunc");
static_assert(offsetof(::NRadEngine::SGDepthStencilStateDesc, stencilmode) == 12, "offsetof NRadEngine::SGDepthStencilStateDesc::stencilmode");
static_assert(offsetof(::NRadEngine::SGDepthStencilStateDesc, frontstencilstate) == 16, "offsetof NRadEngine::SGDepthStencilStateDesc::frontstencilstate");
static_assert(offsetof(::NRadEngine::SGDepthStencilStateDesc, backstencilstate) == 32, "offsetof NRadEngine::SGDepthStencilStateDesc::backstencilstate");
static_assert(offsetof(::NRadEngine::SGDepthStencilStateDesc, readmask) == 48, "offsetof NRadEngine::SGDepthStencilStateDesc::readmask");
static_assert(offsetof(::NRadEngine::SGDepthStencilStateDesc, writemask) == 49, "offsetof NRadEngine::SGDepthStencilStateDesc::writemask");
static_assert(offsetof(::NRadEngine::SGDepthStencilStateDesc, stencilref) == 50, "offsetof NRadEngine::SGDepthStencilStateDesc::stencilref");
static_assert(offsetof(::NRadEngine::SGDepthStencilStateDesc, padding) == 51, "offsetof NRadEngine::SGDepthStencilStateDesc::padding");
namespace NRadEngine {
class CGDepthStencilState {
public:
    ::NRadEngine::SGDepthStencilState dsstate;
    ::NRadEngine::SGDepthStencilStateDesc statedesc;
    ::NRadEngine::SPad<4> padding;
    CGDepthStencilState();
    ~CGDepthStencilState();
    void Initialize(const ::NRadEngine::SGDepthStencilStateDesc &);
    void Shutdown();
    void Apply(::NRadEngine::SGThreadContext &) const;
    const ::NRadEngine::SGDepthStencilState & State() const;
    const ::NRadEngine::SGDepthStencilStateDesc & StateDesc() const;
#ifndef LEQ_ANDROID  // the Vulkan twins (leq_backend.h)
    void Initialize_Vk(const ::NRadEngine::SGDepthStencilStateDesc &);
    void Shutdown_Vk();
    void Apply_Vk(::NRadEngine::SGThreadContext &) const;
#endif
};
}
static_assert(sizeof(::NRadEngine::CGDepthStencilState) == 72, "sizeof NRadEngine::CGDepthStencilState");
static_assert(offsetof(::NRadEngine::CGDepthStencilState, dsstate) == 0, "offsetof NRadEngine::CGDepthStencilState::dsstate");
static_assert(offsetof(::NRadEngine::CGDepthStencilState, statedesc) == 16, "offsetof NRadEngine::CGDepthStencilState::statedesc");
static_assert(offsetof(::NRadEngine::CGDepthStencilState, padding) == 68, "offsetof NRadEngine::CGDepthStencilState::padding");

namespace NRadEngine {
inline SGOpaqueBase<ID3D11DepthStencilState>::SGOpaqueBase() : data(0) {}
inline SGStencilStateDesc::SGStencilStateDesc() : failop(eKeep), depthfailop(eKeep), passop(eReplace), func(eAlways) {}
inline SGDepthStencilStateDesc::SGDepthStencilStateDesc()
    : depthtest(1), depthwrite(1), depthtestfunc(eLess), stencilmode(eStencilOff), readmask(0xff), writemask(0xff), stencilref(0) {}
inline CGDepthStencilState::CGDepthStencilState() {}
inline CGDepthStencilState::~CGDepthStencilState() {}
}

inline const ::NRadEngine::SGDepthStencilStateDesc & NRadEngine::CGDepthStencilState::StateDesc() const { return statedesc; }

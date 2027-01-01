#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/csimplepool.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/gs/cgbuffer.h"
#include "engine/libs/gs/cgdynamicinstanceinstance.h"
#include "engine/libs/gs/cgdyninstancerenderer.h"
#include "engine/libs/gs/cgrenderuniformscontext.h"
#include "engine/libs/gs/cgstandaloneshader.h"
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"
#include "engine/libs/gs/gstypes_win7.h"
#include "engine/libs/multicore/ctaskkernel.h"
#include "engine/libs/numerics/c44matrix.h"
#include "engine/libs/numerics/cbox.h"
#include "engine/libs/numerics/csphere.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/threading/cspinlockptr.h"
#include <stddef.h>
namespace NRadEngine { class CSphere; }
namespace NRadEngine { struct SActorVisResult; }
namespace NRadEngine { struct SGThreadContext; }
namespace NRadEngine { class C44Matrix; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { class COBB; }
namespace NRadEngine { struct SCullContext; }
namespace NRadEngine { class CGLightInstance; }
namespace NRadEngine { class CGRenderer; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CBox; }
namespace NRadEngine { struct SRenderContext; }
namespace NRadEngine { class CGMesh; }
namespace NRadEngine {
class CGDynInstanceManager {
public:
    struct SDrawCallData;
    struct SInstSlot;
    struct SInternalData;
    struct SHandle;
    struct SInstanceData;
    ::NRadEngine::CSpinLockPtr lock;
    ::NRadEngine::TTaskGroup taskgroup;
    ::NRadEngine::CSimpleMap<unsigned __int64,::NRadEngine::CGDynInstanceManager::SInstSlot*> instances;
    ::NRadEngine::CSimpleTable<::NRadEngine::CSphere> insttypebspheres;
    ::NRadEngine::CSimpleTable<::NRadEngine::CSphere> bspherescpu;
    ::NRadEngine::CSimpleTable<::NRadEngine::SActorVisResult> visresults;
    ::NRadEngine::CSimpleTable<::NRadEngine::CSimpleTable<::NRadEngine::CFlagsT<unsigned int,1> > > cullingstrs;
    ::NRadEngine::CSimpleTable<::NRadEngine::CGDynInstanceManager::SDrawCallData> drawcalldatacpu;
    ::NRadEngine::CGDynInstanceRenderer renderer;
    ::NRadEngine::CGBuffer instdatabuff;
    ::NRadEngine::CGBuffer prevxformbuff;
    ::NRadEngine::CGBuffer bspherebuff;
    ::NRadEngine::CGBuffer visidxbuff;
    ::NRadEngine::CGBuffer lodtierdatabuff;
    ::NRadEngine::CGBuffer lodtieridxbuff;
    ::NRadEngine::CGBuffer gibuff;
    ::NRadEngine::CGBuffer instcountbuff;
    ::NRadEngine::CGBuffer tempvisidxbuff;
    ::NRadEngine::CGBuffer tempdepthbuff[2];
    ::NRadEngine::CGBuffer drawcalldatabuff;
    ::NRadEngine::CGBuffer regionbuff;
    ::NRadEngine::CGBuffer viscbuff;
    ::NRadEngine::CGBuffer gicbuff;
    ::NRadEngine::CGBuffer sortcbuff;
    ::NRadEngine::CGBuffer drawargcbuff;
    ::NRadEngine::SGIndirectArgs drawargsbuff;
    ::NRadEngine::SGBufferOutput drawargsout;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGComputeShader> shaders[8];
    unsigned int maxtotalinstances;
    unsigned int maxmeshes;
    unsigned int maxregions;
    unsigned int currnumregions;
    unsigned int logdelay;
    unsigned int dirtyflag;
    ::NRadEngine::C44Matrix savedvp[4];
private:
    int UnloadSlot(unsigned __int64);
    void WriteInstanceData(unsigned int, unsigned int, unsigned int, unsigned int *, unsigned int *, ::NRadEngine::CSphere *);
    void CalcInstanceGI(::NRadEngine::SGThreadContext &);
    void CullInstances(::NRadEngine::SGThreadContext &, unsigned int, const unsigned int * const, const ::NRadEngine::C44Matrix * const);
#ifdef LEQ_ANDROID
    void ChooseLevels();
#endif
    void UpdateDrawArgs(::NRadEngine::SGThreadContext &);
    unsigned int CalcMaxSortPasses() const;
    void SortFirstPass(::NRadEngine::SGThreadContext &, unsigned int);
    void SortIteration(::NRadEngine::SGThreadContext &, unsigned int, unsigned int);
public:
    CGDynInstanceManager() : lock(nullptr), maxtotalinstances(0), maxmeshes(0), maxregions(0), currnumregions(0), logdelay(0), dirtyflag(1)
    {
    }
    ~CGDynInstanceManager()
    {
        RAD_ASSERT(maxtotalinstances == 0);
    }
    int Initialize(unsigned int, unsigned int, unsigned int, unsigned int, ::NRadEngine::CAllocator &);
    int Shutdown();
    void UpdateInstanceBuffer();
    void ComputeInstanceVisibility(::NRadEngine::SGThreadContext &, unsigned int, const unsigned int * const, const ::NRadEngine::C44Matrix * const);
    void PrepareRenderData();
    void ComputeBoundingSpheres(unsigned __int64);
    void QueryVisibility(unsigned __int64, unsigned __int64);
    void SetVisibleRegions(const unsigned short *, const ::NRadEngine::COBB *, const unsigned short *, unsigned int, unsigned int);
    void CullInstanceTypes(const ::NRadEngine::SCullContext &);
    void CullInstanceTypesShadow(const ::NRadEngine::CGLightInstance &);
    void CullInstanceTypesCascade(const ::NRadEngine::CGLightInstance &, unsigned __int64, unsigned __int64);
    void ApplyReflectionProbes(unsigned __int64);
    void AddRenderUniformsContext(::NRadEngine::CGRenderer &) const;
    void AddTextureStreamingSamples(const ::NRadEngine::SCullContext &, unsigned __int64) const;
    int LoadInstanceSlot(::NRadEngine::CSymbol64, unsigned int, ::NRadEngine::CAllocator &);
    int LoadInstanceSlot(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned int, ::NRadEngine::CAllocator &);
    int UnloadInstanceSlot(::NRadEngine::CSymbol64);
    int UnloadInstanceSlot(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    int UnloadAllInstanceSlots();
    ::NRadEngine::CGDynInstanceManager::SHandle AllocInstance(::NRadEngine::CSymbol64);
    ::NRadEngine::CGDynInstanceManager::SHandle AllocInstance(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    unsigned __int64 FreeInstance(const ::NRadEngine::CGDynInstanceManager::SHandle &);
    ::NRadEngine::CBox LocalAABB(const ::NRadEngine::CGDynInstanceManager::SHandle &) const;
    ::NRadEngine::CBox LocalAABB(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    void UpdateInstance(const ::NRadEngine::CGDynInstanceManager::SHandle &, const ::NRadEngine::CGDynInstanceManager::SInstanceData &);
    void SetTeleported(const ::NRadEngine::CGDynInstanceManager::SHandle &);
    void SetInstanceSlotViewportMask(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned int);
    void SetInstanceSlotViewportMask(::NRadEngine::CSymbol64, unsigned int);
    void Render(const ::NRadEngine::SRenderContext &) const;
    void RenderShadows(const ::NRadEngine::SRenderContext &, const ::NRadEngine::CGLightInstance &) const;
    void RenderCascadeShadows(const ::NRadEngine::SRenderContext &) const;
    unsigned __int64 NumInstanceSlots() const;
    unsigned int HasInstanceSlot(::NRadEngine::CSymbol64) const;
    unsigned int HasInstanceSlot(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64) const;
    const ::NRadEngine::CGDynInstanceManager::SInstanceData & GetInstance(const ::NRadEngine::CGDynInstanceManager::SHandle &) const;
    friend struct SGWriteDynInsDataTask;
};
}
static_assert(sizeof(::NRadEngine::CGDynInstanceManager) == 1856, "sizeof NRadEngine::CGDynInstanceManager");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager, lock) == 0, "offsetof NRadEngine::CGDynInstanceManager::lock");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager, taskgroup) == 16, "offsetof NRadEngine::CGDynInstanceManager::taskgroup");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager, instances) == 24, "offsetof NRadEngine::CGDynInstanceManager::instances");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager, insttypebspheres) == 64, "offsetof NRadEngine::CGDynInstanceManager::insttypebspheres");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager, bspherescpu) == 96, "offsetof NRadEngine::CGDynInstanceManager::bspherescpu");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager, visresults) == 128, "offsetof NRadEngine::CGDynInstanceManager::visresults");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager, cullingstrs) == 160, "offsetof NRadEngine::CGDynInstanceManager::cullingstrs");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager, drawcalldatacpu) == 192, "offsetof NRadEngine::CGDynInstanceManager::drawcalldatacpu");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager, renderer) == 224, "offsetof NRadEngine::CGDynInstanceManager::renderer");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager, instdatabuff) == 488, "offsetof NRadEngine::CGDynInstanceManager::instdatabuff");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager, prevxformbuff) == 536, "offsetof NRadEngine::CGDynInstanceManager::prevxformbuff");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager, bspherebuff) == 584, "offsetof NRadEngine::CGDynInstanceManager::bspherebuff");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager, visidxbuff) == 632, "offsetof NRadEngine::CGDynInstanceManager::visidxbuff");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager, lodtierdatabuff) == 680, "offsetof NRadEngine::CGDynInstanceManager::lodtierdatabuff");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager, lodtieridxbuff) == 728, "offsetof NRadEngine::CGDynInstanceManager::lodtieridxbuff");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager, gibuff) == 776, "offsetof NRadEngine::CGDynInstanceManager::gibuff");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager, instcountbuff) == 824, "offsetof NRadEngine::CGDynInstanceManager::instcountbuff");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager, tempvisidxbuff) == 872, "offsetof NRadEngine::CGDynInstanceManager::tempvisidxbuff");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager, tempdepthbuff) == 920, "offsetof NRadEngine::CGDynInstanceManager::tempdepthbuff");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager, drawcalldatabuff) == 1016, "offsetof NRadEngine::CGDynInstanceManager::drawcalldatabuff");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager, regionbuff) == 1064, "offsetof NRadEngine::CGDynInstanceManager::regionbuff");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager, viscbuff) == 1112, "offsetof NRadEngine::CGDynInstanceManager::viscbuff");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager, gicbuff) == 1160, "offsetof NRadEngine::CGDynInstanceManager::gicbuff");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager, sortcbuff) == 1208, "offsetof NRadEngine::CGDynInstanceManager::sortcbuff");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager, drawargcbuff) == 1256, "offsetof NRadEngine::CGDynInstanceManager::drawargcbuff");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager, drawargsbuff) == 1304, "offsetof NRadEngine::CGDynInstanceManager::drawargsbuff");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager, drawargsout) == 1312, "offsetof NRadEngine::CGDynInstanceManager::drawargsout");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager, shaders) == 1320, "offsetof NRadEngine::CGDynInstanceManager::shaders");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager, maxtotalinstances) == 1576, "offsetof NRadEngine::CGDynInstanceManager::maxtotalinstances");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager, maxmeshes) == 1580, "offsetof NRadEngine::CGDynInstanceManager::maxmeshes");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager, maxregions) == 1584, "offsetof NRadEngine::CGDynInstanceManager::maxregions");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager, currnumregions) == 1588, "offsetof NRadEngine::CGDynInstanceManager::currnumregions");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager, logdelay) == 1592, "offsetof NRadEngine::CGDynInstanceManager::logdelay");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager, dirtyflag) == 1596, "offsetof NRadEngine::CGDynInstanceManager::dirtyflag");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager, savedvp) == 1600, "offsetof NRadEngine::CGDynInstanceManager::savedvp");
struct NRadEngine::CGDynInstanceManager::SInstanceData {
public:
    ::NRadEngine::CTransfQS transform;
    ::NRadEngine::CColor4f color = ::NRadEngine::CColor4f(1.0f, 1.0f, 1.0f, 1.0f);
};
static_assert(sizeof(::NRadEngine::CGDynInstanceManager::SInstanceData) == 64, "sizeof NRadEngine::CGDynInstanceManager::SInstanceData");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager::SInstanceData, transform) == 0, "offsetof NRadEngine::CGDynInstanceManager::SInstanceData::transform");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager::SInstanceData, color) == 48, "offsetof NRadEngine::CGDynInstanceManager::SInstanceData::color");
struct NRadEngine::CGDynInstanceManager::SHandle {
public:
    unsigned __int64 slotkey;
    unsigned __int64 instidx;
    SHandle();
    SHandle(unsigned __int64, unsigned __int64);
    unsigned int Valid() const;
    void Invalidate();
};
static_assert(sizeof(::NRadEngine::CGDynInstanceManager::SHandle) == 16, "sizeof NRadEngine::CGDynInstanceManager::SHandle");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager::SHandle, slotkey) == 0, "offsetof NRadEngine::CGDynInstanceManager::SHandle::slotkey");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager::SHandle, instidx) == 8, "offsetof NRadEngine::CGDynInstanceManager::SHandle::instidx");
struct NRadEngine::CGDynInstanceManager::SInternalData {
public:
    ::NRadEngine::CTransfQS prevtransform;
    unsigned int probeidx = 0xffffffff;
    unsigned int teleported = 1;
};
static_assert(sizeof(::NRadEngine::CGDynInstanceManager::SInternalData) == 56, "sizeof NRadEngine::CGDynInstanceManager::SInternalData");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager::SInternalData, prevtransform) == 0, "offsetof NRadEngine::CGDynInstanceManager::SInternalData::prevtransform");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager::SInternalData, probeidx) == 48, "offsetof NRadEngine::CGDynInstanceManager::SInternalData::probeidx");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager::SInternalData, teleported) == 52, "offsetof NRadEngine::CGDynInstanceManager::SInternalData::teleported");
struct NRadEngine::CGDynInstanceManager::SInstSlot {
public:
    ::NRadEngine::CAllocator *alloc = nullptr;
    ::NRadEngine::CGDynamicInstanceInstance resource;
    ::NRadEngine::CSimplePool<::NRadEngine::CGDynInstanceManager::SInstanceData,unsigned __int64> instdata;
    ::NRadEngine::CSimpleTable<::NRadEngine::CGDynInstanceManager::SInternalData> internaldata;
    ::NRadEngine::CSimpleTable<unsigned int> usedindices;
    ::NRadEngine::CSimpleTable<::NRadEngine::CGMesh> meshes;
    ::NRadEngine::CGRenderUniformsContext ructxt;
    ::NRadEngine::CBox meshaabb;
    ::NRadEngine::CSphere meshbsphere;
    unsigned int transparent = 0;
    unsigned int vpmask = 0xffffffff;
    unsigned int instoffset = 0;
    unsigned int firstrendererslot = 0xffffffff;
};
static_assert(sizeof(::NRadEngine::CGDynInstanceManager::SInstSlot) == 824, "sizeof NRadEngine::CGDynInstanceManager::SInstSlot");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager::SInstSlot, alloc) == 0, "offsetof NRadEngine::CGDynInstanceManager::SInstSlot::alloc");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager::SInstSlot, resource) == 8, "offsetof NRadEngine::CGDynInstanceManager::SInstSlot::resource");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager::SInstSlot, instdata) == 296, "offsetof NRadEngine::CGDynInstanceManager::SInstSlot::instdata");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager::SInstSlot, internaldata) == 416, "offsetof NRadEngine::CGDynInstanceManager::SInstSlot::internaldata");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager::SInstSlot, usedindices) == 448, "offsetof NRadEngine::CGDynInstanceManager::SInstSlot::usedindices");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager::SInstSlot, meshes) == 480, "offsetof NRadEngine::CGDynInstanceManager::SInstSlot::meshes");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager::SInstSlot, ructxt) == 512, "offsetof NRadEngine::CGDynInstanceManager::SInstSlot::ructxt");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager::SInstSlot, meshaabb) == 768, "offsetof NRadEngine::CGDynInstanceManager::SInstSlot::meshaabb");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager::SInstSlot, meshbsphere) == 792, "offsetof NRadEngine::CGDynInstanceManager::SInstSlot::meshbsphere");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager::SInstSlot, transparent) == 808, "offsetof NRadEngine::CGDynInstanceManager::SInstSlot::transparent");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager::SInstSlot, vpmask) == 812, "offsetof NRadEngine::CGDynInstanceManager::SInstSlot::vpmask");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager::SInstSlot, instoffset) == 816, "offsetof NRadEngine::CGDynInstanceManager::SInstSlot::instoffset");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager::SInstSlot, firstrendererslot) == 820, "offsetof NRadEngine::CGDynInstanceManager::SInstSlot::firstrendererslot");
struct NRadEngine::CGDynInstanceManager::SDrawCallData {
public:
    unsigned int lookupidx;
    unsigned int startindex;
    unsigned int numindices;
};
static_assert(sizeof(::NRadEngine::CGDynInstanceManager::SDrawCallData) == 12, "sizeof NRadEngine::CGDynInstanceManager::SDrawCallData");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager::SDrawCallData, lookupidx) == 0, "offsetof NRadEngine::CGDynInstanceManager::SDrawCallData::lookupidx");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager::SDrawCallData, startindex) == 4, "offsetof NRadEngine::CGDynInstanceManager::SDrawCallData::startindex");
static_assert(offsetof(::NRadEngine::CGDynInstanceManager::SDrawCallData, numindices) == 8, "offsetof NRadEngine::CGDynInstanceManager::SDrawCallData::numindices");

namespace NRadEngine {
inline CGDynInstanceManager::SHandle::SHandle(unsigned __int64 slotkey_, unsigned __int64 instidx_) : slotkey(slotkey_), instidx(instidx_) {}
inline unsigned int CGDynInstanceManager::SHandle::Valid() const { return instidx != 0xffffffffffffffff; }
inline void CGDynInstanceManager::SHandle::Invalidate() { *this = SHandle(); }
}

#include "engine/libs/gs/cgvisibility.h"
#include "engine/libs/gs/cgstaticinstanceresource.h"
namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CGDynInstanceManager::SHandle::SHandle() : slotkey(0xffffffffffffffff), instidx(0xffffffffffffffff) {}

inline unsigned __int64 NRadEngine::CGDynInstanceManager::NumInstanceSlots() const { return instances.Used(); }

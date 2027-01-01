#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "nodes/clevel.h"
#include "nodes/cmodel.h"
#include "nodes/cphysicsnode.h"
#include "numerics/ctransf.h"
#include "essentials/cmemorycontext.h"
#include "presence/cpresencetagged.h"
#include <new>
#include "gs/cgscene.h"
#include "gs/cgsceneresource.h"
#include "gs/cgmaterialfx.h"
#include "simulation/cbvhtree.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/nodes/cphysicsfeature.h"
#include "scene/ccanvas.h"
#include "gs/cgfseffectsresource.h"
#include "gs/data/cgfullscreeneffectsettings.h"
#include "essentials/cglobal.h"
#include "engine/libs/nodes/canimationfeature.h"
#include "engine/libs/nodes/cattachmentfeature.h"
#include "engine/libs/threading/cthreadselect.h"

namespace NRadEngine {
int LoadObjectInternal(SModelEntry &entry, CSymbol64 name, const CModelLoadOptions &options_, CLevel *level, const SGActorData *actordata, CNode3D *root3d, unsigned int usephysics, CArchive *archive) {
    CModelLoadOptions options = options_;
    options.SetAsyncLoadScene(0);
    if (!usephysics) options.SetHasPhysics(0);
    const CSymbol64 levelname = level ? level->AssetID() : kEmptySymbol;
    entry.physics = nullptr;
    if (options.HasPhysics() && usephysics) {
        entry.physics = new (CMemoryContext::Current().Alloc(sizeof(CPhysicsNode))) CPhysicsNode(CPhysicsNode::DefaultInit());
        CNode *parent = level ? level : root3d;
        entry.physics->LinkToParent(parent);
        entry.physics->SetCurrentLevel(levelname);
    }
    entry.model = new (CMemoryContext::Current().Alloc(sizeof(CModel))) CModel(0, CModel::DefaultInit());
    CNode *parent = entry.physics ? entry.physics : root3d;
    entry.model->LinkToParent(parent);
    entry.model->SetCurrentLevel(levelname);
    entry.animtrees = nullptr;
    if (actordata) {
        CNode3D *transformnode = entry.physics;
        if (!transformnode) transformnode = entry.model;
        transformnode->SetS(actordata->transform.S());
        transformnode->SetQ(actordata->transform.R());
        transformnode->SetT(actordata->transform.T());
        entry.model->Scene().SetActorVisBoxIndex(actordata->visboxidx);
        entry.model->SetEnableAOVolumes(actordata->flags.True(1));
    }
    {
        CArchive *currarchive = archive ? archive : CThreadSelect<CArchive, 1>::Instance();
        CArchiveSelect as_(currarchive);
        RAD_RETURN_ON_ERROR(entry.model->Load(name, options));
    }
    if (entry.model->Animation()) entry.model->Animation()->SetManualUpdate(1);
    if (entry.model->Physics()) entry.model->Physics()->SetManualUpdate(1);
    if (entry.model->Attachments()) entry.model->Attachments()->SetManualUpdate(1);
    return 0;
}
}

namespace NRadEngine {
int UnloadObject(SModelEntry &entry)
{
    entry.model->LinkToParent(0);
    RAD_CHECK(entry.model->Unload());
    RAD_DELETE(entry.model);
    if (entry.physics) {
        entry.physics->LinkToParent(0);
        RAD_DELETE(entry.physics);
    }
    if (entry.animtrees)
        RAD_DELETE(entry.animtrees);
    return 0;
}
}

namespace NRadEngine {
SUpdateIdx CLevel::AddToUpdateList() { return UpdateLists().AddNode(this); }
}

namespace NRadEngine {
CLevel::CLevel(const CPresenceTaggedInit &init)
    : CPhysicsNode(init)
    , soundvolumes(CMemParmsT<unsigned __int64>(0, 32))
    , soundportals(CMemParmsT<unsigned __int64>(0, 32))
    , fseffects()
    , model(new (CMemoryContext::CurrentPtr()->Alloc(sizeof(CModel))) CModel(1, CModel::DefaultInit()))
    , luastate(0)
    , assetid(-1LL)
    , modelloadstate(0)
    , active(1)
{
}
}

namespace NRadEngine { extern const unsigned __int64 kOutputLevelFSFXToConsole; }

namespace NRadEngine {
CLevel::~CLevel()
{
    OutputError(Unload(), NWriteLog::eError);
    RAD_DELETE(model);
    model = 0;
    RAD_ASSERT(luastate == 0);
}
}

namespace NRadEngine {
int CLevel::LoadDynamicLevel(CSymbol64 name_)
{
    assetid = name_;
    modelloadstate = 4;
    return 0;
}
}

namespace NRadEngine {
int CLevel::LoadHeartbeat(CSymbol64 assetname_, const CLevelLoadOptions &opts)
{
#ifdef LEQ_ANDROID
    LEQ_ZONE("CLevel::LoadHeartbeat");
#endif
    RAD_ASSERT(opts.IsLevel());
    if (modelloadstate == 5)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/nodes/clevel.cpp", 203, RAD_SYM("RAD:DATA ERROR"), "Error while loading level %s", assetname_.String());

    if (modelloadstate == 0)
        modelloadstate = 1;

    if (modelloadstate == 1) {
        int err = Unload();
        if (err) {
            modelloadstate = 5;
            return err;
        }
        HandleSuccess(err);
        RAD_CHECK_RETURN(Unload());
        assetid = assetname_;
        model->LinkToParent(this);
        modelloadstate = 2;
    }

    if (modelloadstate == 2) {
        int err = model->LoadHeartbeat(assetname_, opts);
        if (err) {
            modelloadstate = 5;
            model->LinkToParent(nullptr);
            return err;
        }
        HandleSuccess(err);
        if (model->Initialized())
            modelloadstate = 3;
    }

    if (modelloadstate == 3) {
        if (!opts.IgnoreRefSettings())
            RAD_CHECK_NOBREAK(fseffects.LoadAndInit(assetname_, 0));
        if (model->Physics())
            model->Physics()->SetUseVisibility(0);
        modelloadstate = 4;
    }
    return 0;
}
}

namespace NRadEngine {
int CLevel::Load(CSymbol64 assetname_, const CLevelLoadOptions &opts) {
    while (modelloadstate != 4)
        RAD_RETURN_ON_ERROR(LoadHeartbeat(assetname_, opts));
    return 0;
}
}

namespace NRadEngine {
int CLevel::Unload() {
    if (model) {
        RAD_RETURN_ON_ERROR(fseffects.UnloadAndShutdown());
        RAD_RETURN_ON_ERROR(model->Unload());
        assetid = kEmptySymbol;
        modelloadstate = 0;
    }
    return 0;
}
}

namespace NRadEngine {
int CLevel::SetGlobalEffects(const CEngine &)
{
    if (CGlobal<CGFullScreenEffectSettings>::Valid()) {
        if (fseffects.Loaded()) {
            if (kOutputLevelFSFXToConsole)
                do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[LEVELFSFX] LEVEL FSFX set for level: %s", assetid.String()); } while (0);
            const CGFullScreenEffectSettings &settings = fseffects.Resource()->Settings();
            *CGlobal<CGFullScreenEffectSettings>::Instance() = settings;
        } else {
            if (kOutputLevelFSFXToConsole)
                do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[LEVELFSFX] DEFAULT FSFX set for level: %s", assetid.String()); } while (0);
            CGlobal<CGFullScreenEffectSettings>::Instance()->SetDefaults();
        }
        CCanvas *canvas = CCanvas::Current();
        int erval = canvas->LoadFogRamps(CGlobal<CGFullScreenEffectSettings>::Instance()->fog.rampassetid, CGlobal<CGFullScreenEffectSettings>::Instance()->fog.heightrampassetid);
        if (erval)
            return erval;
    }
    return 0;
}
}

namespace NRadEngine {
void CLevel::UnsetGlobalEffects()
{
    CCanvas *canvas = CCanvas::Current();
    if (!canvas)
        return;
    const CGFSEffectsResource *fseffects = FSEffects();
    if (fseffects && (__int64)fseffects->Settings().lensflareasset.assetid != (__int64)kEmptySymbol)
        OutputError(canvas->UnloadLensFlare(), NWriteLog::eError);
    if (fseffects && ((__int64)fseffects->Settings().fog.rampassetid != (__int64)kEmptySymbol || (__int64)fseffects->Settings().fog.heightrampassetid != (__int64)kEmptySymbol))
        OutputError(canvas->LoadFogRamps(kEmptySymbol, kEmptySymbol), NWriteLog::eError);
}
}
namespace NRadEngine {
const CGMaterialFX *CLevel::GetMaterialFX(const SBVHHit &hit) const { return GetMaterialFX(hit.userdata); }
}

namespace NRadEngine {
const CGMaterialFX *CLevel::GetMaterialFX(const CBVHHitUserData &hit) const
{
    if (!hit.Valid())
        return 0;
    CGScene *scene = model ? &model->scene : 0;
    const unsigned int id = static_cast<CGSceneResource *>(scene->resource)->data.FindContextID(hit, (SGBVHUserData::EContext)0);
    if (id == 0xffffffff)
        return 0;
    return &scene->matfxinstances[id];
}
}
namespace NRadEngine {
const CGMaterial *CLevel::GetMaterial(const SBVHHit &hit) const { return GetMaterial(hit.userdata); }
}
namespace NRadEngine {
const CGMaterial *CLevel::GetMaterial(const CBVHHitUserData &userdata) const {
    if (!userdata.Valid()) return 0;
    const CGScene *scene = model ? &model->scene : 0;
    const unsigned int matidx = static_cast<const CGSceneResource *>(scene->resource)->data.FindContextID(userdata, SGBVHUserData::eMaterialIndex);
    if (matidx == 0xffff) return 0;
    return &scene->materials[matidx];
}
}

namespace NRadEngine {
void CLevel::OnSimulationBefore(float elapsed)
{
    if (model && model->status.True(0x100))
        model->OnSimulationBefore(elapsed);
}
}

namespace NRadEngine {
void CLevel::OnSimulation(float elapsed)
{
    if (model && model->status.True(0x100))
        model->OnSimulation(elapsed);
}
}

namespace NRadEngine {
void CLevel::Render(const ::NRadEngine::SRenderContext &) {}
}

namespace NRadEngine {
void CLevel::PushTransformToPhysics(const CTransfQ &ptoworld, unsigned int dirty, unsigned int unitscale) {
    if (IsActive()) CPhysicsNode::PushTransformToPhysics(ptoworld, dirty, unitscale);
}
}

namespace NRadEngine {
void CLevel::PullTransformFromPhysics(const CTransfQ &frame) {
    if (IsActive()) CPhysicsNode::PullTransformFromPhysics(frame);
}
}

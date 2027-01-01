#include "engine/libs/archive/carchive.h"
#include "engine/libs/animation/canimik.h"
#include "engine/libs/presence/cpresencereg.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/gs/cgtexturecache.h"
#include "engine/libs/gs/cgdynamicvertexbuffer.h"
#include "engine/libs/gs/cgdynamicindexbuffer.h"
#include "engine/libs/gs/cgrendertargetmanager.h"
#include "engine/libs/gs/cgdisplay.h"
#include "engine/libs/gs/cgrendertexture.h"
#include "engine/libs/gs/cguirenderpool.h"
#include "engine/libs/gs/cguirenderer.h"
#include "engine/libs/gs/cgrenderpool.h"
#include "engine/libs/gs/cgrenderer.h"
#include "engine/libs/gs/cgdynamicvb.h"
#include "engine/libs/gs/cgfog.h"
#include "engine/libs/gs/cgengineresources.h"
#include "engine/libs/gs/cgparticlerenderer.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/cgdecalrenderer.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/gs/cglevelcache.h"
#include "engine/libs/gs/cgstaticinstanceresource.h"
#include "engine/libs/gs/cgdyninstancerenderer.h"
#include "engine/libs/gs/cgdyninstancemanager.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/gs/cgstagingtexture.h"
#include "engine/libs/gs/compute/cggpupsystemrenderer.h"
#include "engine/libs/gs/compute/cgcomputeanimation.h"
#include "engine/libs/gs/compute/cgcomputeblendshape.h"
#include "engine/libs/scene/ccanvas.h"
#include "engine/libs/scene/ccanvasdisplay.h"
#include "engine/libs/scene/c3dscenegraph.h"
#include "engine/libs/nodesui/cnodeui.h"
#include "engine/libs/engine/cenginedebug.h"
#include "engine/libs/input/cinputdevice.h"
#include "engine/libs/logging/cloggingdata.h"
#include "engine/libs/engine/cengine.h"
#include "engine/libs/nodes/ccameranode.h"
#include "engine/libs/scene/cparticleeffectmanager.h"
#include "engine/libs/script/nodes/cdebugprintstringnode.h"
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/archive/carchive.h"
#include "engine/libs/engine/cengine.h"
#include "engine/libs/essentials/celephantallocator.h"
#include "engine/libs/essentials/cmemoryelephant.h"
#include "engine/libs/containers/cfastallocator.h"
#include "engine/libs/essentials/callocatorselect.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/gs/cgs.h"
#include "engine/libs/gs/cgrawinterface.h"
#include "engine/libs/gs/cgrenderconfig.h"
#include "engine/libs/font/cfont.h"
#include "engine/libs/nodes/ccameranode.h"
#include "engine/libs/audio/csoundplayer.h"
#include "engine/libs/gs/cgrenderer.h"
#include "engine/libs/gs/cgspriterenderer.h"
#include "engine/libs/gs/cgtexturecache.h"
#include "engine/libs/multicore/ctaskkernel.h"
#include "engine/libs/multicore/ctaskscheduler.h"
#include "engine/libs/scene/c3dscenegraph.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/json/json.h"
#include "engine/libs/gui/gui.h"
#include "engine/libs/input/cinputdevice.h"
#include "engine/libs/io/cstreamingioprocessor.h"
#include "engine/libs/nodes/canimationsystem.h"
#include "engine/libs/nodes/cphysicsnode.h"
#include "engine/libs/nodesui/cnodeui.h"
#include "engine/libs/numerics/cquad.h"
#include "engine/libs/os/csysinfo.h"
#include "engine/libs/os/csyswindow.h"
#include "engine/libs/os/input/csysinputcallbackregistry.h"
#include "engine/libs/physics/cphid.h"
#include "engine/libs/physics/cphsystem.h"
#include "engine/libs/physics/resource/cphysicsresources.h"
#include "engine/libs/presence/cpresence.h"
#include "engine/libs/scene/cparticleeffectmanager.h"
#include "engine/libs/simulation/cclock.h"
#include "engine/libs/vr/cvr.h"
#include "engine/libs/simulation/particles/csimulation.h"
#include "engine/libs/audio/cstubsoundplayer.h"
#include "engine/libs/audio/wwise/cwwisesoundplayer.h"
#include "engine/libs/presence/cpresencefactory.h"

#include "engine/libs/archive/carchive.h"
#include "engine/libs/archive/carchiveloader.h"
#include "engine/libs/archive/carchiveresource.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/threading/cthreadselect.h"
#include "engine/libs/animation/canimik.h"
#include "engine/libs/archive/carchiveresources.h"
#include "engine/libs/engine/cenginedebug.h"
#include "engine/libs/engine/cengineevents.h"
#include "engine/libs/i18n/ci18nresources.h"
#include "engine/libs/os/csyscompression.h"
#include "engine/libs/os/network/csysnet.h"
#include "engine/libs/os/thread/csysthread.h"
#include "engine/libs/runtime/cruntimeresources.h"
#include "engine/libs/script/bindings.h"
#include "engine/libs/script/cscriptresources.h"
#include "engine/libs/script/resource/cscriptresource.h"
#include "engine/libs/ui2/cui2resources.h"
#include "engine/libs/script/nodes/cdebugprintnode.h"
#include "engine/libs/script/nodes/cdebug3dtextnode.h"
#include "engine/libs/script/nodes/cdebugprintintegernode.h"
#include "engine/libs/script/nodes/cdebugprintrealnode.h"
#include "engine/libs/script/nodes/cdebugprintreal2node.h"
#include "engine/libs/script/nodes/cdebugprintreal3node.h"
#include "engine/libs/script/nodes/cdebugprintreal4node.h"
#include "engine/libs/script/nodes/cdebugprintstringnode.h"
#include "engine/libs/script/nodes/cdebugprintsymbolnode.h"
#include "engine/libs/script/nodes/cdebugprintflagnode.h"
#include "engine/libs/script/nodes/cdelaynode.h"
#include "engine/libs/script/nodes/cparticleeffectnode.h"
#include "engine/libs/script/nodes/crandomdelaynode.h"
#include "engine/libs/script/nodes/cmodifymeshsetnode.h"
#include "engine/libs/script/nodes/ctimelineabortnode.h"
#include "engine/libs/script/nodes/cequalexpression.h"
#include "engine/libs/script/nodes/csinexpression.h"
#include "engine/libs/script/nodes/ccosexpression.h"
#include "engine/libs/script/nodes/cprintrealexpression.h"
#include "engine/libs/script/nodes/cgenerateuniquenameexpression.h"
#include "engine/libs/script/nodes/crotationfromforwardeulerexpression.h"
#include "engine/libs/script/nodes/cactiveviewportmaskexpression.h"
#include "engine/libs/script/nodes/cvideocardcountexpression.h"
#include "engine/libs/script/nodes/cvideocardnameexpression.h"
#include "engine/libs/script/nodes/cexpblendexpression.h"
#include "engine/libs/script/nodes/cactivelanguageidexpression.h"
#include "engine/libs/audio/symbols/csoundsymbolenvdata.h"
#include "engine/libs/audio/wwise/cwwiseengine.h"
#include "engine/libs/containers/cringbuffer.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/dyndata/cdyndata.h"
#include "engine/libs/dyndata/cdynfuncmap.h"
#include "engine/libs/environment/cenvdata.h"
#include "engine/libs/error/cerrordb.h"
#include "engine/libs/essentials/cplatformservice.h"
#include "engine/libs/io/cfiletypes.h"
#include "engine/libs/logging/cloggingdata.h"
#include "engine/libs/logging/writelog.h"
#include "engine/libs/multicore/cconsumertask.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/numerics/crandom.h"
#include "engine/libs/os/csysfile.h"
#include "engine/libs/presence/cpresencereg.h"
#include "engine/libs/resource/cfileresourcetable.h"
#include "engine/libs/resource/cresourceloader.h"
#include "engine/libs/simulation/particles/cparticlesystemcyclepool.h"
#include "engine/libs/threading/creentrantmutex.h"
#include "engine/libs/threading/cspinlocker.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
const CSymbol64 CEngine::kEngineArchiveName = RAD_SYM("engine_assets");
const CSymbol64 CEngine::kDebugEngineArchiveName = RAD_SYM("debug_engine_assets");
}

namespace NRadEngine {
static void DoRenderOverlapTasks(CEngine *engine)
{
    CSoundPlayer *soundsystem = engine->SoundSystem();
    if (soundsystem) {
        CGlobal<C3DSceneGraph> scenegraph(0);
        if (CGlobal<C3DSceneGraph>::Instance())
            scenegraph->UnlockWorldTransform();
        const float dt = CGlobal<CClock>::Instance()->TimeDelta();
        OutputError(soundsystem->Update(dt), NWriteLog::eError);
        if (CGlobal<C3DSceneGraph>::Instance())
            scenegraph->LockWorldTransform();
    }
    if (CGlobal<CGTextureCache>::Instance())
        CGlobal<CGTextureCache>::Instance()->ProcessTextureStreaming();
}
}

namespace NRadEngine {
static void RenderOverlapTask(CTaskKernel &, const STask &task)
{
    DoRenderOverlapTasks(static_cast<CEngine *>(task.mem));
}
}

namespace NRadEngine {
static const C3Vector kPhysicsGlobalAccel(0.0f, -9.8f, 0.0f);

CEngineConfig::CEngineConfig(CiQuad ext, CFlagsT<unsigned int, 1> sec)
    : appid("engine"), extents(ext), sections(sec), flags(0), eventhandler(0), soundbank((__int64)-1), numviews(1), numtaskthreads(0),
      netacceleration(kPhysicsGlobalAccel), soundengineconfig(0), syncinterval(1), initwindowmode((EWindowMode)0), targetfswidth(0),
      targetfsheight(0), targetfsrefreshnum(0), targetfsrefreshdenom(0), displayidx(0), datadir(0), currentlanguageid(0),
      splitscreenmode((ESplitScreenMode)0), gamearchivename(kEmptySymbol), gamearchiveallocator(0), guifproc(0), guifcxt(0) {
    flags.Set(1);
    flags.Set(0x40);
    flags.Set(0x200);
    msaamode = (EMSAAMode)2;
    InitPlatformDefaults();
}
}

namespace NRadEngine { CEngineConfig::~CEngineConfig() {} }

namespace NRadEngine {
void CEngine::Construct()
{
    soundsystem = 0;
    config = CEngineConfig(CiQuad(0), CFlagsT<unsigned int, 1>(0x195));
    eventhandler = 0;
    globalresourceloader = 0;
    globalpresencefactory = 0;
    globalfiletypes = 0;
    globalarchiveloader = 0;
    globalresourcetable = 0;
    globalarchive = 0;
    globalcyclepool = 0;
    globaltaskscheduler = 0;
    globalstreamingioprocessor = 0;
    globalclock = 0;
    globalscenegraph = 0;
    global2dscenegraph = 0;
    physicsparentheap = 0;
    physicsheap = 0;
    ioheap = 0;
    jsonheap = 0;
    root2d = 0;
    root3d = 0;
    for (unsigned int i = 0; i < 8; ++i)
        camnode[i] = 0;
    displayhandle = 0;
    initialized = 0;
    shouldexit = 0;
    deltaseconds = 0.033f;
    enginestate = CFlagsT<unsigned int, 1>(0);
    enginedebug = 0;
    enableautomaticresize = 1;
    switchtofullscreen = 0;
    wndmode = eWindowed;
    windowactive = 1;
    handlealtenter = 0;
    quitonescape = 0;
    calledrenderbefore = 0;
    uid = CSysInfo::UID();
}
}

namespace NRadEngine {
CNodeUI *CEngine::InitRootNode2D()
{
    CNodeUI *node = RAD_NEW(CNodeUI)(CNodeUI::DefaultInit());
    const C2Vector displaysize(canvas.DisplaySize());
    node->SetMaximumSize(displaysize);
    node->SetCurrentSize(displaysize);
    node->LinkToSceneGraphRoot();
    return node;
}
}

namespace NRadEngine {
CCameraNode *CEngine::InitCameraNode(CNode *parent)
{
    CCameraNode *node = RAD_NEW(CCameraNode)(CCameraNode::DefaultInit());
    node->LinkToParent(parent);
    return node;
}
}

namespace NRadEngine {
CPhysicsNode *CEngine::InitRootNode3D()
{
    CPhysicsNode *node = RAD_NEW(CPhysicsNode)(CPhysicsNode::DefaultInit());
    node->CreatePhysicsZone(PhysicsHeap());
    node->LinkToSceneGraphRoot();
    return node;
}
}

namespace NRadEngine {
extern const unsigned __int64 kIOMemory;

int CEngine::InitGlobals()
{
    if (!CGlobal<CPresenceFactory>::Instance())
        CGlobal<CPresenceFactory> presencefactory(globalpresencefactory = RAD_NEW(CPresenceFactory)());
    if (!CGlobal<CFileTypes>::Instance()) {
        CGlobal<CFileTypes> filetypes(globalfiletypes = RAD_NEW(CFileTypes)());
        RAD_ASSERT(config.datadir);
        CFixedStringT<512> datadir(config.datadir);
        filetypes->InitializeDirectories(datadir);
    }
    CGlobal<CResourceLoader> resourceloader(globalresourceloader = RAD_NEW(CResourceLoader)());
    CGlobal<CArchiveLoader> archiveloader(globalarchiveloader = RAD_NEW(CArchiveLoader)());
    CGlobal<CArchiveLoader>::SelectInstance(globalarchiveloader);
    RAD_RETURN_ON_ERROR(archiveloader->SetCurrentLanguage(config.currentlanguageid));
    CGlobal<CResourceTable, 1380275015> resourcetable(globalresourcetable = RAD_NEW(CFileResourceTable)());
    CThreadSelect<CResourceTable, 1380275011>::SelectInstance(CGlobal<CResourceTable, 1380275015>::Instance());
    if (!CGlobal<CClock>::Instance()) {
        CGlobal<CClock> clock(globalclock = RAD_NEW(CClock)());
        clock->SetFixedTimeStep(0, 0x8235, 1);
    }
    if (config.sections.True(4)) {
        CPlatformService::SetEnvironmentInitialize(&CEngine::InitEnvironment);
        CPlatformService::SetEnvironmentShutdown(&CEngine::ShutdownEnvironment);
        CPlatformService::InitializeEnvironment(1);
    }
    CEnvData<CLoggingData, 0> logging;
    if (CEnvData<CLoggingData, 0>::Instance()) {
        for (const SLogCallback &logcallback : config.logcallbacks) {
            if (!logcallback.callback)
                continue;
            logging->AddCallback(logcallback.callback, logcallback.loglevels, logcallback.overrideoptions, logcallback.remote);
        }
    }
    CEnvData<CSimulationData, 0>::InitData((CEnvData<CSimulationData, 0>::EInitMode)1);
    globalcyclepool = RAD_NEW(CParticleSystemCyclePool)(600, &CMemoryContext::Current(), "Global Cycle Pool");
    CEnvData<CSimulationData, 0>::Instance_().SetCyclePool(globalcyclepool);

    const __int64 numprocessors = CSysInfo::GetNumberOfProcessors();
    const __int64 maxthreads = CMath::Clamp<__int64>(numprocessors - 1, 1, 10);
    const __int64 numthreads = CMath::Clamp<__int64>(config.numtaskthreads, 1, maxthreads);
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, ""); } while (0);
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "---> Starting %u worker threads in the scheduler.", (unsigned int)numthreads); } while (0);
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, ""); } while (0);
    globaltaskscheduler = RAD_NEW(CTaskScheduler)();
    CGlobal<CTaskScheduler> scheduler(globaltaskscheduler);
    scheduler->Initialize(100000, 10000, 100000, 50000, numthreads, 1);
    scheduler->SetRoundRobin(1);
    CElephantAllocator::DeferredFree().Initialize(0x1000, "Elephant Deferred Frees");
    CPhysicsResourceInstance::DeferredDelete().Initialize(0x400, "Physics Deferred Deletes");
    if (!CGlobal<C3DSceneGraph>::Instance()) {
        CGlobal<C3DSceneGraph>::SelectInstance(globalscenegraph = RAD_NEW(C3DSceneGraph)());
        globalscenegraph->Initialize();
    }
    ioheap = static_cast<CAllocator *>(CMemoryContext::System().Alloc(sizeof(CElephantAllocator)));
    new (ioheap) CElephantAllocator();
    CElephantAllocator *ealloc = static_cast<CElephantAllocator *>(ioheap);
    void *mem = CMemoryContext::System().Alloc(kIOMemory);
    ealloc->Initialize(&CMemoryContext::System(), mem, kIOMemory, "System.IO Heap", SElephantHeapSettings());
    globalstreamingioprocessor = RAD_NEW(CStreamingIOProcessor)();
    CGlobal<CStreamingIOProcessor> ioprocessor(globalstreamingioprocessor);
    RAD_RETURN_ON_ERROR(globalstreamingioprocessor->Initialize(globaltaskscheduler, ioheap));
    CGlobal<CArchiveCallbackRegistry> archivecallbacks(RAD_NEW(CArchiveCallbackRegistry)());
    CGlobal<CReentrantMutex>::InitData();
    CDynData::InitializeEnvData();
    CDynFuncMap::InitializeEnvData();
    CGlobal<CParticleEffectManager>::InitData();
    CGlobal<CParticleEffectManager> effectmanager(0);
    effectmanager->Initialize(&CMemoryContext::System());
    return 0;
}
}

namespace NRadEngine {
int CEngine::LoadGlobalArchive()
{
    {
        CArchiveSelect arc_(0);
        RAD_RETURN_ON_ERROR(CGlobal<CArchiveLoader>::Instance()->LoadArchive(kEngineArchiveName, &CMemoryContext::System(), &globalarchive));
    }
    if (globalarchive) {
        CGlobal<CArchive> inst(&globalarchive->Archive());
        CThreadSelect<CArchive, 1>::SelectInstance(&globalarchive->Archive());
    }
    return 0;
}
}

namespace NRadEngine {
int CEngine::LoadGameArchive(const CEngineConfig &cfg)
{
    if (cfg.gamearchivename == kEmptySymbol || !cfg.gamearchiveallocator)
        return 0;
    return CGlobal<CArchiveLoader>::Instance()->LoadArchiveAsync(cfg.gamearchivename, cfg.gamearchiveallocator);
}
}

namespace NRadEngine {
extern const unsigned __int64 kGlobalStackMemory;
extern const unsigned __int64 kGlobalRingMemory;
static const char *const kGlobalStackNames[16] = {
    "System.GlobalStack1",  "System.GlobalStack2",  "System.GlobalStack3",  "System.GlobalStack4",
    "System.GlobalStack5",  "System.GlobalStack6",  "System.GlobalStack7",  "System.GlobalStack8",
    "System.GlobalStack9",  "System.GlobalStack10", "System.GlobalStack11", "System.GlobalStack12",
    "System.GlobalStack13", "System.GlobalStack14", "System.GlobalStack15", "System.GlobalStack16",
};
static unsigned __int64 gGlobalStackCounter = 0;
static __declspec(align(64)) CSpinLock initlock;
static __declspec(thread) CStackAllocator *globalstackalloc = nullptr;
static __declspec(thread) CRingBuffer *globalringbuffer = nullptr;

unsigned int CEngine::InitEnvironment(unsigned int mainthread)
{
    CSpinLocker l_(initlock, 0, 1);
    if (!CMemoryContext::CurrentPtr())
        CMemoryContext::SetCurrent(&CMemoryContext::System());
    CSystemAllocatorSelect a_;
    RAD_ASSERT(globalstackalloc == nullptr);
    globalstackalloc = RAD_NEW_IN_(CMemoryContext::System(), CStackAllocator)();
    CThreadData<CStackAllocator, 0>::InitData(globalstackalloc);
    if (globalstackalloc) {
        void *mem = CMemoryContext::System().Alloc(kGlobalStackMemory);
        globalstackalloc->Init(mem, &CMemoryContext::System(), &CMemoryContext::System(), kGlobalStackMemory, kGlobalStackNames[gGlobalStackCounter],
                               0x2000);
    }
    globalringbuffer = RAD_NEW_IN_(CMemoryContext::System(), CRingBuffer)();
    CThreadData<CRingBuffer, 0>::InitData(globalringbuffer);
    globalringbuffer->Initialize(kGlobalRingMemory, 0);
    CThreadData<CRandom, 0>::InitData(RAD_NEW_IN_(CMemoryContext::System(), CRandom)((unsigned int)CTimer::MicroSeconds()));

    if (mainthread && !CEnvData<CErrorDb, 0>::Instance())
        CGlobal<CEngine>(0)->flags.Set(0x20);
    if (!mainthread || CGlobal<CEngine>(0)->flags.True(0x20))
        CEnvData<CErrorDb, 0>::InitData((CEnvData<CErrorDb, 0>::EInitMode)0);
    CEnvData<CPresenceReg, 0>::InitData((CEnvData<CPresenceReg, 0>::EInitMode)1);
    CEnvData<CSoundSymbolEnvirnoment, 0>::InitData((CEnvData<CSoundSymbolEnvirnoment, 0>::EInitMode)1);
    CEnvData<CSoundSymbolEnvirnoment, 0>::Instance()->SetComputeCB(&CWwiseEngine::ComputeSoundHash);
    if (mainthread && !CEnvData<CLoggingData, 0>::Instance())
        CGlobal<CEngine>(0)->flags.Set(0x40);
    if (!mainthread || CGlobal<CEngine>(0)->flags.True(0x40))
        CEnvData<CLoggingData, 0>::InitData((CEnvData<CLoggingData, 0>::EInitMode)1);
    if (mainthread && CGlobal<CEngine>(0)->flags.True(0x40)) {
        CLoggingData *data = CEnvData<CLoggingData, 0>::Instance();
        RAD_ASSERT(data != nullptr);
        data->AddCallback(&NWriteLog::DefaultLogTarget, 14, 0, 0);
    }
    CErrorDb::InstallBasicErrorTypes();
    return 1;
}
}

namespace NRadEngine {
void CEngine::InitInput()
{
    CGlobal<CSysInputCallbackRegistry> callbacks(RAD_NEW(CSysInputCallbackRegistry));
    CGlobal<CInputDeviceSet> input(RAD_NEW(CInputDeviceSet)());
    input->Initialize();
    input->Enumerate();
}
}

namespace NRadEngine {
extern const unsigned __int64 kPhysicsMemory;
extern const unsigned int kPhysicsUsesFastAllocator;
extern const unsigned __int64 kPhysicsFastAllocatorFromPow2;
extern const unsigned __int64 kPhysicsFastAllocatorToPow2;
extern const unsigned __int64 kPhysicsFastAllocatorPools[24];

void CEngine::InitPhysics()
{
    if (kPhysicsUsesFastAllocator) {
        physicsparentheap = static_cast<CAllocator *>(CMemoryContext::System().Alloc(sizeof(CElephantAllocator)));
        new (physicsparentheap) CElephantAllocator();
        CElephantAllocator *ealloc = static_cast<CElephantAllocator *>(physicsparentheap);
        void *mem = CMemoryContext::SystemPaged().Alloc(kPhysicsMemory);
        SElephantHeapSettings settings;
        settings.allowresize = CMemoryElephant::ResizableMode();
        ealloc->Initialize(&CMemoryContext::SystemPaged(), mem, kPhysicsMemory, "SysPaged.Physics Heap", settings);
        physicsheap = static_cast<CAllocator *>(CMemoryContext::System().Alloc(sizeof(CFastAllocator)));
        new (physicsheap) CFastAllocator();
        static_cast<CFastAllocator *>(physicsheap)->Setup(physicsparentheap, "Physics Heap", kPhysicsFastAllocatorFromPow2,
                                                          kPhysicsFastAllocatorToPow2, kPhysicsFastAllocatorPools);
    } else {
        physicsheap = static_cast<CAllocator *>(CMemoryContext::System().Alloc(sizeof(CElephantAllocator)));
        new (physicsheap) CElephantAllocator();
        CElephantAllocator *ealloc = static_cast<CElephantAllocator *>(physicsheap);
        void *mem = CMemoryContext::SystemPaged().Alloc(kPhysicsMemory);
        SElephantHeapSettings settings;
        settings.allowresize = CMemoryElephant::ResizableMode();
        ealloc->Initialize(&CMemoryContext::SystemPaged(), mem, kPhysicsMemory, "SysPaged.Physics Heap", settings);
    }
    CPhysicsResources::InstallFactories();

    CAllocatorSelect select_(physicsheap);
    CPhSystem *physics = RAD_NEW_IN_(*physicsheap, CPhSystem)(physicsheap);
    CGlobal<CPhSystem>::SelectInstance(physics);
    physics->SetFixedTimeStep(0x8235);
    if (config.flags.True(0x20))
        physics->SetNetAcceleration(config.netacceleration);
}
}

namespace NRadEngine {
extern const unsigned __int64 kJsonHeapSize;
extern const unsigned __int64 kJsonFastAllocatorFromPow2;
extern const unsigned __int64 kJsonFastAllocatorToPow2;
extern const unsigned __int64 kJsonFastAllocatorPools[24];

void CEngine::InitJson()
{
    if (CJson::GameMode())
        return;

    SElephantHeapSettings settings;
    settings.allowresize = 1;
    CElephantAllocator *ealloc = RAD_NEW_IN_(CMemoryContext::System(), CElephantAllocator)();
    void *mem = CMemoryContext::SystemPaged().Alloc(kJsonHeapSize);
    ealloc->Initialize(&CMemoryContext::SystemPaged(), mem, kJsonHeapSize, "SysPaged.JSON Heap", settings);
    jsonheap = ealloc;
    CJson::Initialize(1, kJsonFastAllocatorFromPow2, kJsonFastAllocatorToPow2, kJsonFastAllocatorPools, jsonheap, 0);
}
}

namespace NRadEngine {
int CEngine::InitAudio(CFlagsT<unsigned int, 1> cfg, unsigned int languageid)
{
    if (config.sections.True(2)) {
        CWwiseSoundPlayer::InstallFactories();
    } else {
        CStubSoundPlayer::InstallFactories();
        CArchive::IgnoreAssetType(RAD_SYM("CWWiseSoundBankResourceWin7"));
    }
    RAD_ASSERT(!soundsystem);
    soundsystem = CreatePresence<CSoundPlayer>(CSoundPlayer::Identity_(), 0);
    RAD_CHECK_RETURN(soundsystem->Initialize(cfg));
    RAD_CHECK_RETURN(soundsystem->Finalize());
    soundsystem->SetLanguage(languageid);
    return 0;
}
}

namespace NRadEngine {
int CEngine::InitCGS()
{
    CGS::InstallFactories();
    RAD_RETURN_ON_ERROR(CGS::Initialize(0));
    if (!CGlobal<CGTextureCache>::Instance()) {
        CGlobal<CGTextureCache>::SelectInstance(RAD_NEW(CGTextureCache));
        RAD_RETURN_ON_ERROR(CGlobal<CGTextureCache>::Instance()->Initialize());
    }
    return 0;
}
}

namespace NRadEngine {
int CEngine::InitRenderer(int *handle)
{
    CGlobal<CFont> font(RAD_NEW(CFont));
    RAD_CHECK_RETURN(font->Load(RAD_SYM("default_font"), 1));
    RAD_CHECK_RETURN(font->Initialize());

    displayhandle = handle;
    CGS::GpuYield();
    RAD_CHECK_RETURN(canvas.Initialize(displayhandle, config));
    root3d = InitRootNode3D();
    CGS::GpuYield();
    root2d = InitRootNode2D();

    const unsigned __int64 numviews = CGRenderConfig::MaxViewports();
    for (unsigned __int64 i = 0; i < numviews; ++i) {
        CNode *parent = root3d;
        CCameraNode *node = RAD_NEW(CCameraNode)(CCameraNode::DefaultInit());
        node->LinkToParent(parent);
        camnode[i] = node;
        if (i == 0 && CGRenderConfig::VREnabled())
            camnode[i]->SetVRCamera(1);
    }
    return 0;
}
}

namespace NRadEngine {
int CEngine::InitSimulation()
{
    CSimulation *simulation = RAD_NEW(CSimulation)();
    RAD_RETURN_ON_ERROR(simulation->Initialize());
    CGlobal<CSimulation>::SelectInstance(simulation);
    return 0;
}
}

namespace NRadEngine {
int CEngine::ShutdownSimulation()
{
    if (CSimulation *simulation = CGlobal<CSimulation>::Instance()) {
        RAD_RETURN_ON_ERROR(simulation->Shutdown());
        RAD_DELETE(simulation);
        CGlobal<CSimulation>::UnselectInstance();
    }
    return 0;
}
}

namespace NRadEngine {
void CEngine::ShutdownRenderer()
{
    CGlobal<CFont> font(0);
    if (CGlobal<CFont>::Valid()) {
        OutputError(font->Shutdown(), (NWriteLog::ELogLevel)8);
        OutputError(font->Unload(1), (NWriteLog::ELogLevel)8);
        RAD_DELETE(CGlobal<CFont>::Instance());
        CGlobal<CFont>::UnselectInstance();
    }
    if (root2d) {
        RAD_DELETE(root2d);
        root2d = nullptr;
    }
    for (unsigned __int64 i = 0; i < 8; ++i) {
        if (camnode[i]) {
            RAD_DELETE(camnode[i]);
            camnode[i] = nullptr;
        }
    }
    if (root3d) {
        root3d->DestroyPhysicsZone();
        RAD_DELETE(root3d);
        root3d = nullptr;
    }
    OutputError(canvas.Destroy(), (NWriteLog::ELogLevel)8);
    displayhandle = nullptr;
    if (CGRenderConfig::VREnabled())
        CVR::Shutdown();
}
}

namespace NRadEngine {
int CEngine::ShutdownCGS()
{
    if (CGlobal<CGTextureCache>::Instance()) {
        CGlobal<CGTextureCache>::Instance()->Shutdown();
        CGlobal<CGTextureCache>::ShutdownData();
    }
    RAD_RETURN_ON_ERROR(CGS::Shutdown());
    CGS::UninstallFactories();
    return 0;
}
}

namespace NRadEngine {
int CEngine::ShutdownAudio()
{
    if (soundsystem) {
        RAD_RETURN_ON_ERROR(soundsystem->Shutdown());
        ReleasePresence(soundsystem);
        soundsystem = nullptr;
        if (config.sections.True(2))
            CWwiseSoundPlayer::UninstallFactories();
        else
            CStubSoundPlayer::UninstallFactories();
    }
    return 0;
}
}

namespace NRadEngine {
void CEngine::ShutdownPhysics()
{
    CPhysicsResources::UninstallFactories();
    CPhSystem *physics = CGlobal<CPhSystem>::Instance();
    CGlobal<CPhSystem>::UnselectInstance();
    if (physics) {
        CAllocatorSelect select_(physicsheap);
        RAD_DELETE_IN_(*physicsheap, physics);
    }
    if (physicsheap) {
        if (kPhysicsUsesFastAllocator) {
            static_cast<CFastAllocator *>(physicsheap)->Reset();
        } else {
            CElephantAllocator *ealloc = static_cast<CElephantAllocator *>(physicsheap);
            void *mem = ealloc->Memory();
            ealloc->Shutdown();
            CMemoryContext::SystemPaged().Free(mem);
        }
        RAD_DELETE_IN_(CMemoryContext::System(), physicsheap);
        physicsheap = nullptr;
    }
    if (physicsparentheap) {
        CElephantAllocator *ealloc = static_cast<CElephantAllocator *>(physicsparentheap);
        void *mem = ealloc->Memory();
        ealloc->Shutdown();
        CMemoryContext::SystemPaged().Free(mem);
        RAD_DELETE_IN_(CMemoryContext::System(), physicsparentheap);
        physicsparentheap = nullptr;
    }
}
}

namespace NRadEngine {
void CEngine::ShutdownJson()
{
    CJson::Terminate();
    if (jsonheap) {
        CElephantAllocator *ealloc = static_cast<CElephantAllocator *>(jsonheap);
        void *mem = ealloc->Memory();
        ealloc->Shutdown();
        CMemoryContext::SystemPaged().Free(mem);
        RAD_DELETE_IN_(CMemoryContext::System(), jsonheap);
        jsonheap = nullptr;
    }
}
}

namespace NRadEngine {
void CEngine::ShutdownInput() {
    CGlobal<CInputDeviceSet> input(0);
    if (input.Valid()) {
        input->Shutdown();
        RAD_DELETE(CGlobal<CInputDeviceSet>::Instance());
        CGlobal<CInputDeviceSet>::UnselectInstance();
    }
    CGlobal<CSysInputCallbackRegistry> callbacks(0);
    if (callbacks.Valid()) {
        RAD_DELETE(CGlobal<CSysInputCallbackRegistry>::Instance());
        CGlobal<CSysInputCallbackRegistry>::UnselectInstance();
    }
}
}

namespace NRadEngine {
void CEngine::UnloadGlobalArchive()
{
    CGlobal<CArchiveLoader> loader(0);
    {
        CArchiveSelect arc_(0);
        if (globalarchive) {
            RAD_CHECK_NOBREAK(loader->UnloadArchive(*globalarchive, 0));
            globalarchive = nullptr;
        }
    }
    CGlobal<CArchive>::SelectInstance(0);
    CThreadSelect<CArchive, 1>::SelectInstance(0);
    const unsigned __int64 numarchives = loader->NumArchives();
    if (numarchives > 0) {
        do { NWriteLog::WriteLog((NWriteLog::ELogLevel)8, 0, "Archives were still loaded during engine shutdown:"); } while (0);
        for (unsigned __int64 i = 0; i < numarchives; ++i) {
            CArchive *archive = loader->ArchiveByIndex(i);
            if (archive)
                do { NWriteLog::WriteLog((NWriteLog::ELogLevel)8, 0, "    %s", archive->Name().String()); } while (0);
        }
        RAD_ASSERT(0);
    }
}
}

namespace NRadEngine {
int CEngine::ShutdownGlobals()
{
    CGlobal<CParticleEffectManager>::ShutdownData();
    CDynFuncMap::ShutdownEnvData();
    CDynData::ShutdownEnvData();
    CGlobal<CArchiveCallbackRegistry> archivecallbacks(0);
    RAD_DELETE(CGlobal<CArchiveCallbackRegistry>::Instance());
    CGlobal<CArchiveCallbackRegistry>::UnselectInstance();
    if (globalpresencefactory)
        globalpresencefactory->Purge();
    CEnvData<CSimulationData, 0>::ShutdownData();
    CGlobal<CReentrantMutex>::ShutdownData();
    if (globalresourcetable) {
        RAD_DELETE(globalresourcetable);
        globalresourcetable = nullptr;
    }
    if (globalarchiveloader) {
        RAD_DELETE(globalarchiveloader);
        globalarchiveloader = nullptr;
        CGlobal<CArchiveLoader>::SelectInstance(nullptr);
    }
    if (globalclock)
        RAD_DELETE(globalclock);
    if (globaltaskscheduler)
        globaltaskscheduler->Finish();
    CPresence::ProcessDeathLists((unsigned __int64)-1);
    CElephantAllocator::DeferredFree().Shutdown();
    CPhysicsResourceInstance::DeferredDelete().Shutdown();
    if (globalscenegraph) {
        globalscenegraph->Shutdown();
        RAD_DELETE(globalscenegraph);
    }
    if (global2dscenegraph) {
        global2dscenegraph->Shutdown();
        RAD_DELETE(global2dscenegraph);
    }
    if (globaltaskscheduler)
        RAD_DELETE(globaltaskscheduler);
    if (globalstreamingioprocessor) {
        globalstreamingioprocessor->Shutdown();
        RAD_DELETE(globalstreamingioprocessor);
    }
    if (config.sections.True(4))
        ShutdownEnvironment(1);
    CElephantAllocator *ealloc = static_cast<CElephantAllocator *>(ioheap);
    void *mem = ealloc->Memory();
    ealloc->Shutdown();
    CMemoryContext::System().Free(mem);
    RAD_DELETE_IN_(CMemoryContext::System(), ioheap);
    ioheap = nullptr;
    if (globalfiletypes)
        RAD_DELETE(globalfiletypes);
    if (globalpresencefactory)
        RAD_DELETE(globalpresencefactory);
    if (globalresourceloader) {
        RAD_RETURN_ON_ERROR(globalresourceloader->Shutdown());
        RAD_DELETE(globalresourceloader);
    }
    if (globalcyclepool)
        RAD_DELETE(globalcyclepool);
    globalclock = nullptr;
    globalscenegraph = nullptr;
    global2dscenegraph = nullptr;
    globaltaskscheduler = nullptr;
    globalstreamingioprocessor = nullptr;
    globalfiletypes = nullptr;
    globalpresencefactory = nullptr;
    globalresourceloader = nullptr;
    globalcyclepool = nullptr;
    return 0;
}
}

namespace NRadEngine {
unsigned int CEngine::ShutdownEnvironment(unsigned int mainthread)
{
    CSpinLocker l_(initlock, 0, 1);
    CSystemAllocatorSelect a_;
    CErrorDb::ClearBasicErrorTypes();
    if (!mainthread || CGlobal<CEngine>(0)->flags.True(0x20)) {
        if (mainthread)
            CGlobal<CEngine>(0)->flags.Clear(0x20);
        if (CEnvData<CErrorDb, 0>::Instance())
            CEnvData<CErrorDb, 0>::ShutdownData();
    }
    if (!mainthread || CGlobal<CEngine>(0)->flags.True(0x40)) {
        if (mainthread) {
            CGlobal<CEngine>(0)->flags.Clear(0x40);
            CEnvData<CLoggingData, 0>::Instance()->RemoveCallback(&NWriteLog::DefaultLogTarget, 0);
        }
        CEnvData<CLoggingData, 0>::ShutdownData();
    }
    CEnvData<CSoundSymbolEnvirnoment, 0>::ShutdownData();
    CEnvData<CPresenceReg, 0>::ShutdownData();
    CThreadData<CRandom, 0>::ShutdownData();
    if (globalringbuffer)
        globalringbuffer->Shutdown();
    globalringbuffer = nullptr;
    CThreadData<CRingBuffer, 0>::ShutdownData();
    if (globalstackalloc) {
        char *stackmem = globalstackalloc->Memory();
        globalstackalloc->Shutdown();
        CMemoryContext::System().Free(stackmem);
        CThreadData<CStackAllocator, 0>::ShutdownData();
    }
    globalstackalloc = nullptr;
    return 1;
}
}

namespace NRadEngine {
typedef void (*LookupFn)(__int64, const char *, int, int *, void (**)(void *, int, void *));

void CEngine::InitScriptBindings()
{
    CScriptResource::BindFunction(RAD_SYM("DebugPrintNode"), BindNode<SDebugPrintNodeData, CDebugPrintNode>, (LookupFn)LookupDataBinding<SDebugPrintNodeData>);
    CScriptResource::BindFunction(RAD_SYM("Debug3DTextNode"), BindNode<SDebug3DTextNodeData, CDebug3DTextNode>, (LookupFn)LookupDataBinding<SDebug3DTextNodeData>);
    CScriptResource::BindFunction(RAD_SYM("DebugPrintIntegerNode"), BindNode<SDebugPrintIntegerNodeData, CDebugPrintIntegerNode>, (LookupFn)LookupDataBinding<SDebugPrintIntegerNodeData>);
    CScriptResource::BindFunction(RAD_SYM("DebugPrintRealNode"), BindNode<SDebugPrintRealNodeData, CDebugPrintRealNode>, (LookupFn)LookupDataBinding<SDebugPrintRealNodeData>);
    CScriptResource::BindFunction(RAD_SYM("DebugPrintReal2Node"), BindNode<SDebugPrintReal2NodeData, CDebugPrintReal2Node>, (LookupFn)LookupDataBinding<SDebugPrintReal2NodeData>);
    CScriptResource::BindFunction(RAD_SYM("DebugPrintReal3Node"), BindNode<SDebugPrintReal3NodeData, CDebugPrintReal3Node>, (LookupFn)LookupDataBinding<SDebugPrintReal3NodeData>);
    CScriptResource::BindFunction(RAD_SYM("DebugPrintReal4Node"), BindNode<SDebugPrintReal4NodeData, CDebugPrintReal4Node>, (LookupFn)LookupDataBinding<SDebugPrintReal4NodeData>);
    CScriptResource::BindFunction(RAD_SYM("DebugPrintStringNode"), BindNode<SDebugPrintStringNodeData, CDebugPrintStringNode>, (LookupFn)LookupDataBinding<SDebugPrintStringNodeData>);
    CScriptResource::BindFunction(RAD_SYM("DebugPrintSymbolNode"), BindNode<SDebugPrintSymbolNodeData, CDebugPrintSymbolNode>, (LookupFn)LookupDataBinding<SDebugPrintSymbolNodeData>);
    CScriptResource::BindFunction(RAD_SYM("DebugPrintFlagNode"), BindNode<SDebugPrintFlagNodeData, CDebugPrintFlagNode>, (LookupFn)LookupDataBinding<SDebugPrintFlagNodeData>);
    CScriptResource::BindFunction(RAD_SYM("DelayNode"), BindNode<SDelayNodeData, CDelayNode>, (LookupFn)LookupDataBinding<SDelayNodeData>);
    CScriptResource::BindFunction(RAD_SYM("ParticleEffectNode"), BindNode<SParticleEffectNodeData, CParticleEffectNode>, (LookupFn)LookupDataBinding<SParticleEffectNodeData>);
    CScriptResource::BindFunction(RAD_SYM("RandomDelayNode"), BindNode<SRandomDelayNodeData, CRandomDelayNode>, (LookupFn)LookupDataBinding<SRandomDelayNodeData>);
    CScriptResource::BindFunction(RAD_SYM("ModifyMeshSetNode"), BindNode<SModifyMeshSetNodeData, CModifyMeshSetNode>, (LookupFn)LookupDataBinding<SModifyMeshSetNodeData>);
    CScriptResource::BindFunction(RAD_SYM("TimelineAbortNode"), BindBranchingNode<STimelineAbortNodeData, CTimelineAbortNode>, (LookupFn)LookupDataBinding<STimelineAbortNodeData>);
    CScriptResource::BindExpression(RAD_SYM("ActiveLanguageIDExpression"), BindExpression<CActiveLanguageIDExpression>);
    CScriptResource::BindExpression(RAD_SYM("EqualExpression"), BindExpression<CEqualExpression>);
    CScriptResource::BindExpression(RAD_SYM("SinExpression"), BindExpression<CSinExpression>);
    CScriptResource::BindExpression(RAD_SYM("CosExpression"), BindExpression<CCosExpression>);
    CScriptResource::BindExpression(RAD_SYM("PrintRealExpression"), BindExpression<CPrintRealExpression>);
    CScriptResource::BindExpression(RAD_SYM("GenerateUniqueNameExpression"), BindExpression<CGenerateUniqueNameExpression>);
    CScriptResource::BindExpression(RAD_SYM("RotationFromForwardEulerExpression"), BindExpression<CRotationFromForwardEulerExpression>);
    CScriptResource::BindExpression(RAD_SYM("ActiveViewportMaskExpression"), BindExpression<CActiveViewportMaskExpression>);
    CScriptResource::BindExpression(RAD_SYM("VideoCardCountExpression"), BindExpression<CVideoCardCountExpression>);
    CScriptResource::BindExpression(RAD_SYM("VideoCardNameExpression"), BindExpression<CVideoCardNameExpression>);
    CScriptResource::BindExpression(RAD_SYM("realexpblend"), BindExpression<CExpBlendExpression>);
}
}

namespace NRadEngine {
CEngine::CEngine() : config(CiQuad(0), CFlagsT<unsigned int, 1>(0x195))
{
    Construct();
}
}

namespace NRadEngine {
CEngine::~CEngine() {}
}

namespace NRadEngine {
const char *ValidateMemoryBudgets();

int CEngine::Initialize(const CEngineConfig &cfg, int *handle)
{
    CSystemAllocatorSelect a_;
    config = cfg;
    if (!config.eventhandler)
        eventhandler = RAD_NEW(CEngineEvents)();
    else
        eventhandler = config.eventhandler;
    eventhandler->SetEngine(this);

    const SGInitialRenderConfig &renderconfig = config.renderconfig;
    enablevr = renderconfig.enablevr;
    if (renderconfig.enablevr || config.flags.True(0x2000))
        CGRenderConfig::InitializeVRSettings(renderconfig);
    else
        CGRenderConfig::Initialize(renderconfig);
    CGRenderConfig::SetSplitScreenMode(config.splitscreenmode);
    CGRenderConfig::SetMSAAMode(config.msaamode);
    CGRenderConfig::SetSyncInterval(config.syncinterval);
    SGDisplayMode displaymode;
    displaymode.width = config.targetfswidth;
    displaymode.height = config.targetfsheight;
    displaymode.refreshnumerator = config.targetfsrefreshnum;
    displaymode.refreshdenominator = config.targetfsrefreshdenom;
    CGRenderConfig::SetTargetFSDisplayMode(displaymode);
    CGRenderConfig::SetDisplayIndex(config.displayidx);

    RAD_RETURN_ON_ERROR(InitGlobals());
    if (config.flags.True(0x8000)) {
        const unsigned int created = CSysThread::CreateNamedMutex(exclusivemutex, config.appid.Ascii(), 0);
        if (!created) {
            config.sections.SetFlags(config.sections.Flags() & 4);
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/engine/cengine.cpp", RAD_BUILD_LINE(2242, 2245), RAD_SYM("AlreadyRunning"),
                                              "Another instance of this application is already running");
        }
    }
    InitInput();
    if (enablevr)
        RAD_RETURN_ON_ERROR(CVR::Init());
    if (config.flags.True(0x1000) && handle) {
        CVR::RefreshRTSize();
        const C2iVector size = CVR::LeftRTSize();
        CSysWindow::SetClientAreaSize(handle, size.x, size.y);
    }
    CSysCompression::Initialize(0);
    RAD_RETURN_ON_ERROR(CSysFile::Init());
    CGlobal<CFileTypes> filetypes(0);
    CFixedStringT<512> outputdir(filetypes->GetOutputDirectory());
    filetypes->RegisterType(RAD_SYM("CDatabase"), outputdir.Ascii(), "db", (unsigned __int64)-1, nullptr);
    if (config.sections.True(0x80))
        RAD_RETURN_ON_ERROR(CSysNet::Initialize());
    RAD_RETURN_ON_ERROR(CGlobal<CResourceLoader>::Instance_().Initialize());
    InitPhysics();
    CGlobal<CAnimationSystem> animation(RAD_NEW(CAnimationSystem)());
    RAD_RETURN_ON_ERROR(animation->Initialize());
    CGlobal<CAnimIKCache> ikcache(RAD_NEW(CAnimIKCache)());
    RAD_RETURN_ON_ERROR(ikcache->Initialize());
    CRuntimeResources::InstallFactories();
    CScriptResources::InstallFactories();
    CArchiveResources::InstallFactories();
    CUI2Resources::InstallFactories();
    Ci18nResources::InstallFactories();
    InitScriptBindings();
    RAD_RETURN_ON_ERROR(InitAudio(config.soundengineconfig, config.currentlanguageid));
    if (config.sections.True(0x100))
        RAD_RETURN_ON_ERROR(InitCGS());
    else
        CGS::InstallFactoriesHeadless();
    if (CGS::DisplayCount() == 0) {
        wndmode = (EWindowMode)0;
        config.flags.Clear(2);
    }
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Loading global archives"); } while (0);
    RAD_RETURN_ON_ERROR(LoadGlobalArchive());
    CGS::GpuYield();
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Loading game archives"); } while (0);
    RAD_RETURN_ON_ERROR(LoadGameArchive(cfg));
    CGS::GpuYield();
    if (config.sections.True(1)) {
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Initializing renderer"); } while (0);
        RAD_RETURN_ON_ERROR(InitRenderer(handle));
    }
    CGS::GpuYield();
    if (!root3d)
        root3d = InitRootNode3D();
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Initializing Simulation"); } while (0);
    RAD_RETURN_ON_ERROR(InitSimulation());
    CGS::GpuYield();
    const char *budgeterror = ValidateMemoryBudgets();
    if (budgeterror)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/engine/cengine.cpp", RAD_BUILD_LINE(2428, 2431), RAD_SYM("RAD:CODE ERROR"), "%s", budgeterror);
    wndmode = config.initwindowmode;
    switchtofullscreen = config.initwindowmode == 1 ? 1 : 0;
    enableautomaticresize = config.sections.True(1) && config.flags.True(1);
    handlealtenter = config.flags.True(2) && !enablevr ? 1 : 0;
    quitonescape = config.flags.True(4);
    physicsenabled = config.flags.True(0x20);
    physicscloth = config.flags.True(0x40);
    if (config.sections.True(1)) {
        RAD_ASSERT(!enginedebug);
        enginedebug = RAD_NEW(CEngineDebug)();
        RAD_RETURN_ON_ERROR(enginedebug->Initialize(RootNode2D(), RootNode3D()));
        if (config.flags.True(0x10))
            enginedebug->EnablePrintFPS(1);
    }
    const unsigned int initgui = config.sections.True(1) && config.flags.True(0x4000);
    CAllocator *guiallocator = &CMemoryContext::System();
    if (initgui)
        NRadGui::Initialize(guiallocator, &CMemoryContext::GpuStack(), config.appid.Ascii(), config.guifproc, config.guifcxt);
    InitJson();
    initialized = 1;
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Finished initializing engine"); } while (0);
    return 0;
}
}

namespace NRadEngine {

int CEngine::Shutdown()
{
    CSystemAllocatorSelect a_;
    ShutdownJson();
    if (config.flags.True(1) && config.flags.True(0x4000))
        NRadGui::Terminate();
    CGlobal<CParticleEffectManager>::Instance()->Shutdown();
    if (config.sections.True(1)) {
        if (enginedebug) {
            RAD_RETURN_ON_ERROR(enginedebug->Shutdown());
            RAD_DELETE(enginedebug);
            enginedebug = nullptr;
        }
        ShutdownRenderer();
    }
    if (root3d) {
        root3d->DestroyPhysicsZone();
        RAD_DELETE(root3d);
        root3d = nullptr;
    }
    if (config.sections.True(0x10))
        CPresence::ProcessDeathLists((unsigned __int64)-1);
    CGlobal<CAnimationSystem> animation(0);
    if (animation.Valid()) {
        RAD_RETURN_ON_ERROR(animation->Shutdown());
        RAD_DELETE(CGlobal<CAnimationSystem>::Instance());
        CGlobal<CAnimationSystem>::UnselectInstance();
    }
    CGlobal<CAnimIKCache> ikcache(0);
    if (ikcache.Valid()) {
        RAD_RETURN_ON_ERROR(ikcache->Shutdown());
        RAD_DELETE(CGlobal<CAnimIKCache>::Instance());
        CGlobal<CAnimIKCache>::UnselectInstance();
    }
    ShutdownInput();
    CSysCompression::Shutdown();
    if (config.sections.True(0x80))
        CSysNet::Shutdown();
    RAD_RETURN_ON_ERROR(ShutdownSimulation());
    UnloadGlobalArchive();
    RAD_RETURN_ON_ERROR(ShutdownCGS());
    RAD_RETURN_ON_ERROR(ShutdownAudio());
    ShutdownPhysics();
    Ci18nResources::UninstallFactories();
    CUI2Resources::UninstallFactories();
    CArchiveResources::UninstallFactories();
    CScriptResources::UninstallFactories();
    CRuntimeResources::UninstallFactories();
    RAD_RETURN_ON_ERROR(ShutdownGlobals());
    if (!config.eventhandler) {
        RAD_DELETE(eventhandler);
        eventhandler = nullptr;
    }
    Construct();
    if (config.flags.True(0x8000))
        CSysThread::CloseNamedMutex(exclusivemutex);
    return 0;
}
}

namespace NRadEngine {
int CEngine::Resize(unsigned __int64 width, unsigned __int64 height) { return Resize(width, height, wndmode); }
}

namespace NRadEngine {
int CEngine::Resize(unsigned __int64 nwidth, unsigned __int64 nheight, EWindowMode nwndmode)
{
    if (config.sections.False(1))
        return 0;

    CSystemAllocatorSelect a_;
    RAD_RETURN_ON_ERROR(canvas.Resize(nwidth, nheight, nwndmode));
    if (root2d) {
        const C2Vector displaysize(canvas.DisplaySize());
        root2d->SetMaximumSize(displaysize);
        root2d->SetCurrentSize(displaysize);
    }
    wndmode = nwndmode;
    return 0;
}
}

namespace NRadEngine {
void CEngine::Pause(EPauseFlags pause, CSoundSymbol pauseevent) {
    if (pause == ePauseAll) {
        flags.SetTo(2, 1);
        flags.SetTo(4, 1);
    } else if (pause == ePauseSimulation) {
        flags.SetTo(2, 1);
    } else if (pause == ePauseHeartbeat) {
        flags.SetTo(4, 1);
    }
    if (config.sections.True(1) && flags.True(2))
        canvas.GPUParticleRenderer().Pause(1);
    if (soundsystem)
        soundsystem->Pause(pauseevent);
}
}

namespace NRadEngine {
void CEngine::Unpause(EPauseFlags pause, CSoundSymbol resumeevent) {
    const unsigned int simulationpaused = flags.True(2);
    if (pause == ePauseAll) {
        flags.SetTo(2, 0);
        flags.SetTo(4, 0);
    } else if (pause == ePauseSimulation) {
        flags.SetTo(2, 0);
    } else if (pause == ePauseHeartbeat) {
        flags.SetTo(4, 0);
    }
    if (config.sections.True(1) && flags.False(2) && simulationpaused)
        canvas.GPUParticleRenderer().Pause(0);
    if (soundsystem)
        soundsystem->Resume(resumeevent);
}
}

namespace NRadEngine {
unsigned int CEngine::IsPaused(EPauseFlags pause) {
    if (pause == ePauseAll)
        return flags.True(2) && flags.True(4);
    else if (pause == ePauseSimulation)
        return flags.True(2);
    else if (pause == ePauseHeartbeat)
        return flags.True(4);
    return 0;
}
}

namespace NRadEngine {
void CEngine::Step(unsigned int numsteps)
{
    if (!initialized)
        return;
    for (; numsteps > 0; --numsteps) {
        HeartbeatBefore(nullptr);
        SimulationBefore();
        Heartbeat();
        Simulation();
        FlattenSceneGraph();
        HeartbeatAfter();
        SimulationAfter();
        HeartbeatDebug();
        RenderBefore();
        Render();
        CSysThread::YieldThread();
    }
}
}

namespace NRadEngine {
void CEngine::FlattenSceneGraph() {
    if (config.sections.True(1))
        canvas.FlattenSceneGraph();
}
}

namespace NRadEngine {
void CEngine::SimulationBefore()
{
    if (config.sections.True(1))
        canvas.BeforeUpdate();
    if (flags.False(8) && IsInitialized()) {
        if (physicsenabled) {
            CGlobal<CPhSystem> phsystem(0);
            phsystem->SimulationBefore();
        }
        if (config.sections.True(1)) {
            const float dt = CGlobal<CClock>::Instance()->TimeDelta();
            canvas.SimulationBefore(dt, root2d);
        }
    }
}
}

namespace NRadEngine {
void CEngine::Simulation()
{
    if (flags.False(2) && flags.False(8) && IsInitialized()) {
        CGlobal<CClock> clock(0);
        const unsigned __int64 dtus = clock->TimeDeltaUs();
        const float dt = clock->TimeDelta();
        if (physicsenabled) {
            root3d->PushAllTransformsToPhysics();
            CGlobal<CPhSystem> phsystem(0);
            phsystem->AdvanceSimulation(dtus);
        }
        if (config.sections.True(1))
            canvas.Simulation(dt);
    }
    CGlobal<CParticleEffectManager> effectmanager(0);
    effectmanager->Update();
}
}

namespace NRadEngine {
void CEngine::SimulationAfter()
{
    const float dt = CGlobal<CClock>::Instance()->TimeDelta();
    if (flags.False(2) && flags.False(8) && IsInitialized()) {
        CGlobal<CPhSystem> phsystem(0);
        phsystem->SimulationAfter();
        if (config.sections.True(1))
            canvas.SimulationAfter(dt);
    }
    if (config.sections.False(1))
        CGlobal<CAnimationSystem>::Instance()->EndFrame();
}
}

namespace NRadEngine {
void CEngine::HeartbeatBefore(CScene *)
{
    CPresence::ProcessDeathLists((unsigned __int64)-1);
    NRadGui::StartFrame();

    CGlobal<CInputDeviceSet> input(0);
    if (config.flags.False(0x80)) {
        if (enablevr) {
            if (input->NumValidMCs() == 0)
                input->Enumerate();
        } else {
            input->Enumerate();
        }
    }
    if (config.flags.True(0x800))
        input->ToolsModeUpdate(displayhandle);
    else if (config.flags.False(0x80))
        input->Update();

    CGRawInterface::DeferredFreeAllocations(0);
    CGlobal<CAnimationSystem>::Instance()->StartFrame();
    CGlobal<CStreamingIOProcessor> ioprocessor(0);
    ioprocessor->Update();
    if (config.sections.False(0x20)) {
        CGlobal<CClock> clock(0);
        if (CGlobal<CClock>::Instance())
            clock->HeartbeatBefore();
    }
}
}

namespace NRadEngine {
void CEngine::Heartbeat() {
    NRadGui::Heartbeat(CGlobal<CClock>::Instance()->TimeDeltaUs());
}
}

namespace NRadEngine {
void CEngine::HeartbeatAfter() { CGRawInterface::DeferredFreeAllocations(0); }
}

namespace NRadEngine {
void CEngine::HeartbeatDebug() {}
}
namespace NRadEngine {
void CEngine::RenderBefore() {
    if (config.sections.False(1))
        return;
    OutputError(CheckForResize(), NWriteLog::eError);
    if (CVR::Initialized())
        CVR::BeginFrame();
    CGS::BeginFrame();
    calledrenderbefore = 1;
}
}

#ifdef LEQ_ANDROID
namespace NRadEngine {
void ReleaseReplacedTextures();  // cgtextureresource_win.cpp
}
#endif
namespace NRadEngine {
void CEngine::Render()
{
    if (config.sections.False(1)) {
        DoRenderOverlapTasks(this);
#ifdef LEQ_ANDROID
        ReleaseReplacedTextures();
#endif
        return;
    }

    CGlobal<CTaskScheduler> scheduler(0);
    if (flags.False(8) && IsInitialized()) {
#ifdef LEQ_ANDROID
        {
            LEQ_ZONE("scene graph");
#endif
        canvas.RenderSceneGraph(root2d, camnode);
#ifdef LEQ_ANDROID
        }
#endif
        CGlobal<CAnimationSystem>::Instance()->EndFrame();
        if (CGlobal<CTaskScheduler>::Instance())
            scheduler->AddTask(RenderOverlapTask, this, 0, &renderoverlapgroup, 0, (unsigned int)-1, (unsigned int)-1, eTaskPriorityNormal,
                               "RenderOverlapTask", 0x800000ff);
        else
            DoRenderOverlapTasks(this);
#ifdef LEQ_ANDROID
        LEQ_ZONE("submit to GPU");
#endif
        canvas.SubmitToGPU();
        CGlobal<CGRenderer> renderer(0);
        renderer->RemoveAllRenderPoolContexts();
    }
    CGlobal<CGSpriteRenderer>::Instance()->RenderFinished();
    if (CVR::Initialized())
        CVR::EndFrame();

    if (CGlobal<CTaskScheduler>::Instance()) {
        CThreadData<CTaskKernel, 0> kernel;
        kernel->SyncOnGroup(&renderoverlapgroup, eTaskGroupSyncGroupOnly, "<sync>");
    }
#ifdef LEQ_ANDROID
    ReleaseReplacedTextures();
#endif
    if (displayhandle && !CSysWindow::UpdateWindow(displayhandle))
        shouldexit = 1;
    if (NRadGui::Hidden() && quitonescape && CSysWindow::GetEscapePressed(displayhandle))
        shouldexit = 1;
    calledrenderbefore = 0;
}
}

namespace NRadEngine {
int CEngine::CheckForResize()
{
    if (config.sections.False(1))
        return 0;

    if (CVR::Initialized())
        CVR::RefreshRTSize();
    if (CGS::DisplayCount() == 0)
        wndmode = eWindowed;

    const unsigned short wasactive = windowactive;
    windowactive = (unsigned short)CSysWindow::IsActive(displayhandle);
    if (flags.False(8) && initialized && enableautomaticresize) {
        if (handlealtenter && CSysWindow::GetAltEnterStatus(displayhandle)) {
            if (wndmode == eWindowed) {
                CQuad rect;
                CSysWindow::AbsoluteWindowExtents(displayhandle, rect);
                const unsigned int displayidx = CGS::DisplayIndexFromRectangle(rect);
                if (displayidx != (unsigned int)-1)
                    CGRenderConfig::SetDisplayIndex(displayidx);
                wndmode = switchtofullscreen ? eFullScreen : eBorderless;
            } else {
                wndmode = eWindowed;
            }
        }

        CQuad extents;
        CSysWindow::WindowExtents(displayhandle, extents);
        const C2Vector size = extents.Diagonal();
        const unsigned __int64 w = (unsigned __int64)size.x;
        const unsigned __int64 h = (unsigned __int64)size.y;
        const EWindowMode twndmode = wndmode;
        if (wndmode == eFullScreen && !windowactive)
            wndmode = eWindowed;
        if (w && h && Canvas().NeedsResize(w, h, wndmode))
            RAD_CHECK_RETURN(Resize(w, h, wndmode));
        wndmode = twndmode;
    }
    if (wndmode == eFullScreen && wasactive && !windowactive)
        CSysWindow::MinimizeWindow(displayhandle);
    return 0;
}
}

namespace NRadEngine {
int CEngine::Capture(CStream &stream, CSymbol64 renderpass, CSymbol64 rendertarget, ECaptureFormat filetype, unsigned __int64 viewport) {
    return canvas.Renderer().Capture(stream, renderpass, rendertarget, viewport, filetype);
}
}

namespace NRadEngine {
int CEngine::GetCapturePath(CFixedStringT<512> &path, CSymbol64 rendertarget, unsigned int usenewcapturepath) {
    canvas.RenderTargetManager().GetCapturePath(path, rendertarget, usenewcapturepath);
    return 0;
}
}

namespace NRadEngine {
int CEngine::GetTargetInfo(CSymbol64 rendertarget, unsigned int &width, unsigned int &height, unsigned int &bpp, unsigned int &fmt) {
    canvas.RenderTargetManager().GetTargetInfo(rendertarget, width, height, bpp, fmt);
    return 0;
}
}

namespace NRadEngine {
int CEngine::LoadLensFlare(CSymbol64 assetid) {
    RAD_RETURN_ON_ERROR(canvas.LoadLensFlare(assetid));
    return 0;
}
}

#include "engine/libs/os/input/csystouchpad.h"
namespace NRadEngine {
unsigned int CTouchPadInputDevice::Valid() const
{
    return index != static_cast<unsigned __int64>(-1) && CSysTouchPad::PortValid(index);
}
}

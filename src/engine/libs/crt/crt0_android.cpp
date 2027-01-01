// Android twin of crt0_win.cpp: base allocators, start and end of the engine. NRadEngine::RADMainCRT is called by port/src/leq_main.cpp.
#include "engine/libs/crt/crt0.h"
#include "engine/libs/essentials/celephantallocator.h"
#include "engine/libs/essentials/cmemory.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/essentials/cmemoryelephant.h"
#include "engine/libs/essentials/cmemorymt.h"
#include "engine/libs/essentials/csharedallocator.h"
#include "engine/libs/os/csysheap.h"
#include "engine/libs/threading/cspinlock.h"
#include "engine/libs/environment/cenvironment.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/os/csysos.h"

namespace NRadEngine {
extern const unsigned __int64 kSystemMemoryWin;
extern const unsigned __int64 kTextureMemoryWin;
extern const unsigned __int64 kResizableTextureHeapWin;
extern const unsigned __int64 kExternalMemoryWin;

static __declspec(align(64)) char kEngineSystemAllocator[sizeof(CElephantAllocator)];
static __declspec(align(64)) char kEngineSystemLock[sizeof(CSpinLock)];
static __declspec(align(64)) char kEnginePagedAllocator[sizeof(CSharedAllocator)];
static __declspec(align(64)) char kEngineTextureAllocator[sizeof(CElephantAllocator)];
static __declspec(align(64)) char kEngineTextureLock[sizeof(CSpinLock)];
static __declspec(align(64)) char kEngineExternalAllocator[sizeof(CElephantAllocator)];
static __declspec(align(64)) char kEngineExternalLock[sizeof(CSpinLock)];

static void InitializeElephant() {
    CMemoryElephant::Initialize(1);
    CMemoryMT::Initialize();
    CMemoryContext::Initialize(CMemoryMT::Interface());
    SElephantHeapSettings settings;
    settings.allowresize = 1;
    SElephantHeapSettings texsettings;
    texsettings.allowresize = kResizableTextureHeapWin ? 1 : 0;
    texsettings.allowoom = kResizableTextureHeapWin ? 0 : 1;
    CMemory::Construct<CSpinLock>(kEngineSystemLock);
    CMemory::Construct<CSpinLock>(kEngineTextureLock);
    CMemory::Construct<CSpinLock>(kEngineExternalLock);
    CAllocator *system = CreateElephantAllocator(kEngineSystemAllocator, kSystemMemoryWin, eSystemHeap, "System", kEngineSystemLock, settings);
    CAllocator *texture = CreateElephantAllocator(kEngineTextureAllocator, kTextureMemoryWin, eGpuHeap, "Texture", kEngineTextureLock, texsettings);
    CAllocator *external = CreateElephantAllocator(kEngineExternalAllocator, kExternalMemoryWin, eSystemHeap, "External", kEngineExternalLock, settings);
    CSharedAllocator *paged = new (kEnginePagedAllocator) CSharedAllocator;
    paged->Initialize(nullptr, nullptr, 0, "Paged", nullptr);
    CAllocator *baseallocators[eNumBaseAllocators] = {system, system, texture, system, external, paged, paged, paged, system, system};
    CMemoryContext::SetBaseAllocators(baseallocators);
}

// Runs before every other constructor of the library: they allocate. There is no end: the process is killed, as Android does it.
class CMemoryConstructor {
public:
    CMemoryConstructor() {
        CSymbol64::Initialize();
        CThreadData<CAllocator, 0>::InitData(0);
        InitializeElephant();
        CGlobal<CEnvironment>::InitData();
        CThreadData<CAllocator, 0>::PushData();
    }
};
static CMemoryConstructor memorysystem __attribute__((init_priority(101)));

extern unsigned int gLoggingInitialized;
__int64 Main(const char *argv);

void CRT0::InitPlatform() {
    gLoggingInitialized = 1;
    CSysOS::Init();
}
void CRT0::Exit(__int64) {
    CSysOS::Shutdown();
    gLoggingInitialized = 0;
}
int RADMainCRT(const char *commandline) {
    CMemoryContext::SetCurrent(&CMemoryContext::System());  // this is not the thread that ran the constructors
    CRT0::Init();
    const __int64 retval = Main(commandline);
    CRT0::Exit(retval);
    return (int)retval;
}
}  // namespace NRadEngine

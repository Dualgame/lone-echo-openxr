#include "engine/libs/audio/wwise/cwwiseengine.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/os/csysheap.h"

namespace NRadEngine {
int CWwiseEngine::ApplyPlatformSettings(::AkPlatformInitSettings &) { return 0; }
}
namespace AK {
void *AllocHook(unsigned __int64 size) { return ::NRadEngine::CGlobal<::NRadEngine::CWwiseEngine, 0>::Instance()->allocator.Alloc(size); }
void FreeHook(void *p) { ::NRadEngine::CGlobal<::NRadEngine::CWwiseEngine, 0>::Instance()->allocator.Free(p); }
void *VirtualAllocHook(void *a, unsigned __int64 size, unsigned RAD_LONG type, unsigned RAD_LONG protect) { return ::NRadEngine::CSysHeap::VAlloc(a, size, type, protect); }
void VirtualFreeHook(void *a, unsigned __int64 size, unsigned RAD_LONG type) { ::NRadEngine::CSysHeap::VFree(a, size, type); }
}

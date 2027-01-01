#pragma once

namespace NRadEngine { struct SGTextureData; }
namespace NRadEngine { enum ETextureFormat : int; }
namespace NRadEngine { enum EMSAAMode : unsigned int; }
namespace NRadEngine { enum EEQAASamples : int; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { struct SGRTAllocator; }
namespace NRadEngine { struct SGTextureBuffer; }
namespace NRadEngine { struct SGDisplay; }
namespace NRadEngine { enum EWindowMode : int; }
namespace NRadEngine { struct SGRenderTarget; }
namespace NRadEngine { struct SGDepthTarget; }
namespace NRadEngine { struct SGReadbackTexture2D; }
namespace NRadEngine { enum ETileMode : int; }
namespace NRadEngine { struct SGReadbackBuffer; }
namespace NRadEngine { struct SGDepthTargetData; }
namespace NRadEngine { struct SGBufferInput; }
namespace NRadEngine { struct SGTextureOutput; }
namespace NRadEngine { struct SGBufferOutput; }
namespace NRadEngine { struct SGIndirectArgs; }
namespace NRadEngine { struct SGDrawIndirectInit; }
namespace NRadEngine { struct SGDrawIndexedIndirectInit; }
namespace NRadEngine { struct SGDispatchIndirectInit; }
namespace NRadEngine { struct SGBuffer; }
namespace NRadEngine {
class CGSurfaceManager {
public:
    static void CreateTexture2D(::NRadEngine::SGTextureData &, unsigned __int64, unsigned __int64, unsigned __int64 &, ::NRadEngine::ETextureFormat, unsigned __int64, unsigned int, unsigned int, unsigned int, unsigned __int64, unsigned int, unsigned int, ::NRadEngine::EMSAAMode, ::NRadEngine::EEQAASamples, unsigned int, ::NRadEngine::CAllocator &, const void *, const char *);
    static void CreateTexture2D(::NRadEngine::SGTextureData &, unsigned __int64, unsigned __int64, unsigned __int64 &, ::NRadEngine::ETextureFormat, unsigned __int64, unsigned int, unsigned __int64, unsigned int, unsigned int, ::NRadEngine::EMSAAMode, ::NRadEngine::EEQAASamples, unsigned int, ::NRadEngine::SGRTAllocator &, const char *);
    static void CreateStagingTexture(::NRadEngine::SGTextureBuffer &, unsigned __int64, unsigned __int64, ::NRadEngine::ETextureFormat, ::NRadEngine::CAllocator &);
    static void CreateTexture3D(::NRadEngine::SGTextureData &, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64 &, unsigned __int64, ::NRadEngine::ETextureFormat, unsigned int, unsigned int, unsigned int, unsigned int, ::NRadEngine::CAllocator &, const void *, const char *);
    static void CreateTexture3D(::NRadEngine::SGTextureData &, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64 &, unsigned __int64, ::NRadEngine::ETextureFormat, unsigned int, unsigned int, ::NRadEngine::SGRTAllocator &, const char *);
    static void CreateTexture2DArraySlices(const ::NRadEngine::SGTextureData &, ::NRadEngine::SGTextureData *, unsigned __int64, const char *);
    static void CloneTex2DDescriptor(::NRadEngine::SGTextureData &, const ::NRadEngine::SGTextureData &, const char *);
    static ::NRadEngine::SGDisplay CreateDisplay(int *, unsigned __int64 &, unsigned __int64 &, unsigned __int64 &, ::NRadEngine::ETextureFormat, ::NRadEngine::EWindowMode);
    static ::NRadEngine::SGRenderTarget CreateRenderTargetFromTexture(const ::NRadEngine::SGTextureData &, ::NRadEngine::ETextureFormat, ::NRadEngine::EMSAAMode, ::NRadEngine::EEQAASamples, const char *);
    static void CreateRenderTargetArrayFromTexture(const ::NRadEngine::SGTextureData &, ::NRadEngine::ETextureFormat, ::NRadEngine::EMSAAMode, ::NRadEngine::EEQAASamples, ::NRadEngine::SGRenderTarget * const, const char *);
    static ::NRadEngine::SGRenderTarget CreateRenderTargetFromDisplay(const ::NRadEngine::SGDisplay &, unsigned __int64, ::NRadEngine::ETextureFormat, const char *);
    static ::NRadEngine::SGRenderTarget CreateRenderTargetFromDepthTarget(const ::NRadEngine::SGDepthTarget &);
    static ::NRadEngine::SGReadbackTexture2D CreateReadbackTexture2D(unsigned __int64, unsigned __int64, unsigned int &, ::NRadEngine::ETextureFormat, ::NRadEngine::ETileMode, const char *);
    static ::NRadEngine::SGReadbackBuffer CreateReadbackBuffer(unsigned __int64, const char *);
    static ::NRadEngine::SGDepthTargetData CreateDepthBuffer(unsigned __int64, unsigned __int64, unsigned __int64, ::NRadEngine::SGTextureData &, ::NRadEngine::SGTextureData &, ::NRadEngine::SGBufferInput &, ::NRadEngine::SGDepthTargetData *, unsigned __int64 &, ::NRadEngine::ETextureFormat, unsigned int, unsigned int, unsigned int, unsigned int, ::NRadEngine::EMSAAMode, ::NRadEngine::SGRTAllocator &, const char *);
    static void CreateDepthBufferArraySlices(::NRadEngine::SGDepthTargetData, ::NRadEngine::SGDepthTargetData * const, const char *);
    static void ResizeDisplay(::NRadEngine::SGDisplay &, unsigned __int64 &, unsigned __int64 &, unsigned __int64 &, unsigned __int64 &, ::NRadEngine::ETextureFormat, ::NRadEngine::EWindowMode, int *);
    static void SetDisplayFlipMargins(::NRadEngine::SGDisplay &, unsigned __int64, unsigned __int64);
    static void DestroyTexture(::NRadEngine::SGTextureData &, unsigned int, unsigned int);
    static void DestroyStagingTexture(::NRadEngine::SGTextureBuffer &);
    static void DestroyDisplay(::NRadEngine::SGDisplay &);
    static void DestroyRenderTarget(::NRadEngine::SGRenderTarget &);
    static void DestroyDepthBuffer(::NRadEngine::SGDepthTargetData &);
    static void DestroyDepthBuffer(::NRadEngine::SGDepthTargetData &, ::NRadEngine::SGDepthTargetData * const, ::NRadEngine::SGBufferInput &, unsigned int);
    static void DestroyReadbackTexture(::NRadEngine::SGReadbackTexture2D &);
    static void DestroyReadbackBuffer(::NRadEngine::SGReadbackBuffer &);
    static void DestroyOutputTexture(::NRadEngine::SGTextureOutput &);
    static void DestroyBufferInput(::NRadEngine::SGBufferInput &);
    static void DestroyBufferOutput(::NRadEngine::SGBufferOutput &);
    static void *Lock(const ::NRadEngine::SGTextureBuffer &, unsigned int &);
    static void *Lock(::NRadEngine::SGReadbackTexture2D &, unsigned int &);
    static void *Lock(const ::NRadEngine::SGReadbackBuffer &);
    static void Unlock(const ::NRadEngine::SGTextureBuffer &);
    static void Unlock(::NRadEngine::SGReadbackTexture2D &);
    static void Unlock(const ::NRadEngine::SGReadbackBuffer &);
    static unsigned __int64 PresentDisplay(::NRadEngine::SGDisplay &, unsigned __int64, ::NRadEngine::EWindowMode);
    static unsigned int GetTextureFormatSize(::NRadEngine::ETextureFormat);
    static void CopyImageToTarget(::NRadEngine::SGRenderTarget, const char *);
    static ::NRadEngine::SGTextureData CreateCubeTexture(unsigned __int64, ::NRadEngine::ETextureFormat, unsigned __int64, const void *, unsigned __int64 &, unsigned __int64, unsigned int, ::NRadEngine::CAllocator &, const char *);
    static ::NRadEngine::SGTextureOutput CreateOutputTexture(::NRadEngine::SGTextureData, ::NRadEngine::ETextureFormat, const char *);
    static ::NRadEngine::SGIndirectArgs CreateIndirectArgs(unsigned __int64, unsigned int, unsigned int, ::NRadEngine::CAllocator &, const void *, const char *);
    static ::NRadEngine::SGIndirectArgs CreateDrawIndirectArgs(unsigned int, unsigned int, ::NRadEngine::CAllocator &, const ::NRadEngine::SGDrawIndirectInit *, unsigned int, const char *);
    static ::NRadEngine::SGIndirectArgs CreateDrawIndexedIndirectArgs(unsigned int, unsigned int, ::NRadEngine::CAllocator &, const ::NRadEngine::SGDrawIndexedIndirectInit *, unsigned int, const char *);
    static ::NRadEngine::SGIndirectArgs CreateDispatchIndirectArgs(unsigned int, unsigned int, ::NRadEngine::CAllocator &, const ::NRadEngine::SGDispatchIndirectInit *, unsigned int, const char *);
    static ::NRadEngine::SGBufferInput CreateBufferInputFromIndirectArgs(const ::NRadEngine::SGIndirectArgs &);
    static ::NRadEngine::SGBufferOutput CreateBufferOutputFromIndirectArgs(const ::NRadEngine::SGIndirectArgs &);
    static void DestroyIndirectArgs(::NRadEngine::SGIndirectArgs &);
    static ::NRadEngine::SGBuffer CreateConstantBuffer(unsigned __int64, ::NRadEngine::CAllocator &);
    static void DestroyConstantBuffer(::NRadEngine::SGBuffer &, ::NRadEngine::CAllocator &);
#ifndef LEQ_ANDROID  // the Vulkan twins (leq_backend.h)
    static void CreateTexture2D_Vk(::NRadEngine::SGTextureData &, unsigned __int64, unsigned __int64, unsigned __int64 &, ::NRadEngine::ETextureFormat, unsigned __int64, unsigned int, unsigned int, unsigned int, unsigned __int64, unsigned int, unsigned int, ::NRadEngine::EMSAAMode, ::NRadEngine::EEQAASamples, unsigned int, ::NRadEngine::CAllocator &, const void *, const char *);
    static void CreateTexture2D_Vk(::NRadEngine::SGTextureData &, unsigned __int64, unsigned __int64, unsigned __int64 &, ::NRadEngine::ETextureFormat, unsigned __int64, unsigned int, unsigned __int64, unsigned int, unsigned int, ::NRadEngine::EMSAAMode, ::NRadEngine::EEQAASamples, unsigned int, ::NRadEngine::SGRTAllocator &, const char *);
    static void CreateStagingTexture_Vk(::NRadEngine::SGTextureBuffer &, unsigned __int64, unsigned __int64, ::NRadEngine::ETextureFormat, ::NRadEngine::CAllocator &);
    static void CreateTexture3D_Vk(::NRadEngine::SGTextureData &, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64 &, unsigned __int64, ::NRadEngine::ETextureFormat, unsigned int, unsigned int, unsigned int, unsigned int, ::NRadEngine::CAllocator &, const void *, const char *);
    static void CreateTexture3D_Vk(::NRadEngine::SGTextureData &, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64 &, unsigned __int64, ::NRadEngine::ETextureFormat, unsigned int, unsigned int, ::NRadEngine::SGRTAllocator &, const char *);
    static void CreateTexture2DArraySlices_Vk(const ::NRadEngine::SGTextureData &, ::NRadEngine::SGTextureData *, unsigned __int64, const char *);
    static void CloneTex2DDescriptor_Vk(::NRadEngine::SGTextureData &, const ::NRadEngine::SGTextureData &, const char *);
    static ::NRadEngine::SGDisplay CreateDisplay_Vk(int *, unsigned __int64 &, unsigned __int64 &, unsigned __int64 &, ::NRadEngine::ETextureFormat, ::NRadEngine::EWindowMode);
    static ::NRadEngine::SGRenderTarget CreateRenderTargetFromTexture_Vk(const ::NRadEngine::SGTextureData &, ::NRadEngine::ETextureFormat, ::NRadEngine::EMSAAMode, ::NRadEngine::EEQAASamples, const char *);
    static void CreateRenderTargetArrayFromTexture_Vk(const ::NRadEngine::SGTextureData &, ::NRadEngine::ETextureFormat, ::NRadEngine::EMSAAMode, ::NRadEngine::EEQAASamples, ::NRadEngine::SGRenderTarget * const, const char *);
    static ::NRadEngine::SGRenderTarget CreateRenderTargetFromDisplay_Vk(const ::NRadEngine::SGDisplay &, unsigned __int64, ::NRadEngine::ETextureFormat, const char *);
    static ::NRadEngine::SGRenderTarget CreateRenderTargetFromDepthTarget_Vk(const ::NRadEngine::SGDepthTarget &);
    static ::NRadEngine::SGReadbackTexture2D CreateReadbackTexture2D_Vk(unsigned __int64, unsigned __int64, unsigned int &, ::NRadEngine::ETextureFormat, ::NRadEngine::ETileMode, const char *);
    static ::NRadEngine::SGReadbackBuffer CreateReadbackBuffer_Vk(unsigned __int64, const char *);
    static ::NRadEngine::SGDepthTargetData CreateDepthBuffer_Vk(unsigned __int64, unsigned __int64, unsigned __int64, ::NRadEngine::SGTextureData &, ::NRadEngine::SGTextureData &, ::NRadEngine::SGBufferInput &, ::NRadEngine::SGDepthTargetData *, unsigned __int64 &, ::NRadEngine::ETextureFormat, unsigned int, unsigned int, unsigned int, unsigned int, ::NRadEngine::EMSAAMode, ::NRadEngine::SGRTAllocator &, const char *);
    static void CreateDepthBufferArraySlices_Vk(::NRadEngine::SGDepthTargetData, ::NRadEngine::SGDepthTargetData * const, const char *);
    static void ResizeDisplay_Vk(::NRadEngine::SGDisplay &, unsigned __int64 &, unsigned __int64 &, unsigned __int64 &, unsigned __int64 &, ::NRadEngine::ETextureFormat, ::NRadEngine::EWindowMode, int *);
    static void DestroyTexture_Vk(::NRadEngine::SGTextureData &, unsigned int, unsigned int);
    static void DestroyStagingTexture_Vk(::NRadEngine::SGTextureBuffer &);
    static void DestroyDisplay_Vk(::NRadEngine::SGDisplay &);
    static void DestroyRenderTarget_Vk(::NRadEngine::SGRenderTarget &);
    static void DestroyDepthBuffer_Vk(::NRadEngine::SGDepthTargetData &);
    static void DestroyDepthBuffer_Vk(::NRadEngine::SGDepthTargetData &, ::NRadEngine::SGDepthTargetData * const, ::NRadEngine::SGBufferInput &, unsigned int);
    static void DestroyReadbackTexture_Vk(::NRadEngine::SGReadbackTexture2D &);
    static void DestroyReadbackBuffer_Vk(::NRadEngine::SGReadbackBuffer &);
    static void DestroyOutputTexture_Vk(::NRadEngine::SGTextureOutput &);
    static void DestroyBufferOutput_Vk(::NRadEngine::SGBufferOutput &);
    static void *Lock_Vk(const ::NRadEngine::SGTextureBuffer &, unsigned int &);
    static void *Lock_Vk(::NRadEngine::SGReadbackTexture2D &, unsigned int &);
    static void *Lock_Vk(const ::NRadEngine::SGReadbackBuffer &);
    static void Unlock_Vk(const ::NRadEngine::SGTextureBuffer &);
    static void Unlock_Vk(::NRadEngine::SGReadbackTexture2D &);
    static void Unlock_Vk(const ::NRadEngine::SGReadbackBuffer &);
    static unsigned __int64 PresentDisplay_Vk(::NRadEngine::SGDisplay &, unsigned __int64, ::NRadEngine::EWindowMode);
    static unsigned int GetTextureFormatSize_Vk(::NRadEngine::ETextureFormat);
    static void CopyImageToTarget_Vk(::NRadEngine::SGRenderTarget, const char *);
    static ::NRadEngine::SGTextureData CreateCubeTexture_Vk(unsigned __int64, ::NRadEngine::ETextureFormat, unsigned __int64, const void *, unsigned __int64 &, unsigned __int64, unsigned int, ::NRadEngine::CAllocator &, const char *);
    static ::NRadEngine::SGTextureOutput CreateOutputTexture_Vk(::NRadEngine::SGTextureData, ::NRadEngine::ETextureFormat, const char *);
    static ::NRadEngine::SGIndirectArgs CreateIndirectArgs_Vk(unsigned __int64, unsigned int, unsigned int, ::NRadEngine::CAllocator &, const void *, const char *);
    static ::NRadEngine::SGBufferOutput CreateBufferOutputFromIndirectArgs_Vk(const ::NRadEngine::SGIndirectArgs &);
    static void DestroyIndirectArgs_Vk(::NRadEngine::SGIndirectArgs &);
#endif
};
}
static_assert(sizeof(::NRadEngine::CGSurfaceManager) == 1, "sizeof NRadEngine::CGSurfaceManager");

#include "engine/libs/gs/gstypes.h"
#include "engine/libs/gs/gstypes_win7.h"
namespace NRadEngine {
inline SGIndirectArgs CGSurfaceManager::CreateDispatchIndirectArgs(unsigned int a0, unsigned int a1, CAllocator &allocator, const SGDispatchIndirectInit *init, unsigned int count, const char *name) {
    return CreateIndirectArgs(count * sizeof(SGDispatchIndirectInit), a0, a1, allocator, init, name);
}
}

namespace NRadEngine {
inline SGIndirectArgs CGSurfaceManager::CreateDrawIndirectArgs(unsigned int a0, unsigned int a1, CAllocator &allocator, const SGDrawIndirectInit *init, unsigned int count, const char *name) {
    return CreateIndirectArgs(count * sizeof(SGDrawIndirectInit), a0, a1, allocator, init, name);
}
inline SGIndirectArgs CGSurfaceManager::CreateDrawIndexedIndirectArgs(unsigned int a0, unsigned int a1, CAllocator &allocator, const SGDrawIndexedIndirectInit *init, unsigned int count, const char *name) {
    return CreateIndirectArgs(count * sizeof(SGDrawIndexedIndirectInit), a0, a1, allocator, init, name);
}
}

inline void NRadEngine::CGSurfaceManager::SetDisplayFlipMargins(::NRadEngine::SGDisplay &, unsigned __int64, unsigned __int64) {}

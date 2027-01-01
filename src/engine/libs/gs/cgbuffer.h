#ifdef LEQ_ANDROID
#include "leq_draws.h"
#endif

#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/gs/gstypes.h"
#include "engine/libs/gs/gstypes_win7.h"
#include <stddef.h>
namespace NRadEngine { struct SGStructuredBufferInit; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { struct SGTypedBufferInit; }
namespace NRadEngine { struct SGByteAddressBufferInit; }
namespace NRadEngine { struct SGConstantBufferInit; }
namespace NRadEngine { struct SGVertexBufferInit; }
namespace NRadEngine { struct SGIndexBufferInit; }
namespace NRadEngine { struct SGThreadContext; }
namespace NRadEngine { class CGSComputeContext; }
namespace NRadEngine { struct SGBufferInput; }
namespace NRadEngine { enum ETextureFormat : int; }
namespace NRadEngine { enum EBufferLifetime : int; }
namespace NRadEngine { enum EIndexBufferType : int; }
namespace NRadEngine { struct SGBuffer; }
namespace NRadEngine { struct SGBufferOutput; }
namespace NRadEngine { struct SGVertexBuffer; }
namespace NRadEngine { struct SGIndexBuffer; }
namespace NRadEngine {
enum ESwizzleSize : int { eSwizzleSize2 = 0, eSwizzleSize4 = 1, eSwizzleSize8 = 2, eSwizzleSize16 = 3, eSwizzleSizeNone = 4, kNumSwizzleSizes = 4 };
}
namespace NRadEngine {
enum ESwizzleStride : int { eSwizzleStride8 = 0, eSwizzleStride16 = 1, eSwizzleStride32 = 2, eSwizzleStride64 = 3, eSwizzleStrideNone = 4, kNumSwizzleStrides = 4 };
}
namespace NRadEngine {
enum EUpdateFrequency : int { eUpdatePerFrame = 0, eUpdatePerView = 1, eUpdatePerPass = 2, eUpdatePerDraw = 3, eUpdateDynamicSH = 4, eUpdateShadows = 5, eUpdateReflectionProbes = 6, kNumUpdateFrequencies = 7 };
}
namespace NRadEngine {
enum EBufferLifetime : int { ePersistent = 0, eTemporary = 1 };
}
namespace NRadEngine {
struct SGStructuredBufferInit {
public:
    unsigned __int64 stride;
    unsigned __int64 numelements;
    ::NRadEngine::ESwizzleSize swizzlesize;
    ::NRadEngine::ESwizzleStride swizzlestride;
    unsigned int dynamic;
    ::NRadEngine::EBufferLifetime lifetime;
    unsigned int computetarget;
    unsigned int appendconsume;
    unsigned int usecounter;
    unsigned int gpuwritable;
    unsigned int attach;
    void *data;
    const char * name;
    SGStructuredBufferInit();
    SGStructuredBufferInit(void *, unsigned __int64, unsigned __int64, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, const char *);
};
}
static_assert(sizeof(::NRadEngine::SGStructuredBufferInit) == 72, "sizeof NRadEngine::SGStructuredBufferInit");
static_assert(offsetof(::NRadEngine::SGStructuredBufferInit, stride) == 0, "offsetof NRadEngine::SGStructuredBufferInit::stride");
static_assert(offsetof(::NRadEngine::SGStructuredBufferInit, numelements) == 8, "offsetof NRadEngine::SGStructuredBufferInit::numelements");
static_assert(offsetof(::NRadEngine::SGStructuredBufferInit, swizzlesize) == 16, "offsetof NRadEngine::SGStructuredBufferInit::swizzlesize");
static_assert(offsetof(::NRadEngine::SGStructuredBufferInit, swizzlestride) == 20, "offsetof NRadEngine::SGStructuredBufferInit::swizzlestride");
static_assert(offsetof(::NRadEngine::SGStructuredBufferInit, dynamic) == 24, "offsetof NRadEngine::SGStructuredBufferInit::dynamic");
static_assert(offsetof(::NRadEngine::SGStructuredBufferInit, lifetime) == 28, "offsetof NRadEngine::SGStructuredBufferInit::lifetime");
static_assert(offsetof(::NRadEngine::SGStructuredBufferInit, computetarget) == 32, "offsetof NRadEngine::SGStructuredBufferInit::computetarget");
static_assert(offsetof(::NRadEngine::SGStructuredBufferInit, appendconsume) == 36, "offsetof NRadEngine::SGStructuredBufferInit::appendconsume");
static_assert(offsetof(::NRadEngine::SGStructuredBufferInit, usecounter) == 40, "offsetof NRadEngine::SGStructuredBufferInit::usecounter");
static_assert(offsetof(::NRadEngine::SGStructuredBufferInit, gpuwritable) == 44, "offsetof NRadEngine::SGStructuredBufferInit::gpuwritable");
static_assert(offsetof(::NRadEngine::SGStructuredBufferInit, attach) == 48, "offsetof NRadEngine::SGStructuredBufferInit::attach");
static_assert(offsetof(::NRadEngine::SGStructuredBufferInit, data) == 56, "offsetof NRadEngine::SGStructuredBufferInit::data");
static_assert(offsetof(::NRadEngine::SGStructuredBufferInit, name) == 64, "offsetof NRadEngine::SGStructuredBufferInit::name");
namespace NRadEngine {
struct SGTypedBufferInit {
public:
    unsigned __int64 numelements;
    ::NRadEngine::ESwizzleSize swizzlesize;
    ::NRadEngine::ESwizzleStride swizzlestride;
    ::NRadEngine::ETextureFormat format;
    unsigned int dynamic;
    ::NRadEngine::EBufferLifetime lifetime;
    unsigned int computetarget;
    unsigned int gpuwritable;
    unsigned int attach;
    void *data;
    const char * name;
    SGTypedBufferInit();
};
}
static_assert(sizeof(::NRadEngine::SGTypedBufferInit) == 56, "sizeof NRadEngine::SGTypedBufferInit");
static_assert(offsetof(::NRadEngine::SGTypedBufferInit, numelements) == 0, "offsetof NRadEngine::SGTypedBufferInit::numelements");
static_assert(offsetof(::NRadEngine::SGTypedBufferInit, swizzlesize) == 8, "offsetof NRadEngine::SGTypedBufferInit::swizzlesize");
static_assert(offsetof(::NRadEngine::SGTypedBufferInit, swizzlestride) == 12, "offsetof NRadEngine::SGTypedBufferInit::swizzlestride");
static_assert(offsetof(::NRadEngine::SGTypedBufferInit, format) == 16, "offsetof NRadEngine::SGTypedBufferInit::format");
static_assert(offsetof(::NRadEngine::SGTypedBufferInit, dynamic) == 20, "offsetof NRadEngine::SGTypedBufferInit::dynamic");
static_assert(offsetof(::NRadEngine::SGTypedBufferInit, lifetime) == 24, "offsetof NRadEngine::SGTypedBufferInit::lifetime");
static_assert(offsetof(::NRadEngine::SGTypedBufferInit, computetarget) == 28, "offsetof NRadEngine::SGTypedBufferInit::computetarget");
static_assert(offsetof(::NRadEngine::SGTypedBufferInit, gpuwritable) == 32, "offsetof NRadEngine::SGTypedBufferInit::gpuwritable");
static_assert(offsetof(::NRadEngine::SGTypedBufferInit, attach) == 36, "offsetof NRadEngine::SGTypedBufferInit::attach");
static_assert(offsetof(::NRadEngine::SGTypedBufferInit, data) == 40, "offsetof NRadEngine::SGTypedBufferInit::data");
static_assert(offsetof(::NRadEngine::SGTypedBufferInit, name) == 48, "offsetof NRadEngine::SGTypedBufferInit::name");
namespace NRadEngine {
struct SGByteAddressBufferInit {
public:
    unsigned __int64 numelements;
    ::NRadEngine::ESwizzleSize swizzlesize;
    ::NRadEngine::ESwizzleStride swizzlestride;
    unsigned int dynamic;
    ::NRadEngine::EBufferLifetime lifetime;
    unsigned int computetarget;
    unsigned int gpuwritable;
    unsigned int attach;
    void *data;
    const char * name;
    SGByteAddressBufferInit();
};
}
static_assert(sizeof(::NRadEngine::SGByteAddressBufferInit) == 56, "sizeof NRadEngine::SGByteAddressBufferInit");
static_assert(offsetof(::NRadEngine::SGByteAddressBufferInit, numelements) == 0, "offsetof NRadEngine::SGByteAddressBufferInit::numelements");
static_assert(offsetof(::NRadEngine::SGByteAddressBufferInit, swizzlesize) == 8, "offsetof NRadEngine::SGByteAddressBufferInit::swizzlesize");
static_assert(offsetof(::NRadEngine::SGByteAddressBufferInit, swizzlestride) == 12, "offsetof NRadEngine::SGByteAddressBufferInit::swizzlestride");
static_assert(offsetof(::NRadEngine::SGByteAddressBufferInit, dynamic) == 16, "offsetof NRadEngine::SGByteAddressBufferInit::dynamic");
static_assert(offsetof(::NRadEngine::SGByteAddressBufferInit, lifetime) == 20, "offsetof NRadEngine::SGByteAddressBufferInit::lifetime");
static_assert(offsetof(::NRadEngine::SGByteAddressBufferInit, computetarget) == 24, "offsetof NRadEngine::SGByteAddressBufferInit::computetarget");
static_assert(offsetof(::NRadEngine::SGByteAddressBufferInit, gpuwritable) == 28, "offsetof NRadEngine::SGByteAddressBufferInit::gpuwritable");
static_assert(offsetof(::NRadEngine::SGByteAddressBufferInit, attach) == 32, "offsetof NRadEngine::SGByteAddressBufferInit::attach");
static_assert(offsetof(::NRadEngine::SGByteAddressBufferInit, data) == 40, "offsetof NRadEngine::SGByteAddressBufferInit::data");
static_assert(offsetof(::NRadEngine::SGByteAddressBufferInit, name) == 48, "offsetof NRadEngine::SGByteAddressBufferInit::name");
namespace NRadEngine {
struct SGConstantBufferInit {
public:
    unsigned __int64 size;
    unsigned int dynamic;
    ::NRadEngine::EBufferLifetime lifetime;
    unsigned int computetarget;
    unsigned int gpuwritable;
    unsigned int slot;
    unsigned int attach;
    void *data;
    const char * name;
    SGConstantBufferInit();
};
}
static_assert(sizeof(::NRadEngine::SGConstantBufferInit) == 48, "sizeof NRadEngine::SGConstantBufferInit");
static_assert(offsetof(::NRadEngine::SGConstantBufferInit, size) == 0, "offsetof NRadEngine::SGConstantBufferInit::size");
static_assert(offsetof(::NRadEngine::SGConstantBufferInit, dynamic) == 8, "offsetof NRadEngine::SGConstantBufferInit::dynamic");
static_assert(offsetof(::NRadEngine::SGConstantBufferInit, lifetime) == 12, "offsetof NRadEngine::SGConstantBufferInit::lifetime");
static_assert(offsetof(::NRadEngine::SGConstantBufferInit, computetarget) == 16, "offsetof NRadEngine::SGConstantBufferInit::computetarget");
static_assert(offsetof(::NRadEngine::SGConstantBufferInit, gpuwritable) == 20, "offsetof NRadEngine::SGConstantBufferInit::gpuwritable");
static_assert(offsetof(::NRadEngine::SGConstantBufferInit, slot) == 24, "offsetof NRadEngine::SGConstantBufferInit::slot");
static_assert(offsetof(::NRadEngine::SGConstantBufferInit, attach) == 28, "offsetof NRadEngine::SGConstantBufferInit::attach");
static_assert(offsetof(::NRadEngine::SGConstantBufferInit, data) == 32, "offsetof NRadEngine::SGConstantBufferInit::data");
static_assert(offsetof(::NRadEngine::SGConstantBufferInit, name) == 40, "offsetof NRadEngine::SGConstantBufferInit::name");
namespace NRadEngine {
struct SGVertexBufferInit {
public:
    unsigned __int64 size;
    unsigned int dynamic;
    ::NRadEngine::EBufferLifetime lifetime;
    unsigned int computetarget;
    unsigned int gpuwritable;
    unsigned int attach;
    void *data;
    const char * name;
    SGVertexBufferInit();
};
}
static_assert(sizeof(::NRadEngine::SGVertexBufferInit) == 48, "sizeof NRadEngine::SGVertexBufferInit");
static_assert(offsetof(::NRadEngine::SGVertexBufferInit, size) == 0, "offsetof NRadEngine::SGVertexBufferInit::size");
static_assert(offsetof(::NRadEngine::SGVertexBufferInit, dynamic) == 8, "offsetof NRadEngine::SGVertexBufferInit::dynamic");
static_assert(offsetof(::NRadEngine::SGVertexBufferInit, lifetime) == 12, "offsetof NRadEngine::SGVertexBufferInit::lifetime");
static_assert(offsetof(::NRadEngine::SGVertexBufferInit, computetarget) == 16, "offsetof NRadEngine::SGVertexBufferInit::computetarget");
static_assert(offsetof(::NRadEngine::SGVertexBufferInit, gpuwritable) == 20, "offsetof NRadEngine::SGVertexBufferInit::gpuwritable");
static_assert(offsetof(::NRadEngine::SGVertexBufferInit, attach) == 24, "offsetof NRadEngine::SGVertexBufferInit::attach");
static_assert(offsetof(::NRadEngine::SGVertexBufferInit, data) == 32, "offsetof NRadEngine::SGVertexBufferInit::data");
static_assert(offsetof(::NRadEngine::SGVertexBufferInit, name) == 40, "offsetof NRadEngine::SGVertexBufferInit::name");
namespace NRadEngine {
struct SGIndexBufferInit {
public:
    unsigned __int64 numelements;
    ::NRadEngine::EIndexBufferType ibtype;
    unsigned int dynamic;
    ::NRadEngine::EBufferLifetime lifetime;
    unsigned int computetarget;
    unsigned int gpuwritable;
    unsigned int attach;
    void *data;
    const char * name;
    SGIndexBufferInit();
};
}
static_assert(sizeof(::NRadEngine::SGIndexBufferInit) == 48, "sizeof NRadEngine::SGIndexBufferInit");
static_assert(offsetof(::NRadEngine::SGIndexBufferInit, numelements) == 0, "offsetof NRadEngine::SGIndexBufferInit::numelements");
static_assert(offsetof(::NRadEngine::SGIndexBufferInit, ibtype) == 8, "offsetof NRadEngine::SGIndexBufferInit::ibtype");
static_assert(offsetof(::NRadEngine::SGIndexBufferInit, dynamic) == 12, "offsetof NRadEngine::SGIndexBufferInit::dynamic");
static_assert(offsetof(::NRadEngine::SGIndexBufferInit, lifetime) == 16, "offsetof NRadEngine::SGIndexBufferInit::lifetime");
static_assert(offsetof(::NRadEngine::SGIndexBufferInit, computetarget) == 20, "offsetof NRadEngine::SGIndexBufferInit::computetarget");
static_assert(offsetof(::NRadEngine::SGIndexBufferInit, gpuwritable) == 24, "offsetof NRadEngine::SGIndexBufferInit::gpuwritable");
static_assert(offsetof(::NRadEngine::SGIndexBufferInit, attach) == 28, "offsetof NRadEngine::SGIndexBufferInit::attach");
static_assert(offsetof(::NRadEngine::SGIndexBufferInit, data) == 32, "offsetof NRadEngine::SGIndexBufferInit::data");
static_assert(offsetof(::NRadEngine::SGIndexBufferInit, name) == 40, "offsetof NRadEngine::SGIndexBufferInit::name");
namespace NRadEngine {
class CGBuffer {
public:
    enum EBufferType : unsigned char { eStructuredBuffer = 0, eTypedBuffer = 1, eByteAddressBuffer = 2, eConstantBuffer = 3, eVertexBuffer = 4, eIndexBuffer = 5, kNumBufferTypes = 6, eInvalidBufferType = 6 };
    ::NRadEngine::SGBufferOutput bufferoutput;
    ::NRadEngine::SGBuffer buffer;
    ::NRadEngine::SGBufferInput bufferinput;
    void *addr;
    unsigned int numelements;
    unsigned short stride;
    unsigned char bufferidx;
    ::NRadEngine::CFlagsT<unsigned char,1> flags;
    unsigned char format;
    unsigned char cbslot;
    unsigned char buffertype;
    unsigned char swizzlesize;
    unsigned char swizzlestride;
    unsigned char padding[3];
protected:
    void CleanupResources();
public:
    CGBuffer() : addr(0), numelements(0), stride(0), bufferidx(0), flags(0), format(0x43), cbslot(0), buffertype(eInvalidBufferType),
          swizzlesize(4), swizzlestride(4), padding()
    {
    }
    ~CGBuffer();
    void Initialize(const ::NRadEngine::SGStructuredBufferInit &, ::NRadEngine::CAllocator &);
    void Initialize(const ::NRadEngine::SGTypedBufferInit &, ::NRadEngine::CAllocator &);
    void Initialize(const ::NRadEngine::SGByteAddressBufferInit &, ::NRadEngine::CAllocator &);
    void Initialize(const ::NRadEngine::SGConstantBufferInit &, ::NRadEngine::CAllocator &);
    void Initialize(const ::NRadEngine::SGVertexBufferInit &, ::NRadEngine::CAllocator &);
    void Initialize(const ::NRadEngine::SGIndexBufferInit &, ::NRadEngine::CAllocator &);
    void Shutdown();
    void BeforeResize();
    void Resize(unsigned int, const char *);
    void *Map();
    void Unmap();
    void MapAndSetData(const void *data, unsigned __int64 size) {
        RAD_ASSERT(size > 0 && data != nullptr);
        RAD_ASSERT(size <= Size());
        void *mapped = Map();
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawUpdate(size);
#endif
        CMemory::Copy(mapped, data, size);
        Unmap();
    }
    void UpdateMappedData(const void *, unsigned __int64, unsigned __int64);
    void UpdateGPUWritableData(const void *, unsigned __int64, unsigned __int64);
    void ConstantBufferBind(::NRadEngine::SGThreadContext &, unsigned int) const;
    void ConstantBufferBind(::NRadEngine::CGSComputeContext &) const;
    ::NRadEngine::SGBufferInput CreateSubView(unsigned __int64, unsigned __int64) const;
    unsigned int IsValid() const;
    unsigned __int64 NumElements() const;
    unsigned __int64 Stride() const;
    unsigned __int64 Size() const;
    unsigned int ConstantBufferSlot() const;
    ::NRadEngine::ETextureFormat Format() const;
    ::NRadEngine::CGBuffer::EBufferType Type() const;
    ::NRadEngine::EBufferLifetime Lifetime() const;
    unsigned int GPUWritable() const;
    ::NRadEngine::EIndexBufferType IndexBufferType() const;
    unsigned int Dynamic() const;
    const ::NRadEngine::SGBuffer & Buffer() const;
    const ::NRadEngine::SGBufferInput & BufferInput() const;
    const ::NRadEngine::SGBufferInput & BufferInputUnsafe() const;
    const ::NRadEngine::SGBufferOutput & BufferOutput() const;
    ::NRadEngine::SGVertexBuffer VertexBuffer() const;
    ::NRadEngine::SGIndexBuffer IndexBuffer() const;
    template <class T0> void MapAndSetData(const T0 &data) { MapAndSetData(&data, sizeof(T0)); }
    template <class T0> T0 *Map() { return static_cast<T0 *>(Map()); }
#ifndef LEQ_ANDROID  // the Vulkan twins (leq_backend.h)
protected:
    void CleanupResources_Vk();
public:
    void Initialize_Vk(const ::NRadEngine::SGStructuredBufferInit &, ::NRadEngine::CAllocator &);
    void Initialize_Vk(const ::NRadEngine::SGTypedBufferInit &, ::NRadEngine::CAllocator &);
    void Initialize_Vk(const ::NRadEngine::SGByteAddressBufferInit &, ::NRadEngine::CAllocator &);
    void Initialize_Vk(const ::NRadEngine::SGConstantBufferInit &, ::NRadEngine::CAllocator &);
    void Initialize_Vk(const ::NRadEngine::SGVertexBufferInit &, ::NRadEngine::CAllocator &);
    void Initialize_Vk(const ::NRadEngine::SGIndexBufferInit &, ::NRadEngine::CAllocator &);
    void Shutdown_Vk();
    void *Map_Vk();
    void Unmap_Vk();
    void ConstantBufferBind_Vk(::NRadEngine::SGThreadContext &, unsigned int) const;
    void ConstantBufferBind_Vk(::NRadEngine::CGSComputeContext &) const;
    ::NRadEngine::SGBufferInput CreateSubView_Vk(unsigned __int64, unsigned __int64) const;
    ::NRadEngine::SGVertexBuffer VertexBuffer_Vk() const;
    ::NRadEngine::SGIndexBuffer IndexBuffer_Vk() const;
#endif
};
}
static_assert(sizeof(::NRadEngine::CGBuffer) == 48, "sizeof NRadEngine::CGBuffer");
static_assert(offsetof(::NRadEngine::CGBuffer, bufferoutput) == 0, "offsetof NRadEngine::CGBuffer::bufferoutput");
static_assert(offsetof(::NRadEngine::CGBuffer, buffer) == 8, "offsetof NRadEngine::CGBuffer::buffer");
static_assert(offsetof(::NRadEngine::CGBuffer, bufferinput) == 16, "offsetof NRadEngine::CGBuffer::bufferinput");
static_assert(offsetof(::NRadEngine::CGBuffer, addr) == 24, "offsetof NRadEngine::CGBuffer::addr");
static_assert(offsetof(::NRadEngine::CGBuffer, numelements) == 32, "offsetof NRadEngine::CGBuffer::numelements");
static_assert(offsetof(::NRadEngine::CGBuffer, stride) == 36, "offsetof NRadEngine::CGBuffer::stride");
static_assert(offsetof(::NRadEngine::CGBuffer, bufferidx) == 38, "offsetof NRadEngine::CGBuffer::bufferidx");
static_assert(offsetof(::NRadEngine::CGBuffer, flags) == 39, "offsetof NRadEngine::CGBuffer::flags");
static_assert(offsetof(::NRadEngine::CGBuffer, format) == 40, "offsetof NRadEngine::CGBuffer::format");
static_assert(offsetof(::NRadEngine::CGBuffer, cbslot) == 41, "offsetof NRadEngine::CGBuffer::cbslot");
static_assert(offsetof(::NRadEngine::CGBuffer, buffertype) == 42, "offsetof NRadEngine::CGBuffer::buffertype");
static_assert(offsetof(::NRadEngine::CGBuffer, swizzlesize) == 43, "offsetof NRadEngine::CGBuffer::swizzlesize");
static_assert(offsetof(::NRadEngine::CGBuffer, swizzlestride) == 44, "offsetof NRadEngine::CGBuffer::swizzlestride");
static_assert(offsetof(::NRadEngine::CGBuffer, padding) == 45, "offsetof NRadEngine::CGBuffer::padding");
namespace NRadEngine {
inline SGConstantBufferInit::SGConstantBufferInit() : size(0), dynamic(1), lifetime(ePersistent), computetarget(0), gpuwritable(0), slot(0), attach(0), data(NULL), name(NULL)
{
}
}

namespace NRadEngine {
inline CGBuffer::~CGBuffer() {}
}

#include "engine/libs/essentials/cmemory.h"
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
namespace NRadEngine {
inline const SGBufferInput &CGBuffer::BufferInput() const {
    RAD_ASSERT(Type() != eConstantBuffer);
    RAD_ASSERT(Type() != eVertexBuffer);
    RAD_ASSERT(Type() != eIndexBuffer);
    RAD_ASSERT(bufferinput.IsNull() == false);
    return bufferinput;
}
inline const SGBufferOutput &CGBuffer::BufferOutput() const { RAD_ASSERT(bufferoutput.IsNull() == false && GPUWritable()); return bufferoutput; }
}

inline const ::NRadEngine::SGBufferInput & NRadEngine::CGBuffer::BufferInputUnsafe() const { RAD_ASSERT(bufferinput.IsNull() == false); return bufferinput; }

inline unsigned __int64 NRadEngine::CGBuffer::NumElements() const { return numelements; }
inline unsigned __int64 NRadEngine::CGBuffer::Stride() const { return stride; }

namespace NRadEngine {
inline SGStructuredBufferInit::SGStructuredBufferInit()
    : stride(0), numelements(0), swizzlesize(eSwizzleSizeNone), swizzlestride(eSwizzleStrideNone), dynamic(0), lifetime(ePersistent), computetarget(0),
      appendconsume(0), usecounter(0), gpuwritable(0), attach(0), data(NULL), name(NULL) {}
inline SGStructuredBufferInit::SGStructuredBufferInit(void *data_, unsigned __int64 stride_, unsigned __int64 numelements_, unsigned int dynamic_, unsigned int computetarget_, unsigned int appendconsume_,
                                                      unsigned int usecounter_, unsigned int attach_, const char *name_)
    : stride(stride_), numelements(numelements_), swizzlesize(eSwizzleSizeNone), swizzlestride(eSwizzleStrideNone), dynamic(dynamic_), lifetime(ePersistent),
      computetarget(computetarget_), appendconsume(appendconsume_), usecounter(usecounter_), gpuwritable(0), attach(attach_), data(data_), name(name_) {}
inline SGTypedBufferInit::SGTypedBufferInit()
    : numelements(0), swizzlesize(eSwizzleSizeNone), swizzlestride(eSwizzleStrideNone), format(kInvalidTextureFormat), dynamic(0), lifetime(ePersistent),
      computetarget(0), gpuwritable(0), attach(0), data(NULL), name(NULL) {}
inline SGByteAddressBufferInit::SGByteAddressBufferInit()
    : numelements(0), swizzlesize(eSwizzleSizeNone), swizzlestride(eSwizzleStrideNone), dynamic(0), lifetime(ePersistent), computetarget(0), gpuwritable(0),
      attach(0), data(NULL), name(NULL) {}
inline SGIndexBufferInit::SGIndexBufferInit()
    : numelements(0), ibtype(eIB_U16), dynamic(1), lifetime(ePersistent), computetarget(0), gpuwritable(0), attach(0), data(NULL), name(NULL) {}
inline const SGBuffer &CGBuffer::Buffer() const { RAD_ASSERT(buffer.IsNull() == false); return buffer; }
inline unsigned int CGBuffer::IsValid() const { return numelements > 0; }
}

#include "engine/libs/gs/gstypes.h"
namespace NRadEngine {
inline EIndexBufferType CGBuffer::IndexBufferType() const { RAD_ASSERT(Type() == eIndexBuffer); return stride != 2 ? eIB_U32 : eIB_U16; }
}

namespace NRadEngine {
inline unsigned int CGBuffer::Dynamic() const { return flags.True(1); }
inline unsigned int CGBuffer::GPUWritable() const { return flags.True(4); }
inline unsigned __int64 CGBuffer::Size() const { return (unsigned __int64)numelements * stride; }
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::SGVertexBufferInit::SGVertexBufferInit() : size(0), dynamic(1), lifetime((::NRadEngine::EBufferLifetime)0), computetarget(0), gpuwritable(0), attach(0), data(nullptr), name(nullptr) {}

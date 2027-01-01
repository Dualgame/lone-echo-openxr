#include "engine/libs/gs/cgbufferpool.h"
#include "gs/cgbufferpool.h"
#include "essentials/cmemorycontext.h"
#include "gs/cgbuffer.h"
#include "essentials/callocator.h"
#include "gs/cgrawinterface.h"
#include "essentials/cmemory.h"
#include "logging/writelog.h"

namespace NRadEngine {
CGBufferedMemHandle::CGBufferedMemHandle(CGBufferPool *pool, unsigned __int64 first, unsigned __int64 count) : parent(pool), firstelement(first), numelements(count)
{
    bufferinput = parent->Buffer().CreateSubView(firstelement, numelements);
}
}

namespace NRadEngine {
void CGBufferedMemHandle::FillData(const void *data, unsigned __int64 size)
{
    const unsigned __int64 sz = CMath::Min(size, Size());
    CMemory::Copy(LockedMemory(), data, sz);
}
}

namespace NRadEngine {
unsigned int CGBufferPool::FindFreeMemory(SMemRecord &record) {
    for (unsigned __int64 i = 0; i < freememory.Used(); ++i) {
        SMemRecord &freerecord = freememory[i];
        if (freerecord.numelements >= record.numelements) {
            record.firstelement = freerecord.firstelement;
            freerecord.numelements -= record.numelements;
            freerecord.firstelement += record.numelements;
            if (freerecord.numelements == 0)
                freememory.Remove(i, 1);
            return 1;
        }
    }
    return 0;
}
}

namespace NRadEngine {
static void *DestroyHandle(NRadEngine::CGBufferedMemHandle *handle)
{
    if (!handle)
        return 0;
    NRadEngine::CGRawInterface::DestroyInputBuffer(handle->bufferinput);
    return handle;
}
}

namespace NRadEngine {
void CGBufferPool::RequestResizeAndAdd(unsigned __int64 numelements, SMemRecord &newrecord)
{
    gpumem.Shutdown();
    totalelements = totalused + numelements;
    do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Increasing the size of a structured buffer pool to %llu. This is supported but suggests either a memory leak or an excessive number of bones. Please tell a programmer that this occured.", totalelements); } while (0);

    SGStructuredBufferInit bufferinit(0, elementstride, totalelements, 1, 0, 0, 0, 0, "Pool mem");
    gpumem.Initialize(bufferinit, CMemoryContext::Gpu());

    freememory.Reset();
    unsigned __int64 currele = 0;
    for (unsigned __int64 i = 0; i < handles.Used(); ++i)
    {
        CGBufferedMemHandle *&h = handles[i];
        const unsigned __int64 numeles = h->NumElements();
        {
            CAllocator &old___ = CMemoryContext::Current();
            CMemoryContext::SetCurrent(&CMemoryContext::System());
            CAllocator &system = CMemoryContext::System();
            void *p = DestroyHandle(h);
            system.Free(p);
            CMemoryContext::SetCurrent(&old___);
        }
        h = RAD_NEW_IN_(CMemoryContext::System(), CGBufferedMemHandle)(this, currele, numeles);
        currele += numeles;
    }
    newrecord.firstelement = currele;
    newrecord.numelements = numelements;
}
}

namespace NRadEngine {
void CGBufferPool::Defragment()
{
    freememory.Reset();
    unsigned __int64 currele = 0;
    for (unsigned __int64 i = 0; i < handles.Used(); ++i)
    {
        CGBufferedMemHandle *&h = handles[i];
        const unsigned __int64 numeles = h->NumElements();
        {
            CAllocator &old___ = CMemoryContext::Current();
            CMemoryContext::SetCurrent(&CMemoryContext::System());
            CAllocator &system = CMemoryContext::System();
            void *p = DestroyHandle(h);
            system.Free(p);
            CMemoryContext::SetCurrent(&old___);
        }
        h = RAD_NEW_IN_(CMemoryContext::System(), CGBufferedMemHandle)(this, currele, numeles);
        currele += numeles;
    }
    SMemRecord r;
    r.firstelement = currele;
    r.numelements = totalelements - r.firstelement;
    freememory.Grow(r);
    totalused = currele;
}
}
namespace NRadEngine {
void CGBufferPool::Initialize(unsigned __int64 elementstride_, unsigned __int64 numelements, const char * name)
{
    totalused = 0;
    totalelements = numelements;
    elementstride = elementstride_;

    SMemRecord r;
    r.firstelement = 0;
    r.numelements = numelements;
    freememory.Grow(r);

    SGStructuredBufferInit bufferinit(0, elementstride, numelements, 1, 0, 0, 0, 0, name);
    gpumem.Initialize(bufferinit, CMemoryContext::Allocator(eGpuStackAllocator));
}
}

namespace NRadEngine {

void CGBufferPool::Shutdown()
{
    gpumem.Shutdown();
    for (unsigned __int64 i = 0; i < handles.Used(); ++i)
    {
        CAllocator &current = *CMemoryContext::CurrentPtr();
        CMemoryContext::SetCurrent(&CMemoryContext::System());
        CAllocator &system = CMemoryContext::System();
        void *p = DestroyHandle(handles[i]);
        system.Free(p);
        CMemoryContext::SetCurrent(&current);
    }
    handles.Reset();
    freememory.Reset();
}
}

namespace NRadEngine {
CGBufferedMemHandle *CGBufferPool::RequestMemory(unsigned __int64 numelements) {
#ifdef LEQ_ANDROID
    const unsigned __int64 step = LeqViewStep(elementstride);  // all sizes are multiples, so that every handle begins at one
    numelements = (numelements + step - 1) / step * step;
#endif
    SMemRecord record;
    record.firstelement = (unsigned __int64)-1;
    record.numelements = numelements;
    if (totalused + numelements > totalelements) {
        RequestResizeAndAdd(numelements, record);
    } else if (!FindFreeMemory(record)) {
        Defragment();
        FindFreeMemory(record);
    }
    totalused += numelements;
    CGBufferedMemHandle *handle = RAD_NEW_IN_(CMemoryContext::System(), CGBufferedMemHandle)(this, record.firstelement, record.numelements);
    handles.Grow(handle);
    return handle;
}
}

namespace NRadEngine {
inline unsigned int CGBufferPool::SMemRecord::operator<(const SMemRecord &other) const { return firstelement < other.firstelement; }
inline unsigned int CGBufferPool::SMemRecord::operator>(const SMemRecord &other) const { return firstelement > other.firstelement; }

void CGBufferPool::ReleaseMemory(CGBufferedMemHandle *handle)
{
    SMemRecord record;
    record.firstelement = handle->FirstElement();
    const unsigned __int64 numelements = handle->NumElements();
    record.numelements = numelements;
    freememory.Grow(record);
    for (unsigned __int64 i = 0; i < handles.Used(); ++i)
    {
        if (handles[i] == handle)
        {
            handles.Remove(i, 1);
            CAllocator &current = *CMemoryContext::CurrentPtr();
            CMemoryContext::SetCurrent(&CMemoryContext::System());
            CAllocator &system = CMemoryContext::System();
            void *p = DestroyHandle(handle);
            system.Free(p);
            CMemoryContext::SetCurrent(&current);
        }
    }
    freememory.Sort(CompareSimpleTypes<SMemRecord, SMemRecord>::Compare);
    unsigned __int64 count = freememory.Used();
    for (unsigned __int64 i = 1; i < count; ++i)
    {
        if (freememory[i - 1].firstelement + freememory[i - 1].numelements == freememory[i].firstelement)
        {
            freememory[i - 1].numelements += freememory[i].numelements;
            freememory.Remove(i, 1);
            --count;
        }
    }
    totalused -= numelements;
}
}

namespace NRadEngine {
void *CGBufferPool::Lock()
{
    lockedmem = gpumem.Map();
    return lockedmem;
}
}

namespace NRadEngine {
inline void *CGBufferedMemHandle::LockedMemory()
{
    if (!parent->IsLocked())
        return 0;
    return (char *)parent->lockedmem + firstelement * parent->elementstride;
}
void CGBufferPool::Unlock()
{
    lockedmem = 0;
    gpumem.Unmap();
}
}

namespace NRadEngine {
inline unsigned int CGBufferPool::IsLocked() const { return lockedmem != 0; }
}

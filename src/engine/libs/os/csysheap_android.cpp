// Android twin of csysheap_win.cpp
#include "os/csysheap.h"
#include "leq_mem.h"
#include <stdlib.h>
#include <sys/mman.h>

namespace NRadEngine {
void *CSysHeap::Alloc(unsigned __int64 size, ESysHeapType, unsigned __int64 align, unsigned __int64) {
    void *memory = 0;
    return ::posix_memalign(&memory, align < sizeof(void *) ? sizeof(void *) : align, size) == 0 ? ::NLeq::MemAdd(memory, size) : 0;
}
void CSysHeap::Free(void *memory, unsigned __int64) { ::NLeq::MemDel(memory); ::free(memory); }
void *CSysHeap::VAlloc(void *address, unsigned __int64 size, unsigned int alloctype, unsigned int) {
    if (address && !(alloctype & 0x2000))
        return address;
    void *memory = ::mmap(address, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
    return memory == MAP_FAILED ? 0 : memory;
}
// 0x4000 MEM_DECOMMIT, 0x8000 MEM_RELEASE (size 0 on Windows; the callers pass theirs)
void CSysHeap::VFree(void *memory, unsigned __int64 size, unsigned int freetype) {
    if (!memory || !size)
        return;
    if (freetype & 0x8000)
        ::munmap(memory, size);
    else
        ::madvise(memory, size, MADV_DONTNEED);
}
}  // namespace NRadEngine

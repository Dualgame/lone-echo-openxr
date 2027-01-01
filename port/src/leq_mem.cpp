// Memory owners, see leq_mem.h
#include "leq_mem.h"
#include <algorithm>
#include <array>
#include <dlfcn.h>
#include <map>
#include <mutex>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/system_properties.h>
#include <unordered_map>
#include <unwind.h>
#include <vector>

namespace NLeq {
static bool ReadTrack() {
    char prop[PROP_VALUE_MAX] = "";
    return __system_property_get("debug.leq.mem", prop) > 0 && atoi(prop) != 0;
}
const bool gMemTrack = ReadTrack();

typedef std::array<uintptr_t, 24> TStack;
struct SBlock {
    size_t size;
    TStack stack;
};
struct SMem {
    std::mutex lock;
    std::unordered_map<const void *, SBlock> live;
};
static SMem &Mem() {  // never destroyed: the engine frees memory after static destructors
    static SMem *mem = new SMem;
    return *mem;
}
struct SWalk {
    TStack *stack;
    size_t count;
};
static _Unwind_Reason_Code Frame(_Unwind_Context *context, void *data) {
    SWalk &w = *(SWalk *)data;
    (*w.stack)[w.count++] = _Unwind_GetIP(context);
    return w.count < w.stack->size() ? _URC_NO_REASON : _URC_END_OF_STACK;
}
void MemAddSlow(const void *memory, size_t size) {
    SBlock b = {size, {}};
    SWalk w = {&b.stack, 0};
    _Unwind_Backtrace(Frame, &w);
    SMem &m = Mem();
    std::lock_guard<std::mutex> l(m.lock);
    m.live[memory] = b;
}
void MemDelSlow(const void *memory) {
    SMem &m = Mem();
    std::lock_guard<std::mutex> l(m.lock);
    m.live.erase(memory);
}
static size_t Resident(const void *memory, size_t size) {  // bytes in RAM; what the kernel swapped out or nobody touched does not count
    const uintptr_t begin = (uintptr_t)memory & ~(uintptr_t)4095, end = ((uintptr_t)memory + size + 4095) & ~(uintptr_t)4095;
    std::vector<unsigned char> pages((end - begin) >> 12);
    if (mincore((void *)begin, end - begin, pages.data()) != 0)
        return 0;
    return (size_t)std::count_if(pages.begin(), pages.end(), [](unsigned char p) { return p & 1; }) << 12;
}
bool MemDump(const char *path, size_t &bytes, size_t &blocks) {
    struct SGroup {
        size_t bytes, count, resident;
    };
    std::map<TStack, SGroup> groups;
    bytes = blocks = 0;
    {
        SMem &m = Mem();
        std::lock_guard<std::mutex> l(m.lock);
        for (const auto &e : m.live) {
            auto &g = groups[e.second.stack];
            g.bytes += e.second.size;
            ++g.count;
            g.resident += Resident(e.first, e.second.size);
            bytes += e.second.size;
            ++blocks;
        }
    }
    std::vector<std::pair<TStack, SGroup>> sorted(groups.begin(), groups.end());
    std::sort(sorted.begin(), sorted.end(), [](const auto &a, const auto &b) { return a.second.resident > b.second.resident; });
    FILE *f = fopen(path, "we");
    if (!f)
        return false;
    Dl_info self = {};
    dladdr((void *)&MemDump, &self);
    for (const auto &g : sorted) {
        fprintf(f, "%zu %zu %zu", g.second.bytes, g.second.count, g.second.resident);
        for (const uintptr_t pc : g.first) {
            Dl_info info = {};
            if (pc && dladdr((void *)pc, &info) && info.dli_fbase == self.dli_fbase)
                fprintf(f, " 0x%zx", (size_t)(pc - 4 - (uintptr_t)info.dli_fbase));
        }
        fputc('\n', f);
    }
    return fclose(f) == 0;
}
}  // namespace NLeq

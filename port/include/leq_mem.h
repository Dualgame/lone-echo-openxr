#pragma once
// Who owns the memory: with property debug.leq.mem = 1 (read once, at start) every block of 64 KB and more of the engine's allocators is kept with its call stack.
#include <stddef.h>

namespace NLeq {
extern const bool gMemTrack;
void MemAddSlow(const void *memory, size_t size);
void MemDelSlow(const void *memory);
bool MemDump(const char *path, size_t &bytes, size_t &blocks);
inline void *MemAdd(void *memory, size_t size) {
    if (__builtin_expect(gMemTrack, 0) && memory && size >= 65536)
        MemAddSlow(memory, size);
    return memory;
}
inline void MemDel(const void *memory) {
    if (__builtin_expect(gMemTrack, 0) && memory)
        MemDelSlow(memory);
}
}  // namespace NLeq

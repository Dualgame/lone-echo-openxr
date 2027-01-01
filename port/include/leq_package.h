#pragma once
// The CPU half of an unpacked package (up to 530 MB, 2 GB for all levels outside of the station) as a private mapping of a file in the app's folder instead of plain memory.
// Pages the game writes to (pointers are patched in place) stay in RAM, all others are file cache: Android drops them when memory is short and reads them again when needed.
// The first load unpacks as always and writes the file; later loads map it and unpack nothing. Property debug.leq.packages 0 switches it off (read once, at start).
#include <stddef.h>

namespace NLeq {
constexpr size_t kPackageAlignment = 4096;  // of the memory given to these functions
size_t PackageReady(const char *packed);    // size of the unpacked file that belongs to this packed file, 0: none
bool PackageMap(const char *packed, void *memory, size_t size);   // memory = the content of the ready file
void PackageExpect(const void *request, const char *packed);      // a read of this packed file begins
void PackageKeep(const void *request, void *memory, size_t size);  // it is done, memory holds the content: writes the file and maps it in the same place
void PackageRelease(const void *memory);          // before the block is freed: plain empty memory again; ignores other blocks
}  // namespace NLeq

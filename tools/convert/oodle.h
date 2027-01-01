// The packages of the game, read with the Oodle DLL of the game itself.
#pragma once
#include <windows.h>
#include <stdint.h>
#include <string>

// as the engine declares it: src/engine/libs/os/coodlecompression.cpp
typedef __int64 (*FDecompress)(const void *, __int64, void *, __int64, int checkcrc, int verbosity, void *, __int64, void *, void *);
static FDecompress Decompress;
static const uint64_t kMagic = 0x53534552504d4f43ull;  // "COMPRESS"
static const size_t kChunk = 0x40000;

static bool LoadOodle(const std::string &game) {
    HMODULE dll = LoadLibraryA((game + "\\bin\\win7\\oodle_11_win64.dll").c_str());
    if (!dll)
        return false;
    Decompress = (FDecompress)GetProcAddress(dll, "OodleLZ_Decompress");
    ((void (*)(void *))GetProcAddress(dll, "OodleMalloc_InstallVTable"))(((void *(*)())GetProcAddress(dll, "OodleMalloc_GetVTable_Clib"))());
    ((int (*)(unsigned, int, int))GetProcAddress(dll, "Oodle_Init_Default"))(0x10008, 0, 1);  // version, no debug systems, threads
    return true;
}

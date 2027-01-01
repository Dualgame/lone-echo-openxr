#pragma once
// All shaders of the game as SPIR-V in one file, the same file for the PC and the Quest: `shaders.leqspv` in the data folder, made by tools/convert.py shaders
// A shader is found by the checksum that every DXBC file carries (16 bytes behind the magic). The few that read the light grid (leq_vk_slices.h) are in it once for each far end
#include <vector>
#include "leq_vk_shader.h"

namespace NLeqVk {
const uint32_t kShaderFileVersion = 2;  // goes up with every change of the converter, of the bindings or of this format
struct SShaderEntry {
    uint8_t key[16];
    float metres;  // -1: the light grid does not matter
    uint32_t many;  // 1: for inputs with several samples a pixel; only there when it differs
    uint32_t offset, size;  // of the record, from the start of the file
};
struct SShaderFileHead {
    char magic[8];  // LEQSPIRV
    uint32_t version, count;
};  // then `count` entries, sorted by key

void PackShader(const SShader &s, std::vector<uint8_t> &to);
bool UnpackShader(const uint8_t *from, size_t size, SShader &s);

// Safe from several threads. False: no such file, or the shader is not in it
bool FindShader(const void *dxbc, size_t size, float metres, SShader &out, std::string &error, bool many = false);
}

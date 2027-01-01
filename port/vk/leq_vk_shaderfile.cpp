#include "leq_vk_shaderfile.h"

#include <algorithm>
#include <mutex>
#include <stdio.h>
#include <string.h>
#include "leq_platform.h"

namespace NLeqVk {
namespace {
template <class T> void Put(std::vector<uint8_t> &to, const T *data, size_t n) {
    const uint8_t *b = (const uint8_t *)data;
    to.insert(to.end(), b, b + n * sizeof(T));
}
struct SReader {
    const uint8_t *at, *end;
    bool ok;
    template <class T> void Get(T *data, size_t n) {
        if (!ok || size_t(end - at) / sizeof(T) < n) {
            ok = false;
            return;
        }
        memcpy(data, at, n * sizeof(T)), at += n * sizeof(T);
    }
    uint32_t Word() {
        uint32_t v = 0;
        Get(&v, 1);
        return v;
    }
};
}

void PackShader(const SShader &s, std::vector<uint8_t> &to) {
    const uint32_t head[] = {(uint32_t)s.stage, s.inputs, s.outputs, (s.instance ? 1u : 0u) | (s.clip ? 2u : 0u) | (s.depth ? 4u : 0u), (uint32_t)s.bindings.size(), (uint32_t)s.capabilities.size(),
                             (uint32_t)s.spirv.size()};
    Put(to, head, 7);
    Put(to, s.inputType, 32);
    for (const SBinding &b : s.bindings) {
        const uint32_t w[] = {b.set, b.binding, b.count, (uint32_t)b.type, (b.written ? 1u : 0u) | (b.many ? 2u : 0u)};
        Put(to, w, 5);
    }
    Put(to, s.capabilities.data(), s.capabilities.size());
    Put(to, s.spirv.data(), s.spirv.size());
}

bool UnpackShader(const uint8_t *from, size_t size, SShader &s) {
    SReader r = {from, from + size, true};
    s = SShader();
    s.stage = (VkShaderStageFlagBits)r.Word(), s.inputs = r.Word(), s.outputs = r.Word();
    const uint32_t flags = r.Word(), bindings = r.Word(), capabilities = r.Word(), words = r.Word();
    s.instance = (flags & 1) != 0, s.clip = (flags & 2) != 0, s.depth = (flags & 4) != 0;
    r.Get(s.inputType, 32);
    if (!r.ok || uint64_t(bindings) * 20 + (uint64_t(capabilities) + words) * 4 != uint64_t(r.end - r.at))
        return false;
    for (uint32_t i = 0; i < bindings; ++i) {
        SBinding b;
        b.set = r.Word(), b.binding = r.Word(), b.count = r.Word(), b.type = (VkDescriptorType)r.Word();
        const uint32_t how = r.Word();
        b.written = (how & 1) != 0, b.many = (how & 2) != 0;
        s.bindings.push_back(b);
    }
    s.capabilities.resize(capabilities), s.spirv.resize(words);
    r.Get(s.capabilities.data(), capabilities), r.Get(s.spirv.data(), words);
    return r.ok && r.at == r.end;
}

bool FindShader(const void *dxbc, size_t size, float metres, SShader &out, std::string &error, bool many) {
    static std::mutex lock;
    static FILE *file;
    static std::vector<SShaderEntry> all;
    static bool once;
    if (size < 32 || memcmp(dxbc, "DXBC", 4))
        return error = "not a DXBC file", false;
    std::lock_guard<std::mutex> hold(lock);
    if (!once) {
        once = true;
        const std::string path = std::string(NLeq::DataRoot()) + "/shaders.leqspv";
        SShaderFileHead h = {};
        file = fopen(path.c_str(), "rb");
        const bool good = file && fread(&h, sizeof(h), 1, file) == 1 && !memcmp(h.magic, "LEQSPIRV", 8) && h.version == kShaderFileVersion;
        if (good) {
            all.resize(h.count);
            all.resize(fread(all.data(), sizeof(SShaderEntry), h.count, file));
        }
        NLeq::Log("vk: %s: %zu shaders%s", path.c_str(), all.size(), good ? "" : file ? " (of another version)" : " (no such file)");
    }
    const uint8_t *key = (const uint8_t *)dxbc + 4;
    auto e = std::lower_bound(all.begin(), all.end(), key, [](const SShaderEntry &a, const uint8_t *k) { return memcmp(a.key, k, 16) < 0; });
    for (; e != all.end() && !memcmp(e->key, key, 16); ++e) {
        if ((e->metres >= 0 && e->metres != metres) || e->many != (many ? 1u : 0u))
            continue;
        std::vector<uint8_t> record(e->size);
        if (fseek(file, (long)e->offset, SEEK_SET) || fread(record.data(), 1, record.size(), file) != record.size() || !UnpackShader(record.data(), record.size(), out))
            return error = "shaders.leqspv is damaged", false;
        return true;
    }
    char text[96];
    snprintf(text, sizeof(text), "%02x%02x%02x%02x%02x%02x%02x%02x... is not in shaders.leqspv", key[0], key[1], key[2], key[3], key[4], key[5], key[6], key[7]);
    return error = text, false;
}

bool Translate(const void *dxbc, size_t size, float metres, SShader &out, std::string &error) {
    if (FindShader(dxbc, size, metres, out, error))
        return true;
#ifdef _WIN32  // the PC exe has no converter
    return false;
#else
    return Convert(dxbc, size, metres, out, error);
#endif
}
}

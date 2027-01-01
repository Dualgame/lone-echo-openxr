#include "leq_vk_states.h"

#include <algorithm>
#include <string.h>
#ifndef _MSC_VER
#include <strings.h>
#endif
#include <vulkan/vulkan.h>
#include "leq_platform.h"
#include "leq_vk_frame.h"
#include "leq_vk_shaderfile.h"
#include "leq_vk_slices.h"

namespace NLeqVk {
SProgram *CreateProgram(const void *dxbc, size_t size) {
    SProgram *p = new SProgram;
    p->dxbc.assign((const char *)dxbc, (const char *)dxbc + size);
    return p;
}

const SShader *SProgram::Get() {
    if (!tried.load(std::memory_order_acquire)) {
        std::lock_guard<std::mutex> l(once);
        if (!tried.load(std::memory_order_relaxed)) {
            auto s = std::make_unique<SShader>();
            std::string error;
            if (Translate(dxbc.data(), dxbc.size(), leqSliceMetres(), *s, error))
                shader = std::move(s);
            else
                NLeq::Log("[ERROR] vk: shader of %zu bytes: %s", dxbc.size(), error.c_str());
            std::vector<char>(dxbc.begin(), dxbc.begin() + std::min<size_t>(dxbc.size(), 32)).swap(dxbc);  // the checksum stays, for Many
            tried.store(true, std::memory_order_release);
        }
    }
    return shader.get();
}

const SShader *SProgram::Dual() {
    if (dual || !Get())
        return dual.get();
    dual = std::make_unique<SShader>(*shader);
    std::vector<uint32_t> &w = dual->spirv, outputs;
    for (size_t i = 5; i < w.size(); i += std::max(w[i] >> 16, 1u))
        if ((w[i] & 0xffff) == 59 && w[i + 3] == 3)  // OpVariable, Output
            outputs.push_back(w[i + 2]);
    for (size_t i = 5; i < w.size(); i += std::max(w[i] >> 16, 1u))
        if ((w[i] & 0xffff) == 71 && w[i + 2] == 30 && std::count(outputs.begin(), outputs.end(), w[i + 1])) {  // OpDecorate, Location
            const uint32_t index[] = {4u << 16 | 71, w[i + 1], 32, w[i + 3]};                                    // Index
            w[i + 3] = 0;
            w.insert(w.begin() + i, index, index + 4);
            i += 4;
        }
    dual->outputs = 1;
    return dual.get();
}

const SShader *SProgram::Many() {
    if (!askedMany && Get()) {
        askedMany = true;
        auto s = std::make_unique<SShader>();
        std::string error;
        if (FindShader(dxbc.data(), dxbc.size(), leqSliceMetres(), *s, error, true))
            many = std::move(s);
    }
    return many.get();
}

int InputRegister(const void *dxbc, size_t size, const char *semantic, uint32_t index) {
    const char *c = (const char *)dxbc;
    auto word = [&](size_t at) {
        uint32_t v = 0;
        if (at + 4 <= size)
            memcpy(&v, c + at, 4);
        return v;
    };
    if (size < 32 || memcmp(c, "DXBC", 4))
        return -1;
    for (uint32_t i = 0; i < word(28); ++i) {
        const uint32_t chunk = word(32 + 4 * i);
        if (chunk + 16 > size || memcmp(c + chunk, "ISGN", 4))
            continue;
        const uint32_t data = chunk + 8;
        for (uint32_t e = 0; e < word(data); ++e) {
            const uint32_t at = data + 8 + 24 * e, name = data + word(at);
            if (name < size && word(at + 4) == index && !strncasecmp(c + name, semantic, size - name))
                return (int)word(at + 16);
        }
    }
    return -1;
}

VkSampler CreateSampler(const VkSamplerCreateInfo &info) {
    VkSampler s = VK_NULL_HANDLE;
    if (const VkResult r = vkCreateSampler(Device().device, &info, nullptr, &s))
        NLeq::Log("[ERROR] vk: sampler: %d", r);
    return s;
}
}

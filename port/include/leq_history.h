// LE PC 2536031109758600 ships compiled shaders only. Specialize the two 1x temporal
// filters, low-resolution composite and Gaussian blur kernels. Indices are DWORDs.
// The input and output IDs are DXBC checksums from dxbc_spv::dxbc::hashDxbcBinary.
#pragma once
#include <stdint.h>
#include <string.h>
#include <vector>
namespace NLeq {
inline bool GuardHistory(const void *data, size_t bytes, std::vector<uint32_t> &code) {
    struct Variant {
        uint32_t original[4], guarded[4];
        unsigned words, temps, insert, margin;
    };
    static constexpr Variant variants[] = {
        // fs.8d263567 after instruction 126, cubic. fs.fd692740 after 167, linear.
        {{0x6735268d,0xa76e8cec,0x0b678144,0x7e4e0c92}, {0xbcc52cc0,0x7ba74a71,0x1de820c6,0x1e66630e}, 3473,1848,2767,0x40000000},
        {{0x402769fd,0x9f610ec6,0x236e2382,0xa700092b}, {0x27a21cab,0x394e5da9,0x732b3902,0xfefa0fee}, 3355,1894,3137,0x3f000000}
    };
    for (const auto &v : variants) {
        if (!data || bytes != 4 * v.words || memcmp(data, "DXBC", 4) ||
            memcmp(static_cast<const uint8_t *>(data) + 4, v.original, 16))
            continue;
        code.resize(v.words);
        memcpy(code.data(), data, bytes);
        const unsigned sh = code[11] / 4, end = code[12] / 4;
        if (code[6] != bytes || code[7] != 5 || sh >= v.temps - 4 || end <= v.insert + 11 || end > v.words ||
            code[sh] != 0x58454853 || code[sh+1] != (end-sh-2)*4 || code[sh+3] != end-sh-2 ||
            code[v.temps] != 0x02000068 || code[v.temps+1] > 15 || code[v.insert-13] != 0x0d000032 ||
            code[end-11] != 0x05000036 || code[end-1] != 0x0100003e)
            return false;

        // r1.xy holds the previous position in *current* pixels. Find the four
        // signed distances to this eye's edges, then convert to previous pixels.
        // If any filter tap would leave the eye, return current colour directly.
        // The original final two MOVs and RET use the still-live current RGB.
        const uint32_t t = code[v.temps+1]++;
        const uint32_t guard[] = {
            0x0b000038,0x100032,t,0x208046,3,0,0x4002,0x3f000000,0x3f800000,0,0, // extent = (w/2,h)
            0x0700001d,0x100042,t,0x10100a,0,0x10000a,t,                       // right = pos.x >= w/2
            0x07000001,0x100042,t,0x10002a,t,0x10000a,t,                       // left edge
            0x07000000,0x100012,t,0x10000a,t,0x10002a,t,                       // right edge
            0x05000036,0x100082,t,0x4001,0,                                    // top = 0
            0x08000000,0x1000f2,t,0x1004e6,t,0x80100446,0x41,1,               // (lo,hi) - position
            0x08000038,0x1000f2,t,0x100e46,t,0x208ee6,3,0,                     // previous/current
            0x08000033,0x100032,t,0x80100046,0x41,t,0x100ae6,t,               // min(-lo,hi)
            0x07000033,0x100012,t,0x10000a,t,0x10001a,t,
            0x07000031,0x100012,t,0x10000a,t,0x4001,v.margin,
            0x0304001f,0x10000a,t
        };
        std::vector<uint32_t> block(guard, guard + sizeof(guard)/4);
        block.insert(block.end(), code.begin()+end-11, code.begin()+end);
        block.push_back(0x01000015); // endif
        code.insert(code.begin()+v.insert, block.begin(), block.end());
        code[6] += 4 * block.size();
        code[12] += 4 * block.size();
        code[sh+1] += 4 * block.size();
        code[sh+3] += block.size();
        memcpy(&code[1], v.guarded, 16);
        return true;
    }
    return false;
}
}

namespace NLeq {
// Skip the surplus lanes of the final group after all threads have filled shared
// memory and crossed the only barrier. cb3[17].xy is the logical blur extent.
inline bool GuardBlur(const void *data, size_t bytes, std::vector<uint32_t> &code) {
    struct Variant {
        uint32_t original[4], guarded[4];
        unsigned words, insert, axis;
    };
    static constexpr Variant variants[] = {
        {{0x7a071ea3,0xaef8dca7,0x7ae636cc,0xbf85a510}, {0x93230567,0x28f2873e,0x414a533a,0x9cb59384}, 732,338,0},
        {{0xb5f1fc21,0xc91999c9,0x9a44d4eb,0x120eb44c}, {0xa0f2423a,0x56e5b7aa,0xb4b63f08,0x8f040f31}, 735,341,1}
    };
    for (const auto &v : variants) {
        if (!data || bytes != 4 * v.words || memcmp(data, "DXBC", 4) ||
            memcmp(static_cast<const uint8_t *>(data) + 4, v.original, 16))
            continue;
        code.resize(v.words);
        memcpy(code.data(), data, bytes);
        constexpr unsigned sh = 149;
        if (code[6] != bytes || code[7] != 5 || code[11] != sh*4 || code[12] != bytes-39*4 ||
            code[sh] != 0x58454853 || code[sh+1] != code[12]-(sh+2)*4 || code[sh+3]*4 != code[sh+1] ||
            code[v.insert-1] != 0x010018be || code[v.insert] != 0x080000a7)
            return false;
        const uint32_t guard[] = {
            0x08000050,0x100012,2,0x10000a+(v.axis<<4),0,0x20800a+(v.axis<<4),3,17, // uge r2.x, r0.i, cb3[17].i
            0x0304003f,0x10000a,2 // retc_nz r2.x
        };
        code.insert(code.begin()+v.insert, guard, guard+sizeof(guard)/4);
        code[6] += sizeof(guard);
        code[12] += sizeof(guard);
        code[sh+1] += sizeof(guard);
        code[sh+3] += sizeof(guard)/4;
        memcpy(&code[1], v.guarded, 16);
        return true;
    }
    return false;
}
}

namespace NLeq {
// fs.9d2ba55c, 1x low-resolution composite. Gather4 needs BOTH depth taps
// inside even at the last centre. Leave 1/128 half texel for sampler rounding.
// cb2 is the existing 192-byte SGPerPassUniforms, k_pass_vp_size at byte 56.
inline bool GuardComposite(const void *data, size_t bytes, std::vector<uint32_t> &code) {
    static constexpr uint32_t original[] = {0x5ca52b9d,0x9b9a5e63,0xd99c15a4,0x4b1b187c};
    static constexpr uint32_t guarded[] = {0x72d5b27f,0x5179604f,0x6e46d6da,0x945baa84};
    if (!data || bytes != 4532 || memcmp(data, "DXBC", 4) ||
        memcmp(static_cast<const uint8_t *>(data)+4, original, 16))
        return false;
    code.resize(bytes/4);
    memcpy(code.data(), data, bytes);
    if (code[6] != bytes || code[7] != 5 || code[11] != 682*4 || code[12] != 1094*4 ||
        code[682] != 0x58454853 || code[683] != 410*4 || code[685] != 410 ||
        code[691] != 0x04000059 || code[693] != 2 || code[694] != 1 ||
        code[719] != 0x08000038 || code[722] != 0x101046 || code[727] != 0x8b00006d)
        return false;
    // r3 and r4 are dead before the depth gather. Exclude the straddling
    // texel when the eye width is odd by aligning the split away from it.
    const uint32_t guard[] = {
        0x0b000038,0x100032,3,0x208ae6,2,3,0x4002,0x3f000000,0x3f800000,0,0,
        0x0700001d,0x100042,3,0x10100a,0,0x10000a,3,
        0x07000001,0x100042,3,0x10002a,3,0x10000a,3,
        0x07000000,0x100012,3,0x10000a,3,0x10002a,3,
        0x05000036,0x100082,3,0x4001,0,
        0x0a000038,0x100052,4,0x100e46,3,0x4002,0x3f000000,0,0x3f000000,0,
        0x0500001a,0x100052,4,0x100e46,4, // frc
        0x0c000032,0x100052,3,0x100e46,4,0x4002,0xc0000000,0,0x40000000,0,0x100e46,3,
        0x0a000000,0x1000f2,3,0x100e46,3,0x4002,0xbf820000,0xbf820000,0x3f820000,0x3f820000,
        0x07000034,0x100032,0,0x101046,0,0x100ae6,3,
        0x07000033,0x100032,0,0x100046,0,0x100046,3
    };
    code[694] = 4; // declare cb2[4]
    code[722] = 0x100046; // mul r0.xy, r0.xy, cb2[0].zw
    code.insert(code.begin()+719, guard, guard+sizeof(guard)/4);
    code[6] += sizeof(guard);
    code[12] += sizeof(guard);
    code[683] += sizeof(guard);
    code[685] += sizeof(guard)/4;
    memcpy(&code[1], guarded, 16);
    return true;
}
}

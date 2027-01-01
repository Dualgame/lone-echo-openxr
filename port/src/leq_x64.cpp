// See leq_x64.h. Instruction set: what the 561 scripts of LE PC 2536031109758600 use (83 mnemonics) and their close relatives.
#include "leq_x64.h"
#if defined(__ANDROID__) && !defined(LEQ_X64_TEST)
#include "leq_prof.h"
#endif
#include <unistd.h>
#include <fcntl.h>
#include <sys/resource.h>
#include <sys/stat.h>
#include <atomic>
#include <thread>
#include <deque>
#include <condition_variable>
#include <algorithm>
#include <errno.h>
#include <math.h>
#include <mutex>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <sys/mman.h>
#include <time.h>
#include <unordered_map>
#include <vector>
#ifdef __aarch64__
#include <sys/auxv.h>
#endif
#if defined(__ANDROID__) && !defined(LEQ_X64_TEST)
#include "leq_platform.h"
#include <sys/system_properties.h>
#else
namespace NLeq { static void Log(const char *f, const char *a = "", unsigned long b = 0) { printf(f, a, b); puts(""); } }
#endif

namespace NLeq {
namespace {
enum EOp : uint8_t {
    kBad, kNop,
    kAdd, kOr, kAdc, kSbb, kAnd, kSub, kXor, kCmp,  // order of the group 1 field
    kTest, kMov, kMovImm, kLea, kMovzx, kMovsx, kPush, kPop, kInc, kDec, kNot, kNeg, kMul1, kImul1, kDiv, kIdiv, kImul2, kImul3,
    kRol, kRor, kShl, kShr, kSar, kBitTest, kCwde, kCdq, kXchg,
    kJmp, kJcc, kCall, kJmpInd, kCallInd, kRet, kSetcc, kCmov,
    kMovFull, kMovLow4, kMovLow8, kMovdToX, kMovdFromX, kLogic, kArithS, kArithP, kComis, kCvtI2F, kCvtF2I, kCvtFF, kCvtPs2Pd, kCvtDq2Ps, kShufps, kUnpck, kShiftX,
    kMovHalf
};
// Operand places: reg field `reg`, r/m field either register `rm` (mem = false) or memory. dst says whether r/m is the destination.
struct SInsn {
    uint8_t op, size;      // operand size in bytes
    uint8_t reg, rm;
    bool mem, torm, imm, high8reg, high8rm, ripbase;
    int8_t base, index;    // -1: none
    uint8_t scale, cc, sub, srcsize;
    uint8_t length;
    int64_t disp, value;   // for a jump or call: value = target
};
struct SPage {
    SInsn insn[256];
    uint8_t valid[256];
};
}  // namespace

struct SX64Image {
    uint8_t *base;
    size_t size;
    uint32_t exports;
    uint64_t codebegin, codeend;  // the executable sections
    char name[64];
    std::vector<SPage *> pages;
    unsigned prof = 0;  // name of its zones
    size_t slots;
    // translated code, see leq_x64_jit.inl
    std::vector<uint32_t> jit;  // functions by address / 16
    uint64_t serial = 0;  // for the background translation: another image may get the same place
    size_t jitwhole = 0;  // size of the code that came as a whole
    uint8_t *jitlow = nullptr, *jitnext = nullptr;  // the part for single functions grows down to here; free from here on
    size_t jitleft = 0;
    std::vector<std::pair<uint32_t, uint32_t>> places;  // offset of translated code, offset in the image
    const uint32_t *wholeplaces = nullptr;  // the same for the code that came as a whole
    uint32_t wholecount = 0;
};
SX64JitStats gX64Jit;

namespace {
const size_t kRegion = 512u << 20, kSlot = 1u << 20;
uint8_t *gRegion;
std::vector<uint8_t> gUsed;
SX64Image *gImages[kRegion / kSlot];
std::mutex gLock;
thread_local char gError[160];

inline bool InImage(uint64_t a) { return a - (uint64_t)gRegion < kRegion; }
bool InCode(uint64_t a) {  // a pointer to data of a script (a string, a place for a result) must reach the engine as it is
    const SX64Image *im = InImage(a) ? gImages[(a - (uint64_t)gRegion) / kSlot] : nullptr;
    return im && a >= im->codebegin && a < im->codeend;
}

bool Decode(const uint8_t *start, uint64_t rip, SInsn &in) {
    const uint8_t *p = start;
    memset(&in, 0, sizeof(in));
    in.base = in.index = -1;
    bool p66 = false, pf2 = false, pf3 = false;
    for (;; ++p) {
        if (*p == 0x66) p66 = true;
        else if (*p == 0xf2) pf2 = true;
        else if (*p == 0xf3) pf3 = true;
        else break;
    }
    uint8_t rex = 0;
    if ((*p & 0xf0) == 0x40)
        rex = *p++;
    const bool w = rex & 8;
    const uint8_t rr = (rex & 4) << 1, rx = (rex & 2) << 2, rb = (rex & 1) << 3;
    in.size = w ? 8 : p66 ? 2 : 4;
    in.srcsize = in.size;
    int immsize = 0;  // bytes of the immediate that follows
    auto modrm = [&](int *field = nullptr) {
        const uint8_t m = *p++;
        const int mod = m >> 6;
        int rm = m & 7;
        in.reg = ((m >> 3) & 7) | rr;
        if (field)
            *field = (m >> 3) & 7;
        if (mod == 3) {
            in.rm = rm | rb;
            return;
        }
        in.mem = true;
        in.scale = 0;
        if (rm == 4) {
            const uint8_t s = *p++;
            in.scale = s >> 6;
            const int idx = ((s >> 3) & 7) | rx;
            in.index = idx == 4 ? -1 : idx;
            if ((s & 7) == 5 && mod == 0) {
                in.base = -1;
                int32_t d; memcpy(&d, p, 4); p += 4;
                in.disp = d;
                return;
            }
            in.base = (s & 7) | rb;
        } else if (rm == 5 && mod == 0) {
            int32_t d; memcpy(&d, p, 4); p += 4;
            in.disp = d;
            in.ripbase = true;
            return;
        } else
            in.base = rm | rb;
        if (mod == 1)
            in.disp = (int8_t)*p++;
        else if (mod == 2) {
            int32_t d; memcpy(&d, p, 4); p += 4;
            in.disp = d;
        }
    };
    auto bytes = [&] {  // 8 bit registers without REX: 4..7 are ah, ch, dh, bh
        in.size = in.srcsize = 1;
        if (!rex) {
            if (in.reg >= 4) in.reg -= 4, in.high8reg = true;
            if (!in.mem && in.rm >= 4) in.rm -= 4, in.high8rm = true;
        }
    };
    auto rel = [&](int n) {
        int64_t d;
        if (n == 1) d = (int8_t)*p;
        else { int32_t v; memcpy(&v, p, 4); d = v; }
        p += n;
        in.value = (int64_t)(rip + (p - start) + d);
    };
    const uint8_t op = *p++;
    if (op < 0x40 && (op & 7) < 6) {
        in.op = kAdd + (op >> 3);
        if ((op & 7) < 4) {
            modrm();
            in.torm = !(op & 2);
            if (!(op & 1)) bytes();
        } else {
            in.rm = 0;
            in.torm = in.imm = true;
            if (!(op & 1)) { in.size = in.srcsize = 1; immsize = 1; }
            else immsize = in.size == 2 ? 2 : 4;
        }
    } else if (op >= 0x50 && op < 0x60) {
        in.op = op < 0x58 ? kPush : kPop;
        in.rm = (op & 7) | rb;
        in.size = 8;
    } else if (op >= 0x70 && op < 0x80) {
        in.op = kJcc; in.cc = op & 15; rel(1);
    } else if (op >= 0xb8 && op < 0xc0) {
        in.op = kMovImm; in.rm = (op & 7) | rb; in.torm = true; immsize = in.size;
    } else if (op >= 0xb0 && op < 0xb8) {
        in.op = kMovImm; in.rm = (op & 7) | rb; in.torm = true; in.reg = 0; bytes(); immsize = 1;
    } else switch (op) {
    case 0x63: modrm(); in.op = kMovsx; in.srcsize = 4; break;
    case 0x68: in.op = kPush; in.imm = true; in.size = 8; immsize = 4; break;
    case 0x6a: in.op = kPush; in.imm = true; in.size = 8; immsize = 1; break;
    case 0x69: modrm(); in.op = kImul3; immsize = in.size == 2 ? 2 : 4; break;
    case 0x6b: modrm(); in.op = kImul3; immsize = 1; break;
    case 0x80: case 0x81: case 0x83: {
        int f; modrm(&f); in.op = kAdd + f; in.torm = in.imm = true;
        if (op == 0x80) { bytes(); immsize = 1; } else immsize = op == 0x83 ? 1 : in.size == 2 ? 2 : 4;
        break; }
    case 0x84: modrm(); bytes(); in.op = kTest; in.torm = true; break;
    case 0x85: modrm(); in.op = kTest; in.torm = true; break;
    case 0x86: modrm(); bytes(); in.op = kXchg; break;
    case 0x87: modrm(); in.op = kXchg; break;
    case 0x88: modrm(); bytes(); in.op = kMov; in.torm = true; break;
    case 0x89: modrm(); in.op = kMov; in.torm = true; break;
    case 0x8a: modrm(); bytes(); in.op = kMov; break;
    case 0x8b: modrm(); in.op = kMov; break;
    case 0x8d: modrm(); in.op = kLea; break;
    case 0x90: in.op = kNop; break;
    case 0x98: in.op = kCwde; break;
    case 0x99: in.op = kCdq; break;
    case 0xa8: in.op = kTest; in.torm = in.imm = true; in.size = in.srcsize = 1; immsize = 1; break;
    case 0xa9: in.op = kTest; in.torm = in.imm = true; immsize = in.size == 2 ? 2 : 4; break;
    case 0xc0: case 0xc1: case 0xd0: case 0xd1: case 0xd2: case 0xd3: {
        int f; modrm(&f);
        if (!(op & 1)) bytes();
        static const uint8_t k[8] = {kRol, kRor, kBad, kBad, kShl, kShr, kShl, kSar};
        in.op = k[f]; in.torm = true;
        if (op < 0xd0) { in.imm = true; immsize = 1; }
        else if (op < 0xd2) { in.imm = true; in.value = 1; }
        else in.reg = 1;
        break; }
    case 0xc2: in.op = kRet; immsize = 2; break;
    case 0xc3: in.op = kRet; break;
    case 0xc6: modrm(); in.reg = 0; bytes(); in.op = kMovImm; in.torm = true; immsize = 1; break;
    case 0xc7: modrm(); in.op = kMovImm; in.torm = true; immsize = in.size == 2 ? 2 : 4; break;
    case 0xe8: in.op = kCall; rel(4); break;
    case 0xe9: in.op = kJmp; rel(4); break;
    case 0xeb: in.op = kJmp; rel(1); break;
    case 0xf6: case 0xf7: {
        int f; modrm(&f);
        if (op == 0xf6) bytes();
        static const uint8_t k[8] = {kTest, kTest, kNot, kNeg, kMul1, kImul1, kDiv, kIdiv};
        in.op = k[f]; in.torm = true;
        if (f < 2) { in.imm = true; immsize = op == 0xf6 ? 1 : in.size == 2 ? 2 : 4; }
        break; }
    case 0xfe: { int f; modrm(&f); bytes(); in.op = f == 0 ? kInc : f == 1 ? kDec : kBad; in.torm = true; break; }
    case 0xff: {
        int f; modrm(&f); in.torm = true;
        static const uint8_t k[8] = {kInc, kDec, kCallInd, kBad, kJmpInd, kBad, kPush, kBad};
        in.op = k[f];
        if (f >= 2) in.size = 8;
        break; }
    case 0x0f: {
        const uint8_t o = *p++;
        const int ss = pf3 ? 1 : pf2 ? 2 : p66 ? 3 : 0;  // ss, sd, pd, ps
        if (o >= 0x80 && o < 0x90) { in.op = kJcc; in.cc = o & 15; rel(4); break; }
        if (o >= 0x90 && o < 0xa0) { modrm(); in.reg = 0; bytes(); in.op = kSetcc; in.cc = o & 15; in.torm = true; break; }
        if (o >= 0x40 && o < 0x50) { modrm(); in.op = kCmov; in.cc = o & 15; break; }
        modrm();
        in.sub = ss;
        switch (o) {
        case 0x0b: in.op = kBad; break;
        case 0x0d: case 0x18: case 0x19: case 0x1f: in.op = kNop; break;
        case 0x10: case 0x11: in.torm = o & 1; in.op = ss == 1 ? kMovLow4 : ss == 2 ? kMovLow8 : kMovFull; break;
        case 0x12: case 0x13: case 0x16: case 0x17: in.torm = o & 1; in.srcsize = o & 4 ? 8 : 0; in.op = ss == 0 || ss == 3 ? kMovHalf : kBad; break;
        case 0x14: in.op = ss == 0 || ss == 3 ? kUnpck : kBad; break;
        case 0x28: case 0x29: in.torm = o & 1; in.op = kMovFull; break;
        case 0x6f: case 0x7f: in.torm = o == 0x7f; in.op = ss == 1 || ss == 3 ? kMovFull : kBad; break;
        case 0xe7: case 0x2b: in.torm = true; in.op = kMovFull; break;
        case 0x2a: in.op = ss == 1 || ss == 2 ? kCvtI2F : kBad; in.srcsize = w ? 8 : 4; break;
        case 0x2c: case 0x2d: in.op = ss == 1 || ss == 2 ? kCvtF2I : kBad; in.cc = o == 0x2d; in.size = w ? 8 : 4; break;
        case 0x2e: case 0x2f: in.op = ss == 0 || ss == 3 ? kComis : kBad; break;
        case 0x51: case 0x58: case 0x59: case 0x5c: case 0x5d: case 0x5e: case 0x5f: in.cc = o & 15; in.op = ss == 1 || ss == 2 ? kArithS : kArithP; break;
        case 0x54: case 0x55: case 0x56: case 0x57: in.cc = o & 3; in.op = kLogic; break;
        case 0xdb: in.cc = 0; in.op = ss == 3 ? kLogic : kBad; break;
        case 0xdf: in.cc = 1; in.op = ss == 3 ? kLogic : kBad; break;
        case 0xeb: in.cc = 2; in.op = ss == 3 ? kLogic : kBad; break;
        case 0xef: in.cc = 3; in.op = ss == 3 ? kLogic : kBad; break;
        case 0x5a: in.op = ss == 1 || ss == 2 ? kCvtFF : ss == 0 ? kCvtPs2Pd : kBad; break;
        case 0x5b: in.op = ss == 0 ? kCvtDq2Ps : kBad; break;
        case 0x6e: in.op = ss == 3 ? kMovdToX : kBad; in.size = w ? 8 : 4; break;
        case 0x7e:
            if (ss == 1) { in.op = kMovLow8; in.sub = 9; }
            else { in.op = ss == 3 ? kMovdFromX : kBad; in.torm = true; in.size = w ? 8 : 4; }
            break;
        case 0xd6: in.op = ss == 3 ? kMovLow8 : kBad; in.torm = true; in.sub = 9; break;
        case 0xc6: in.op = ss == 0 ? kShufps : kBad; immsize = 1; break;
        case 0x73: in.op = ss == 3 && !in.mem && ((in.reg & 7) == 3 || (in.reg & 7) == 7) ? kShiftX : kBad; in.cc = in.reg & 7; immsize = 1; break;
        case 0xaf: in.op = kImul2; break;
        case 0xba: in.op = in.reg & 4 ? kBitTest : kBad; in.cc = in.reg & 3; in.torm = in.imm = true; immsize = 1; break;  // bt, bts, btr, btc
        case 0xb6: case 0xb7: case 0xbe: case 0xbf: {
            in.op = o < 0xb8 ? kMovzx : kMovsx;
            in.srcsize = o & 1 ? 2 : 1;
            if (!(o & 1) && !rex && !in.mem && in.rm >= 4) { in.rm -= 4; in.high8rm = true; }
            break; }
        default: in.op = kBad;
        }
        break; }
    default: in.op = kBad;
    }
    if (immsize == 1) in.value = (int8_t)*p;
    else if (immsize == 2) { int16_t v; memcpy(&v, p, 2); in.value = v; }
    else if (immsize == 4) { int32_t v; memcpy(&v, p, 4); in.value = v; }
    else if (immsize == 8) memcpy(&in.value, p, 8);
    p += immsize;
    in.length = (uint8_t)(p - start);
    if (in.ripbase)
        in.disp += (int64_t)(rip + in.length);
    return in.op != kBad;
}

inline uint64_t Load(uint64_t a, int n) {
    switch (n) {
    case 1: return *(const uint8_t *)a;
    case 2: { uint16_t v; memcpy(&v, (void *)a, 2); return v; }
    case 4: { uint32_t v; memcpy(&v, (void *)a, 4); return v; }
    default: { uint64_t v; memcpy(&v, (void *)a, 8); return v; }
    }
}
inline void Store(uint64_t a, int n, uint64_t v) { memcpy((void *)a, &v, n); }
inline int64_t Sext(uint64_t v, int n) { const int s = 64 - n * 8; return (int64_t)(v << s) >> s; }
inline uint64_t Zext(uint64_t v, int n) { const int s = 64 - n * 8; return v << s >> s; }

struct SMachine {
    SX64Cpu &c;
    uint64_t Address(const SInsn &in) const {
        uint64_t a = (uint64_t)in.disp;
        if (in.base >= 0) a += c.r[in.base];
        if (in.index >= 0) a += c.r[in.index] << in.scale;
        return a;
    }
    uint64_t Get(int reg, int n, bool high) const { return Zext(high ? c.r[reg] >> 8 : c.r[reg], n); }
    void Put(int reg, int n, bool high, uint64_t v) {
        uint64_t &r = c.r[reg];
        if (n == 8) r = v;
        else if (n == 4) r = (uint32_t)v;
        else if (n == 2) r = (r & ~0xffffull) | (v & 0xffff);
        else if (high) r = (r & ~0xff00ull) | (v & 0xff) << 8;
        else r = (r & ~0xffull) | (v & 0xff);
    }
    uint64_t GetRm(const SInsn &in, int n) const { return in.mem ? Load(Address(in), n) : Get(in.rm, n, in.high8rm); }
    void PutRm(const SInsn &in, int n, uint64_t v) {
        if (in.mem) Store(Address(in), n, v);
        else Put(in.rm, n, in.high8rm, v);
    }
    void Flags(uint64_t result, int n, int cf, int of) {
        c.res = Sext(result, n);
        c.pf = (uint8_t)result;
        c.cf = (uint8_t)cf;
        c.of = (uint8_t)of;
    }
    bool Cond(int cc) const {
        bool v;
        switch (cc >> 1) {
        case 0: v = c.of; break;
        case 1: v = c.cf; break;
        case 2: v = c.res == 0; break;
        case 3: v = c.cf || c.res == 0; break;
        case 4: v = c.res < 0; break;
        case 5: v = !__builtin_parity(c.pf); break;
        case 6: v = (c.res < 0) != (bool)c.of; break;
        default: v = c.res == 0 || (c.res < 0) != (bool)c.of; break;
        }
        return v != (cc & 1);
    }
    uint64_t Alu(int op, uint64_t a, uint64_t b, int n) {
        const int msb = n * 8 - 1;
        uint64_t r;
        switch (op) {
        case kAdd: r = Zext(a + b, n); Flags(r, n, r < a, ((a ^ r) & (b ^ r)) >> msb & 1); return r;
        case kAdc: { const int cy = c.cf; r = Zext(a + b + cy, n); Flags(r, n, cy ? r <= a : r < a, ((a ^ r) & (b ^ r)) >> msb & 1); return r; }
        case kSub: case kCmp: r = Zext(a - b, n); Flags(r, n, a < b, ((a ^ b) & (a ^ r)) >> msb & 1); return r;
        case kSbb: { const int cy = c.cf; r = Zext(a - b - cy, n); Flags(r, n, cy ? a <= b : a < b, ((a ^ b) & (a ^ r)) >> msb & 1); return r; }
        case kAnd: case kTest: r = a & b; break;
        case kOr: r = a | b; break;
        default: r = a ^ b; break;
        }
        Flags(r, n, 0, 0);
        return r;
    }
};
template <class T> inline T Lane(const void *p, int i = 0) { T v; memcpy(&v, (const char *)p + i * sizeof(T), sizeof(T)); return v; }
template <class T> inline void SetLane(void *p, int i, T v) { memcpy((char *)p + i * sizeof(T), &v, sizeof(T)); }
template <class T> inline T Arith(int op, T a, T b) {
    switch (op) {
    case 1: return sizeof(T) == 4 ? (T)sqrtf((float)b) : (T)sqrt((double)b);
    case 8: return a + b;
    case 9: return a * b;
    case 12: return a - b;
    case 13: return a < b ? a : b;
    case 14: return a / b;
    default: return a > b ? a : b;
    }
}
template <class I, class T> inline I ToInt(T v, bool round) {
    if (round)
        v = sizeof(T) == 4 ? (T)rintf((float)v) : (T)rint((double)v);
    const T top = sizeof(I) == 4 ? (T)2147483648.0 : (T)9223372036854775808.0;
    return v >= -top && v < top ? (I)v : (I)((uint64_t)1 << (sizeof(I) * 8 - 1));
}

SInsn *Fetch(uint64_t rip, SInsn &local) {
    const uint64_t off = rip - (uint64_t)gRegion;
    if (off < kRegion) {
        if (SX64Image *im = gImages[off / kSlot]) {
            const size_t at = rip - (uint64_t)im->base;
            if (at < im->size) {
                SPage *page = __atomic_load_n(&im->pages[at >> 8], __ATOMIC_ACQUIRE);
                if (!page) {
                    std::lock_guard<std::mutex> lock(gLock);
                    page = im->pages[at >> 8];
                    if (!page) {
                        page = (SPage *)calloc(1, sizeof(SPage));
                        __atomic_store_n(&im->pages[at >> 8], page, __ATOMIC_RELEASE);
                    }
                }
                SInsn &in = page->insn[at & 255];
                uint8_t &valid = page->valid[at & 255];
                if (__atomic_load_n(&valid, __ATOMIC_ACQUIRE))
                    return &in;
                SInsn fresh;
                Decode((const uint8_t *)rip, rip, fresh);
                std::lock_guard<std::mutex> lock(gLock);
                if (!valid) {
                    in = fresh;
                    __atomic_store_n(&valid, 1, __ATOMIC_RELEASE);
                }
                return &in;
            }
        }
    }
    Decode((const uint8_t *)rip, rip, local);
    return &local;
}

const uint64_t kReturn = 0x7ff7c0dec0dec0d0ull;  // return address of the outermost call

uint64_t CallEngine(uint64_t target, SX64Cpu &c) {
    const uint64_t *stack = (const uint64_t *)c.r[4];  // rsp at the call; 4 home slots, then argument 5
    uint64_t a[8] = {c.r[1], c.r[2], c.r[8], c.r[9], stack[4], stack[5], stack[6], stack[7]};
    for (uint64_t &v : a)
        if (InCode(v))
            v = (uint64_t)X64Native((void *)v);
    return ((uint64_t(*)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t))target)(a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7]);
}
bool Unknown(SX64Cpu &c, uint64_t rip) {
    c.rip = rip;
    const uint8_t *p = (const uint8_t *)rip;
    snprintf(gError, sizeof(gError), "instruction %02x %02x %02x %02x %02x %02x %02x %02x at 0x%llx", p[0], p[1], p[2], p[3], p[4], p[5], p[6], p[7], (unsigned long long)rip);
    return false;
}
}  // namespace

const char *X64Error() { return gError; }

#ifdef __aarch64__
namespace {
#include "leq_x64_jit.inl"
}
#endif

bool X64Run(SX64Cpu &c, uint64_t stop, uint64_t maxsteps, uint64_t *left) {
    SMachine m{c};
    SInsn local;
    while (c.rip != stop) {
        if (maxsteps-- == 0)
            return true;
        const SInsn &in = *Fetch(c.rip, local);
        const uint64_t next = c.rip + in.length;
        const int n = in.size;
        c.rip = next;
        switch (in.op) {
        case kNop: break;
        case kAdd: case kOr: case kAdc: case kSbb: case kAnd: case kSub: case kXor:
            if (in.torm) {
                const uint64_t b = in.imm ? Zext(in.value, n) : m.Get(in.reg, n, in.high8reg);
                if (in.mem) {
                    const uint64_t a = m.Address(in);
                    Store(a, n, m.Alu(in.op, Load(a, n), b, n));
                } else
                    m.Put(in.rm, n, in.high8rm, m.Alu(in.op, m.Get(in.rm, n, in.high8rm), b, n));
            } else
                m.Put(in.reg, n, in.high8reg, m.Alu(in.op, m.Get(in.reg, n, in.high8reg), m.GetRm(in, n), n));
            break;
        case kCmp: case kTest: {
            const uint64_t rm = m.GetRm(in, n), o = in.imm ? Zext(in.value, n) : m.Get(in.reg, n, in.high8reg);
            if (in.torm) m.Alu(in.op, rm, o, n);
            else m.Alu(in.op, o, rm, n);
            break; }
        case kMov:
            if (in.torm) m.PutRm(in, n, m.Get(in.reg, n, in.high8reg));
            else m.Put(in.reg, n, in.high8reg, m.GetRm(in, n));
            break;
        case kMovImm: m.PutRm(in, n, in.value); break;
        case kLea: m.Put(in.reg, n, false, m.Address(in)); break;
        case kMovzx: m.Put(in.reg, n, false, m.GetRm(in, in.srcsize)); break;
        case kMovsx: m.Put(in.reg, n, false, (uint64_t)Sext(m.GetRm(in, in.srcsize), in.srcsize)); break;
        case kPush: {
            const uint64_t v = in.imm ? (uint64_t)in.value : m.GetRm(in, 8);
            c.r[4] -= 8;
            Store(c.r[4], 8, v);
            break; }
        case kPop: {
            const uint64_t v = Load(c.r[4], 8);
            c.r[4] += 8;
            c.r[in.rm] = v;
            break; }
        case kInc: case kDec: {
            const uint8_t cf = c.cf;
            const uint64_t v = m.GetRm(in, n);
            m.PutRm(in, n, m.Alu(in.op == kInc ? kAdd : kSub, v, 1, n));
            c.cf = cf;
            break; }
        case kNot: m.PutRm(in, n, ~m.GetRm(in, n)); break;
        case kNeg: { const uint64_t v = m.GetRm(in, n); m.PutRm(in, n, m.Alu(kSub, 0, v, n)); break; }
        case kMul1: case kImul1: {
            const uint64_t v = m.GetRm(in, n);
            if (n == 8) {
                const unsigned __int128 r = in.op == kImul1 ? (unsigned __int128)((__int128)(int64_t)c.r[0] * (int64_t)v) : (unsigned __int128)c.r[0] * v;
                c.r[0] = (uint64_t)r;
                c.r[2] = (uint64_t)(r >> 64);
                const bool o = in.op == kImul1 ? (int64_t)c.r[2] != (int64_t)c.r[0] >> 63 : c.r[2] != 0;
                m.Flags(c.r[0], 8, o, o);
            } else {
                const uint64_t a = m.Get(0, n, false);
                const uint64_t r = in.op == kImul1 ? (uint64_t)(Sext(a, n) * Sext(v, n)) : a * v;
                const bool o = in.op == kImul1 ? Sext(r, n) != (int64_t)r : Zext(r, n) != r;
                if (n == 1) m.Put(0, 2, false, r);
                else { m.Put(0, n, false, r); m.Put(2, n, false, r >> (n * 8)); }
                m.Flags(r, n, o, o);
            }
            break; }
        case kDiv: case kIdiv: {
            const uint64_t v = m.GetRm(in, n);
            if (v == 0 || n == 1) return Unknown(c, next - in.length);
            if (in.op == kIdiv) {
                const __int128 a = n == 8 ? (__int128)((unsigned __int128)c.r[2] << 64 | c.r[0]) : (__int128)Sext(m.Get(2, n, false) << (n * 8) | m.Get(0, n, false), n * 2);
                const __int128 q = a / Sext(v, n), r = a % Sext(v, n);
                m.Put(0, n, false, (uint64_t)q);
                m.Put(2, n, false, (uint64_t)r);
            } else {
                const unsigned __int128 a = n == 8 ? (unsigned __int128)c.r[2] << 64 | c.r[0] : m.Get(2, n, false) << (n * 8) | m.Get(0, n, false);
                m.Put(0, n, false, (uint64_t)(a / v));
                m.Put(2, n, false, (uint64_t)(a % v));
            }
            break; }
        case kImul2: case kImul3: {
            const int64_t a = Sext(m.GetRm(in, n), n), b = in.op == kImul3 ? in.value : Sext(m.Get(in.reg, n, false), n);
            int64_t r;
            const bool o = __builtin_mul_overflow(a, b, &r) || Sext(r, n) != r;
            m.Put(in.reg, n, false, (uint64_t)r);
            m.Flags(r, n, o, o);
            break; }
        case kBitTest: {
            const uint64_t v = m.GetRm(in, n), bit = 1ull << (in.value & (n * 8 - 1));
            c.cf = (v & bit) != 0;
            if (in.cc)
                m.PutRm(in, n, in.cc == 1 ? v | bit : in.cc == 2 ? v & ~bit : v ^ bit);
            break; }
        case kRol: case kRor: case kShl: case kShr: case kSar: {
            const int count = (int)(in.imm ? in.value : c.r[1]) & (n == 8 ? 63 : 31), bits = n * 8;
            const uint64_t v = m.GetRm(in, n);
            if (count == 0) {
                m.PutRm(in, n, v);
                break;
            }
            uint64_t r;
            int cf, of;
            if (in.op == kShl) {
                r = Zext(count < 64 ? v << count : 0, n);
                cf = count <= bits ? v >> (bits - count) & 1 : 0;
                of = (r >> (bits - 1) & 1) ^ cf;
            } else if (in.op == kShr) {
                r = v >> count;
                cf = v >> (count - 1) & 1;
                of = v >> (bits - 1) & 1;
            } else if (in.op == kSar) {
                const int64_t s = Sext(v, n);
                r = Zext(s >> count, n);
                cf = s >> (count - 1) & 1;
                of = 0;
            } else {
                const int k = count % bits;
                r = k == 0 ? v : in.op == kRol ? Zext(v << k | v >> (bits - k), n) : Zext(v >> k | v << (bits - k), n);
                c.cf = in.op == kRol ? r & 1 : r >> (bits - 1) & 1;
                c.of = in.op == kRol ? (r >> (bits - 1) & 1) ^ c.cf : (r >> (bits - 1) ^ r >> (bits - 2)) & 1;
                m.PutRm(in, n, r);
                break;
            }
            m.PutRm(in, n, r);
            m.Flags(r, n, cf, of);
            break; }
        case kCwde: m.Put(0, n, false, (uint64_t)Sext(c.r[0], n / 2)); break;
        case kCdq: m.Put(2, n, false, (uint64_t)(Sext(c.r[0], n) >> 63)); break;
        case kXchg: {
            const uint64_t a = m.GetRm(in, n), b = m.Get(in.reg, n, in.high8reg);
            m.PutRm(in, n, b);
            m.Put(in.reg, n, in.high8reg, a);
            break; }
        case kJcc: if (m.Cond(in.cc)) c.rip = (uint64_t)in.value; break;
        case kJmp: c.rip = (uint64_t)in.value; break;
        case kSetcc: m.PutRm(in, 1, m.Cond(in.cc)); break;
        case kCmov: { const uint64_t v = m.GetRm(in, n); m.Put(in.reg, n, false, m.Cond(in.cc) ? v : m.Get(in.reg, n, false)); break; }
        case kCall:
            c.r[4] -= 8;
            Store(c.r[4], 8, next);
            c.rip = (uint64_t)in.value;
            break;
        case kCallInd: {
            const uint64_t target = m.GetRm(in, 8);
            if (InImage(target)) {
                c.r[4] -= 8;
                Store(c.r[4], 8, next);
                c.rip = target;
            } else {
                if (target < 0x10000) {
                    c.rip = next - in.length;
                    snprintf(gError, sizeof(gError), "call of address 0x%llx at 0x%llx", (unsigned long long)target, (unsigned long long)c.rip);
                    return false;
                }
                c.r[0] = CallEngine(target, c);
            }
            break; }
        case kJmpInd: {
            const uint64_t target = m.GetRm(in, 8);
            if (InImage(target))
                c.rip = target;
            else {  // a tail call: the return address is on the stack already
                c.r[4] += 8;
                c.r[0] = CallEngine(target, c);
                c.r[4] -= 8;
                c.rip = Load(c.r[4], 8);
                c.r[4] += 8;
            }
            break; }
        case kRet: c.rip = Load(c.r[4], 8); c.r[4] += 8 + (in.value & 0xffff); break;

        case kMovFull:
            if (in.torm) {
                if (in.mem) memcpy((void *)m.Address(in), c.x[in.reg], 16);
                else memcpy(c.x[in.rm], c.x[in.reg], 16);
            } else
                memcpy(c.x[in.reg], in.mem ? (void *)m.Address(in) : c.x[in.rm], 16);
            break;
        case kMovLow4: case kMovLow8: {
            const int k = in.op == kMovLow4 ? 4 : 8;
            if (in.mem) {
                if (in.torm) memcpy((void *)m.Address(in), c.x[in.reg], k);
                else {
                    uint8_t v[16] = {};
                    memcpy(v, (void *)m.Address(in), k);
                    memcpy(c.x[in.reg], v, 16);
                }
            } else {
                uint8_t *d = c.x[in.torm ? in.rm : in.reg];
                memmove(d, c.x[in.torm ? in.reg : in.rm], k);
                if (in.sub == 9) memset(d + 8, 0, 8);  // movq clears the high half
            }
            break; }
        case kMovHalf:
            if (in.torm) memcpy((void *)m.Address(in), c.x[in.reg] + in.srcsize, 8);
            else if (in.mem) memcpy(c.x[in.reg] + in.srcsize, (void *)m.Address(in), 8);
            else memmove(c.x[in.reg] + in.srcsize, c.x[in.rm] + (in.srcsize ? 0 : 8), 8);  // movlhps, movhlps
            break;
        case kMovdToX: { uint64_t v[2] = {m.GetRm(in, n), 0}; memcpy(c.x[in.reg], v, 16); break; }
        case kMovdFromX: m.PutRm(in, n, n == 8 ? Lane<uint64_t>(c.x[in.reg]) : Lane<uint32_t>(c.x[in.reg])); break;
        default: {
            // SSE operations with a second operand from r/m
            uint8_t b[16];
            uint8_t *d = c.x[in.reg];
            const bool full = in.op == kLogic || in.op == kArithP || in.op == kCvtDq2Ps || in.op == kShufps || in.op == kUnpck;
            if (in.op != kCvtI2F && in.op != kShiftX) {
                if (in.mem) memcpy(b, (void *)m.Address(in), full ? 16 : in.op == kCvtPs2Pd || in.sub == 2 || in.sub == 3 ? 8 : 4);
                else memcpy(b, c.x[in.rm], 16);
            }
            switch (in.op) {
            case kLogic:
                for (int i = 0; i < 2; ++i) {
                    const uint64_t x = Lane<uint64_t>(d, i), y = Lane<uint64_t>(b, i);
                    SetLane<uint64_t>(d, i, in.cc == 0 ? x & y : in.cc == 1 ? ~x & y : in.cc == 2 ? x | y : x ^ y);
                }
                break;
            case kArithS:
                if (in.sub == 1) SetLane<float>(d, 0, Arith(in.cc, Lane<float>(d), Lane<float>(b)));
                else SetLane<double>(d, 0, Arith(in.cc, Lane<double>(d), Lane<double>(b)));
                break;
            case kArithP:
                if (in.sub == 0) for (int i = 0; i < 4; ++i) SetLane<float>(d, i, Arith(in.cc, Lane<float>(d, i), Lane<float>(b, i)));
                else for (int i = 0; i < 2; ++i) SetLane<double>(d, i, Arith(in.cc, Lane<double>(d, i), Lane<double>(b, i)));
                break;
            case kComis: {
                const double x = in.sub ? Lane<double>(d) : Lane<float>(d), y = in.sub ? Lane<double>(b) : Lane<float>(b);
                const bool un = isnan(x) || isnan(y);
                c.res = un || x == y ? 0 : 1;
                c.pf = un ? 0 : 1;
                c.cf = un || x < y;
                c.of = 0;
                break; }
            case kCvtI2F: {
                const int64_t v = Sext(m.GetRm(in, in.srcsize), in.srcsize);
                if (in.sub == 1) SetLane<float>(d, 0, (float)v);
                else SetLane<double>(d, 0, (double)v);
                break; }
            case kCvtF2I: {
                const bool rnd = in.cc;
                if (n == 8) c.r[in.reg] = in.sub == 1 ? ToInt<int64_t>(Lane<float>(b), rnd) : ToInt<int64_t>(Lane<double>(b), rnd);
                else c.r[in.reg] = (uint32_t)(in.sub == 1 ? ToInt<int32_t>(Lane<float>(b), rnd) : ToInt<int32_t>(Lane<double>(b), rnd));
                break; }
            case kCvtFF:
                if (in.sub == 1) SetLane<double>(d, 0, Lane<float>(b));
                else SetLane<float>(d, 0, (float)Lane<double>(b));
                break;
            case kCvtPs2Pd: { const float x = Lane<float>(b), y = Lane<float>(b, 1); SetLane<double>(d, 0, x); SetLane<double>(d, 1, y); break; }
            case kCvtDq2Ps: for (int i = 0; i < 4; ++i) SetLane<float>(d, i, (float)Lane<int32_t>(b, i)); break;
            case kShufps: {
                const uint32_t v[4] = {Lane<uint32_t>(d, in.value & 3), Lane<uint32_t>(d, in.value >> 2 & 3), Lane<uint32_t>(b, in.value >> 4 & 3), Lane<uint32_t>(b, in.value >> 6 & 3)};
                memcpy(d, v, 16);
                break; }
            case kUnpck:
                if (in.sub == 0) { const uint32_t v[4] = {Lane<uint32_t>(d), Lane<uint32_t>(b), Lane<uint32_t>(d, 1), Lane<uint32_t>(b, 1)}; memcpy(d, v, 16); }
                else SetLane<uint64_t>(d, 1, Lane<uint64_t>(b));
                break;
            case kShiftX: {
                uint8_t v[16] = {};
                const int k = (in.value & 0xff) > 15 ? 16 : (int)in.value;
                if (in.cc == 3) memcpy(v, c.x[in.rm] + k, 16 - k);
                else memcpy(v + k, c.x[in.rm], 16 - k);
                memcpy(c.x[in.rm], v, 16);
                break; }
            default: return Unknown(c, next - in.length);
            }
        } }
    }
    if (left)
        *left = maxsteps;
    return true;
}

// ---- for the test

bool X64Decode(const uint8_t *code, SX64Insn &d) {
    SInsn in;
    if (!Decode(code, 0, in))
        return false;
    memset(&d, 0, sizeof(d));
    d.length = in.length;
    d.base = in.base;
    d.index = in.index;
    d.scale = in.scale;
    d.mem = in.mem && in.op != kLea && in.op != kNop;
    d.ripbase = in.ripbase;
    d.disp = in.ripbase ? in.disp - in.length : in.disp;
    d.control = in.op == kJmp || in.op == kJcc || in.op == kCall || in.op == kJmpInd || in.op == kCallInd || in.op == kRet;
    if (in.ripbase)
        for (int i = 1; i + 4 <= in.length; ++i)
            if (Lane<int32_t>(code + i) == d.disp && (code[i - 1] & 0xc7) == 5) {
                d.dispat = i;
                break;
            }
    const uint32_t all = 0x8c5;  // of sf zf pf cf
    d.flags = all;
    if (in.op == kMul1 || in.op == kImul1 || in.op == kImul2 || in.op == kImul3) d.flags = 0x801;
    if (in.op == kDiv || in.op == kIdiv) d.flags = 0;
    if (in.op == kBitTest) d.flags = 1;
    if (in.op >= kRol && in.op <= kSar) d.flags = in.imm && in.value == 1 ? all : in.imm ? 0xc5 : 0xc4;
    return true;
}
uint64_t X64Flags(const SX64Cpu &c) {
    return (uint64_t)c.cf | (uint64_t)!__builtin_parity(c.pf) << 2 | (uint64_t)(c.res == 0) << 6 | (uint64_t)(c.res < 0) << 7 | (uint64_t)c.of << 11;
}
void X64SetFlags(SX64Cpu &c, uint64_t f) {  // zero and negative at once does not exist: negative wins
    c.cf = f & 1;
    c.of = f >> 11 & 1;
    c.pf = f >> 2 & 1 ? 0 : 1;
    c.res = f >> 7 & 1 ? -1 : f >> 6 & 1 ? 0 : 1;
}

// ---- images

static void Reserve() {  // the images, and behind them room for their translated code; on a multiple of kRegion, which the stubs of the translator use
    if (gRegion) return;
    uint8_t *const all = (uint8_t *)mmap(nullptr, 3 * kRegion, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
    if (all == MAP_FAILED) {
        Log("[ERROR] x64: no address space for the modules");
        abort();
    }
    gRegion = (uint8_t *)(((uint64_t)all + kRegion - 1) & ~(uint64_t)(kRegion - 1));
    if (gRegion != all) munmap(all, gRegion - all);
    munmap(gRegion + 2 * kRegion, all + kRegion - gRegion);
    gUsed.assign(kRegion / kSlot, 0);
}

SX64Image *X64Load(const void *file, size_t size, const char *name) {
    const uint8_t *f = (const uint8_t *)file;
    if (size < 0x200 || f[0] != 'M' || f[1] != 'Z')
        return nullptr;
    const uint32_t pe = Lane<uint32_t>(f + 0x3c);
    if (pe + 0x108 > size || Lane<uint32_t>(f + pe) != 0x4550 || Lane<uint16_t>(f + pe + 4) != 0x8664)
        return nullptr;
    const uint8_t *opt = f + pe + 24;
    const int sections = Lane<uint16_t>(f + pe + 6);
    const uint32_t imagesize = Lane<uint32_t>(opt + 56), headers = Lane<uint32_t>(opt + 60);
    const uint32_t importrva = Lane<uint32_t>(opt + 112 + 8), relocrva = Lane<uint32_t>(opt + 112 + 40), relocsize = Lane<uint32_t>(opt + 112 + 44);
    if (importrva && Lane<uint32_t>(opt + 112 + 12))
        return Log("x64 module %s has imports, not supported", name), nullptr;
    const uint32_t codesize = Lane<uint32_t>(opt + 4);
    size_t slots = (imagesize + kSlot - 1) / kSlot;
#ifdef __aarch64__
    slots = std::max(slots, (size_t)(codesize * 2ull + (128 << 10) + kSlot - 1) / kSlot);  // the translated code is up to 1.7 times as long, with its tables
#endif
    size_t at = 0, run = 0;
    {
        std::lock_guard<std::mutex> lock(gLock);
        Reserve();
        for (; at < gUsed.size() && run < slots; ++at)
            run = gUsed[at] ? 0 : run + 1;
        if (run < slots)
            return Log("no room for x64 module %s", name), nullptr;
        at -= slots;
        for (size_t i = 0; i < slots; ++i) gUsed[at + i] = 1;
    }
    SX64Image *im = new SX64Image;  // nobody else sees it before it is complete
    im->slots = slots;
    im->base = gRegion + at * kSlot;
    im->size = imagesize;
    snprintf(im->name, sizeof(im->name), "%s", name);
    im->pages.assign((imagesize >> 8) + 1, nullptr);
    im->exports = Lane<uint32_t>(opt + 112);
    im->codebegin = ~0ull;
    im->codeend = 0;
    mprotect(im->base, (imagesize + 4095) & ~4095u, PROT_READ | PROT_WRITE);  // never executable: a jump of the engine into it must fault
    memcpy(im->base, f, headers < size ? headers : size);
    const uint8_t *sec = opt + Lane<uint16_t>(f + pe + 20);
    for (int i = 0; i < sections; ++i, sec += 40) {
        const uint32_t vsize = Lane<uint32_t>(sec + 8), rva = Lane<uint32_t>(sec + 12), rawsize = Lane<uint32_t>(sec + 16), raw = Lane<uint32_t>(sec + 20);
        const uint32_t n = rawsize < vsize ? rawsize : vsize;
        if (raw + (uint64_t)n <= size && rva + (uint64_t)n <= imagesize)
            memcpy(im->base + rva, f + raw, n);
        if (Lane<uint32_t>(sec + 36) & 0x20000000) {  // executable
            im->codebegin = std::min(im->codebegin, (uint64_t)im->base + rva);
            im->codeend = std::max(im->codeend, (uint64_t)im->base + rva + vsize);
        }
    }
    bool fixedcode = true;  // the code does not depend on the place of the image: so it is with all scripts
    const int64_t delta = (int64_t)im->base - Lane<int64_t>(opt + 24);
    for (uint32_t o = 0; relocrva && o + 8 <= relocsize;) {
        const uint8_t *block = im->base + relocrva + o;
        const uint32_t page = Lane<uint32_t>(block), bytes = Lane<uint32_t>(block + 4);
        if (bytes < 8)
            break;
        for (uint32_t k = 8; k + 2 <= bytes; k += 2) {
            const uint16_t e = Lane<uint16_t>(block + k);
            if (e >> 12 == 10) {
                uint8_t *where = im->base + page + (e & 0xfff);
                SetLane<int64_t>(where, 0, Lane<int64_t>(where) + delta);
                fixedcode &= (uint64_t)where + 8 <= im->codebegin || (uint64_t)where >= im->codeend;
            }
        }
        o += bytes;
    }
#ifdef __aarch64__
    JitPrepare(im, at, fixedcode ? JitHash(file, size) | 1 : 0);
#else
    std::lock_guard<std::mutex> lock(gLock);
    for (size_t i = 0; i < slots; ++i) gImages[at + i] = im;
#endif
    return im;
}

SX64Image *X64LoadFile(const char *path) {
    std::string p(path);
    for (char &c : p)
        if (c == '\\')
            c = '/';
    FILE *f = fopen(p.c_str(), "rb");
    if (!f)
        return Log("no script module %s", p.c_str()), nullptr;
    std::vector<uint8_t> data;
    fseek(f, 0, SEEK_END);
    data.resize(ftell(f));
    rewind(f);
    const size_t n = fread(data.data(), 1, data.size(), f);
    fclose(f);
    const size_t slash = p.rfind('/');
    return X64Load(data.data(), n, p.c_str() + (slash == std::string::npos ? 0 : slash + 1));
}

void X64Unload(SX64Image *im) {
    if (!im)
        return;
    std::lock_guard<std::mutex> lock(gLock);
    const size_t at = (im->base - gRegion) / kSlot, slots = im->slots;
    {
#ifdef __aarch64__
        std::lock_guard<std::mutex> l(gJitLock);  // the background thread looks for the image under this lock, and puts code there
        gJobState[at] = 0;
        if (im->jitlow) JitFree(*im);
#endif
        for (size_t i = 0; i < slots; ++i) gUsed[at + i] = 0, gImages[at + i] = nullptr;
    }
    madvise(im->base, slots * kSlot, MADV_DONTNEED);
    mprotect(im->base, slots * kSlot, PROT_NONE);
    for (SPage *p : im->pages)
        free(p);
    delete im;  // the thunks stay: they hold an address and are good for the next image there
}

void *X64Export(SX64Image *im, const char *name) {
    if (!im || !im->exports)
        return nullptr;
    const uint8_t *d = im->base + im->exports;
    const uint32_t count = Lane<uint32_t>(d + 24), funcs = Lane<uint32_t>(d + 28), names = Lane<uint32_t>(d + 32), ords = Lane<uint32_t>(d + 36);
    for (uint32_t i = 0; i < count; ++i)
        if (!strcmp((const char *)im->base + Lane<uint32_t>(im->base + names, i), name))
            return im->base + Lane<uint32_t>(im->base + funcs, Lane<uint16_t>(im->base + ords, i));
    return nullptr;
}

// ---- calls from the engine

// Property debug.leq.x64, read once: 0 interpreter, 1 (default) translated code. X64SetMode changes it at any time; calls that run go on as they began.
int X64Mode() {
#ifdef __aarch64__
    int mode = __atomic_load_n(&gJitMode, __ATOMIC_RELAXED);
    if (mode < 0) {
        mode = 1;
#if defined(__ANDROID__) && !defined(LEQ_X64_TEST)
        char prop[PROP_VALUE_MAX] = "";
        if (__system_property_get("debug.leq.x64", prop) > 0) mode = atoi(prop) != 0;
        Log(mode ? "scripts: translated to arm64" : "scripts: interpreter");
#endif
        __atomic_store_n(&gJitMode, mode, __ATOMIC_RELAXED);
    }
    return mode;
#else
    return 0;
#endif
}
void X64SetMode(int mode) {
#ifdef __aarch64__
    __atomic_store_n(&gJitMode, mode, __ATOMIC_RELAXED);
#endif
}
const SX64JitStats &X64Stats() { return gX64Jit; }
void X64SetFolder(const char *path) {
#ifdef __aarch64__
    if (path && *path && mkdir(path, 0700) && errno != EEXIST) {
        Log("[WARNING] x64: no folder %s for translated code", path);
        path = nullptr;
    }
    gJitFolder = path ? path : "";
#endif
}

bool X64Describe(uint64_t pc, char *out, size_t size) {  // for the crash log: an address in an image or in translated code
    const SX64Image *im = nullptr;
    uint64_t rva = 0;
    if (InImage(pc)) {
        im = gImages[(pc - (uint64_t)gRegion) / kSlot];
        rva = im ? pc - (uint64_t)im->base : 0;
    }
#ifdef __aarch64__
    else if (pc - ((uint64_t)gRegion + kRegion) < kRegion) {
        im = gImages[(pc - (uint64_t)gRegion - kRegion) / kSlot];
        // The lock may be held by the thread that crashed, or by one that is stopped: then without the list that grows
        bool locked = false;
        for (int i = 0; im && !locked && i < 20; ++i) if (!(locked = gJitLock.try_lock())) usleep(1000);
        const uint32_t at = im ? (uint32_t)(pc - (uint64_t)JitCode(*im)) : 0;
        uint32_t best = 0;
        for (uint32_t i = 0; im && i < im->wholecount; ++i) {
            const uint32_t *p = im->wholeplaces + i * 2;
            if (p[0] <= at && p[0] >= best) best = p[0], rva = p[1];
        }
        if (locked) {
            for (auto &p : im->places)
                if (p.first <= at && p.first >= best) best = p.first, rva = p.second;
            gJitLock.unlock();
        }
        if (!best || at - best > 0x10000) im = nullptr;
    }
#endif
    if (!im) return false;
    snprintf(out, size, "script %s+0x%llx%s", im->name, (unsigned long long)rva, InImage(pc) ? "" : " (translated, near)");
    return true;
}

static const size_t kStack = 256 << 10;
static std::vector<void *> gStacks;
static std::mutex gStackLock;
static void *gStackSlots[64][2];  // the stacks the last calls on this host stack used, without a lock: one for the engine's call, one for the call back out of it

static __attribute__((noinline)) void *MoreStack() {
    void *stack = nullptr;
    {
        std::lock_guard<std::mutex> lock(gStackLock);
        if (!gStacks.empty()) {
            stack = gStacks.back();
            gStacks.pop_back();
        }
    }
    if (!stack) {  // a fiber may change threads inside a call: a stack belongs to a call, not to a thread
        stack = mmap(nullptr, kStack, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        if (stack == MAP_FAILED) {
            Log("[ERROR] x64: no memory for a stack");
            abort();
        }
        mprotect(stack, 4096, PROT_NONE);  // an overflow must fault, not write over another mapping
    }
    return stack;
}
static __attribute__((noinline)) void KeepStack(void *stack) {
    std::lock_guard<std::mutex> lock(gStackLock);
    gStacks.push_back(stack);
}
struct SStack {  // for one call
    void **const slot;
    void *stack;
    explicit SStack(void *frame) : slot(gStackSlots[((uint64_t)frame >> 16) * 0x9e3779b97f4a7c15ull >> 58]) {
        if (!(stack = __atomic_exchange_n(slot, nullptr, __ATOMIC_ACQUIRE)) && !(stack = __atomic_exchange_n(slot + 1, nullptr, __ATOMIC_ACQUIRE))) stack = MoreStack();
    }
    ~SStack() {
        void *none = nullptr, *none2 = nullptr;
        if (!__atomic_compare_exchange_n(slot, &none, stack, false, __ATOMIC_RELEASE, __ATOMIC_RELAXED) &&
            !__atomic_compare_exchange_n(slot + 1, &none2, stack, false, __ATOMIC_RELEASE, __ATOMIC_RELAXED)) KeepStack(stack);
    }
    uint64_t *Top() const { return (uint64_t *)((char *)stack + kStack - 256); }
};

uint64_t X64Call(void *address, const uint64_t *args, int count) {
    const SStack stack(__builtin_frame_address(0));
    uint64_t *sp = stack.Top();
#ifdef __aarch64__
    void *const code = X64Mode() ? JitFind((uint64_t)address) : nullptr;
#else
    void *const code = nullptr;
#endif
    uint64_t result;
    SX64Cpu c;
    if (!code) memset(&c, 0, sizeof(c));
    c.r[1] = count > 0 ? args[0] : 0;
    c.r[2] = count > 1 ? args[1] : 0;
    c.r[8] = count > 2 ? args[2] : 0;
    c.r[9] = count > 3 ? args[3] : 0;
    for (int i = 4; i < count; ++i)
        sp[i] = args[i];
    *--sp = kReturn;
    c.r[4] = (uint64_t)sp;
    c.rip = (uint64_t)address;
    c.res = 1;
    uint64_t left = ~0ull;
#if defined(__ANDROID__) && !defined(LEQ_X64_TEST)
    SX64Image *const image = Prof() && InImage((uint64_t)address) ? gImages[((uint64_t)address - (uint64_t)gRegion) / kSlot] : nullptr;
    unsigned id = image ? __atomic_load_n(&image->prof, __ATOMIC_ACQUIRE) : 0;
    if (image && !id) {
        id = ProfName((std::string("script ") + image->name).c_str());
        __atomic_store_n(&image->prof, id, __ATOMIC_RELEASE);
    }
    CProfZone zone(SProfId{id});
#endif
    bool ok = true;
#ifdef __aarch64__
    if (code) {
        const uint64_t four[4] = {c.r[1], c.r[2], c.r[8], c.r[9]};
        result = leqX64JitEnter(code, (uint64_t)sp, four, gRegion);
    } else
#endif
    {
        ok = X64Run(c, kReturn, ~0ull, &left);
        result = c.r[0];
    }
#if defined(__ANDROID__) && !defined(LEQ_X64_TEST)
    if (image) {
        zone.arg = (unsigned)(~0ull - left);
        ProfAdd(kProfScripts);
        ProfAdd(kProfScriptInsns, ~0ull - left);
    }
#endif
    if (!ok) {
        SX64Image *im = InImage((uint64_t)address) ? gImages[((uint64_t)address - (uint64_t)gRegion) / kSlot] : nullptr;
        Log("[ERROR] x64 module %s, function 0x%lx:", im ? im->name : "?", im ? (unsigned long)((uint64_t)address - (uint64_t)im->base) : 0ul);
        Log("[ERROR] x64 %s", gError);
        abort();
    }
    return result;
}

#ifdef __aarch64__
extern "C" uint64_t leqX64Enter(const uint64_t *args, void *address) {
    // X64Call without what a translated function does not need. The engine calls 1,700 to 11,000 of them a frame, most as short as "give me this variable"
#if defined(__ANDROID__) && !defined(LEQ_X64_TEST)
    if (!Prof())
#endif
    if (void *const code = __atomic_load_n(&gJitMode, __ATOMIC_RELAXED) == 1 ? JitFind((uint64_t)address) : nullptr) {
        const SStack stack(__builtin_frame_address(0));
        uint64_t *const sp = stack.Top();
        memcpy(sp + 4, args + 4, 32);
        sp[-1] = kReturn;
        return leqX64JitEnter(code, (uint64_t)(sp - 1), args, gRegion);
    }
    return X64Call(address, args, 8);
}
// x16 = the x86-64 address
extern "C" __attribute__((naked)) void leqX64Thunk() {
    asm volatile("stp x29, x30, [sp, #-80]!\n mov x29, sp\n"
                 "stp x0, x1, [sp, #16]\n stp x2, x3, [sp, #32]\n stp x4, x5, [sp, #48]\n stp x6, x7, [sp, #64]\n"
                 "add x0, sp, #16\n mov x1, x16\n bl leqX64Enter\n"
                 "ldp x29, x30, [sp], #80\n ret");
}
// The thunks in a table that only grows, so that a look needs no lock: scripts hand about two functions to the engine for each expression they evaluate, on all
// threads. A thunk holds an address, not an image: it stays when a script is unloaded and is good for the next one there.
struct SThunks {
    size_t mask, used;
    struct SRow { uint64_t address; void *thunk; } row[1];
};
static SThunks *gThunks;
static size_t ThunkRow(const SThunks &t, uint64_t address) {  // its row, or the empty one where it belongs
    size_t i = address * 0x9e3779b97f4a7c15ull >> 32 & t.mask;
    for (;; i = (i + 1) & t.mask) {
        const uint64_t a = __atomic_load_n(&t.row[i].address, __ATOMIC_ACQUIRE);  // written after the thunk
        if (a == address || !a) return i;
    }
}
static __attribute__((noinline)) void *NewThunk(void *address);
void *X64Native(void *address) {
    if (!InCode((uint64_t)address))
        return address;
    if (const SThunks *t = __atomic_load_n(&gThunks, __ATOMIC_ACQUIRE)) {
        const SThunks::SRow &r = t->row[ThunkRow(*t, (uint64_t)address)];
        if (__atomic_load_n(&r.address, __ATOMIC_ACQUIRE)) return r.thunk;
    }
    return NewThunk(address);
}
static void *NewThunk(void *address) {
    static std::mutex lock;
    static uint32_t *next, *end;
    std::lock_guard<std::mutex> l(lock);
    SThunks *t = gThunks;
    if (!t || t->used * 2 > t->mask) {  // twice as large; the old one stays, somebody may read it: all of them together are smaller than the new one
        const size_t rows = t ? (t->mask + 1) * 2 : 4096;
        SThunks *n = (SThunks *)calloc(1, sizeof(SThunks) + rows * sizeof(SThunks::SRow));
        n->mask = rows - 1;
        for (size_t i = 0; t && i <= t->mask; ++i)
            if (t->row[i].address) n->row[ThunkRow(*n, t->row[i].address)] = t->row[i], ++n->used;
        __atomic_store_n(&gThunks, t = n, __ATOMIC_RELEASE);
    }
    SThunks::SRow &r = t->row[ThunkRow(*t, (uint64_t)address)];
    if (r.address) return r.thunk;
    if (next == end) {
        next = (uint32_t *)mmap(nullptr, 1 << 16, PROT_READ | PROT_WRITE | PROT_EXEC, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        if (next == MAP_FAILED) {
            Log("[ERROR] no executable memory for thunks");
            abort();
        }
        end = next + (1 << 14);
    }
    uint32_t *code = next;
    next += 8;
    code[0] = 0x58000090;  // ldr x16, #16
    code[1] = 0x580000b1;  // ldr x17, #20
    code[2] = 0xd61f0220;  // br x17
    code[3] = 0xd503201f;
    const uint64_t data[2] = {(uint64_t)address, (uint64_t)&leqX64Thunk};
    memcpy(code + 4, data, 16);
    __builtin___clear_cache((char *)code, (char *)(code + 8));
    r.thunk = code;
    __atomic_store_n(&r.address, (uint64_t)address, __ATOMIC_RELEASE);
    ++t->used;
    return code;
}
#else
void *X64Native(void *address) { return address; }
#endif
}  // namespace NLeq

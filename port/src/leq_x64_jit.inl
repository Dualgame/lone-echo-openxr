// Part of leq_x64.cpp (arm64 only): translates the functions of the level scripts to arm64 code: a whole script in the background when it is loaded, kept in a
// file for the next start; a function that is missing then, when it is first called.
// One x86-64 instruction at a time, no optimiser: the guest registers live in host registers, flags are made only where they are read.
//
// Host registers in translated code
//   x0 x1 x2 x3 = rcx rdx r8 r9 (the arguments, in place for an engine function), x8 = rax, x9 x10 = r10 r11
//   x19 = rbx, x20 = rsp (the stack of the script, not of the host), x21 rbp, x22 rsi, x23 rdi, x24..x27 = r12..r15; x28 = gRegion
//   v0..v5 = xmm0..5, v8..v17 = xmm6..15; free: x11..x15, x16 and x17 around calls, v20..v23. Never x18.
// What Win64 lets a callee destroy is not kept over calls. The return address is not written to the stack of the script.
// Flags: NZCV after a subtraction; an addition or a logic operation turns C around (cfinv) if somebody reads it. After comiss: NZCV of fcmp.

const uint8_t kG[16] = {8, 0, 1, 19, 20, 21, 22, 23, 2, 3, 9, 10, 24, 25, 26, 27};
inline int VReg(int x) { return x < 6 ? x : x + 2; }

// Where the code of an image lies: always kRegion above the image. The distance is fixed, and no instruction holds an absolute address, so the same code
// is good at every place and can come from a file (below: the cache).
//   first page: the stubs, which hold the addresses of this process    then: the whole script, translated at once    from the end down: single functions
const size_t kJitUnit = 64 << 10, kJitPage = 4096;
std::mutex gJitLock;             // translated code of all images, and gImages against the background thread; held for moments only. Order: gLock, gJitLock
int gJitMode = -1;               // -1: not decided yet, 0: interpreter, 1: translated code
uint32_t gStubEngine, gStubGuest, gStubBad, gStubBytes;  // places in the first page
const uint32_t kJitNever = 1;    // in SX64Image::jit

extern "C" {
void leqX64JitGuest();     // naked: x16 = address in an image
void leqX64JitBad();       // naked: x16 = address of an instruction nobody knows, or of a call of a null pointer (x17 = 1)
void leqX64JitFix(uint64_t *args);
void *leqX64JitFind(uint64_t address);
void leqX64JitInterpret(SX64Cpu *c, uint64_t address);
void leqX64JitFail(uint64_t at, uint64_t what, uint64_t target);
uint64_t leqX64JitEnter(void *code, uint64_t rsp, const uint64_t *args, uint8_t *region);
void leqX64JitEnterCpu(void *code, SX64Cpu *c, uint8_t *region);
}

bool LogicalImm(uint64_t v, bool x64, uint32_t &out) {  // the N, immr, imms field of a bit mask
    if (!x64) v = (uint32_t)v | v << 32;
    if (v == 0 || v == ~0ull) return false;
    int size = 64;
    while (size > 2 && (v & ((1ull << size / 2) - 1)) == (v >> size / 2 & ((1ull << size / 2) - 1))) size /= 2;
    const uint64_t mask = size == 64 ? ~0ull : (1ull << size) - 1;
    const uint64_t e = v & mask;
    const int ones = __builtin_popcountll(e);
    for (int r = 0; r < size; ++r) {
        const uint64_t run = (1ull << ones) - 1;
        const uint64_t t = r ? (run >> r | run << (size - r)) & mask : run;
        if (t == e) {
            const uint32_t imms = (uint32_t)((~(size * 2 - 1) & 0x3f) | (ones - 1));
            out = (size == 64 ? 1u << 22 : 0) | (uint32_t)r << 16 | (imms & 0x3f) << 10;
            return true;
        }
    }
    return false;
}

struct SJit {
    enum { T0 = 11, T1, T2, T3, T4, ZR = 31, F0 = 20, F1, F2 };
    enum { kZ = 1, kS = 2, kC = 4, kO = 8, kP = 16, kAll = 31 };
    enum { kLoad = 1, kStore = 0 };
    struct SNode { SInsn in; uint64_t at; uint8_t live; uint8_t kind; uint16_t up; bool leader; uint32_t host; int next, target; };
    struct SFix { uint32_t at; int64_t to; uint8_t kind; };  // kind 0: node, 1: guest function, 2: stub, 3: adrp
    struct SFunc { uint64_t at; uint32_t host; bool ok; };
    const uint64_t base, begin, end;  // the image and its code. The addresses are only numbers here: the bytes may come from a copy
    const uint8_t *const bytes;       // of the code; 16 more behind it can be read
    const char *const name;
    std::vector<uint32_t> out;
    std::vector<SNode> nodes;
    std::vector<SFix> fixes;    // of all functions, without kind 0
    std::vector<SFix> local;
    std::vector<std::pair<uint32_t, uint64_t>> literals;  // host word that loads it, value
    std::vector<uint64_t> todo, leaders;
    std::vector<uint8_t> inlive;
    std::vector<uint16_t> inup;
    std::vector<SFunc> funcs;
    std::unordered_map<uint64_t, int> known;
    std::vector<std::pair<uint32_t, uint32_t>> places;  // host word, offset in the image
    const char *why = nullptr;
    char whyall[160] = "";  // the last refusal
    uint32_t functions = 0, refused = 0, guest = 0;
    uint32_t hi = 0;       // host v8..v17 this function uses
    bool frame = false;
    bool whole = false;    // a whole script: also the functions it only takes the address of (most callbacks; the small ones are in no table)
    int32_t *index;        // by address in the code: node + 1 of the function at work
    SJit(uint64_t base_, uint64_t begin_, uint64_t end_, const uint8_t *bytes_, const char *name_)
        : base(base_), begin(begin_), end(end_), bytes(bytes_), name(name_), index((int32_t *)calloc(end_ - begin_ + 16, 4)) {}
    ~SJit() { free(index); }
    int32_t &Index(uint64_t at) { return index[at - begin]; }

    void E(uint32_t w) { out.push_back(w); }
    void Fail(const char *s) { if (!why) why = s; }
    static uint32_t Sf(int n) { return n == 8 ? 0x80000000u : 0; }

    // ---- plain instructions
    void Reg3(uint32_t op, int n, int d, int a, int b, int lsl = 0) { E(op | Sf(n) | (uint32_t)b << 16 | (uint32_t)lsl << 10 | (uint32_t)a << 5 | (uint32_t)d); }
    void MovR(int n, int d, int s) { if (d != s || n != 8) Reg3(0x2a000000, n, d, ZR, s); }
    void MovImm(int n, int d, uint64_t v) {
        if (n < 8) v = (uint32_t)v;
        uint32_t f;
        int zeros = 0, ones = 0;
        const int parts = n == 8 ? 4 : 2;
        for (int i = 0; i < parts; ++i) {
            const uint16_t h = (uint16_t)(v >> i * 16);
            zeros += h == 0, ones += h == 0xffff;
        }
        if (parts - std::max(zeros, ones) > 1 && LogicalImm(v, n == 8, f))
            return E(0x32000000 | Sf(n) | f | ZR << 5 | d);
        if (parts - std::max(zeros, ones) > 2) {  // the 64 bit names the scripts compare with: loaded from behind the function
            literals.push_back({(uint32_t)out.size(), v});
            return E(0x58000000 | d);
        }
        const bool neg = ones > zeros;
        bool first = true;
        for (int i = 0; i < parts; ++i) {
            const uint16_t h = (uint16_t)(v >> i * 16);
            if (h == (neg ? 0xffff : 0)) continue;
            if (first) E((neg ? 0x12800000 : 0x52800000) | Sf(n) | (uint32_t)i << 21 | (uint32_t)(uint16_t)(neg ? ~h : h) << 5 | d);
            else E(0x72800000 | Sf(n) | (uint32_t)i << 21 | (uint32_t)h << 5 | d);
            first = false;
        }
        if (first) E((neg ? 0x12800000 : 0x52800000) | Sf(n) | d);
    }
    // d = a + v (or a - v); flags: as x86 subtraction of -v, that is cmp / sub semantics when sub is set
    void AddImm(int n, int d, int a, uint64_t v, bool sub, bool flags) {
        const uint64_t pos = n == 8 ? v : (uint32_t)v, neg = n == 8 ? 0 - v : (uint32_t)(0 - v);
        const bool minus = pos >= (n == 8 ? 1ull << 63 : 1ull << 31);
        const uint64_t m = minus ? neg : pos;
        const bool dosub = sub != minus;
        const uint32_t op = (dosub ? 0x51000000 : 0x11000000) | Sf(n) | (flags ? 0x20000000 : 0);
        if (m < 4096) return E(op | (uint32_t)m << 10 | a << 5 | d);
        if (!(m & 4095) && m < 4096u << 12) return E(op | 1 << 22 | (uint32_t)(m >> 12) << 10 | a << 5 | d);
        MovImm(n, T3, v);
        Reg3((sub ? 0x4b000000 : 0x0b000000) | (flags ? 0x20000000 : 0), n, d, a, T3);
    }
    void Bfm(uint32_t op, int n, int d, int s, int r, int m) { E(op | (n == 8 ? 0x80400000u : 0) | (uint32_t)r << 16 | (uint32_t)m << 10 | (uint32_t)s << 5 | d); }
    void ZextR(int d, int s, int n) {  // from n bytes
        if (n == 8) MovR(8, d, s);
        else if (n == 4) Reg3(0x2a000000, 4, d, ZR, s);
        else Bfm(0x53000000, 4, d, s, 0, n * 8 - 1);
    }
    void SextR(int ton, int d, int s, int n) { if (n >= ton) ZextR(d, s, ton); else Bfm(0x13000000, ton, d, s, 0, n * 8 - 1); }
    void PutR(int reg, int n, bool high, int s) {
        const int d = kG[reg];
        if (n >= 4) { if (d != s || n == 4) Reg3(0x2a000000, n, d, ZR, s); }
        else { const int at = high ? 8 : 0; Bfm(0x33000000, 8, d, s, (64 - at) & 63, n * 8 - 1); }
    }
    int GetR(int reg, int n, bool high, int temp) {  // the bits above n bytes are not cleared
        if (!high) return kG[reg];
        Bfm(0x53000000, 4, temp, kG[reg], 8, 15);
        return temp;
    }

    // ---- memory
    struct SAddr { int base; int32_t off; bool page; uint64_t target; };
    static bool Fits(int64_t off, int size) { return (off >= 0 && off < 4096 * size && !(off & (size - 1))) || (off >= -256 && off < 256); }
    void Address(int d, uint64_t target) { Adrp(d, target); E(0x91000000 | (uint32_t)(target & 4095) << 10 | d << 5 | d); }
    void Adrp(int d, uint64_t target) { fixes.push_back({(uint32_t)out.size(), (int64_t)target, 3}); E(0x90000000 | d); }
    SAddr Resolve(const SInsn &in, int size) {
        SAddr a = {};
        int64_t off = in.disp;
        if (in.ripbase) {
            const uint64_t target = (uint64_t)in.disp;
            Adrp(T4, target);
            const int low = target & 4095;
            if (Fits(low, size)) return a.base = T4, a.off = low, a;
            E(0x91000000 | (uint32_t)low << 10 | T4 << 5 | T4);
            return a.base = T4, a;
        }
        int base = in.base >= 0 ? kG[in.base] : -1;
        if (in.index >= 0) {
            Reg3(0x0b000000, 8, T4, base >= 0 ? base : ZR, kG[in.index], in.scale);
            base = T4;
        }
        if (base < 0) {
            MovImm(8, T4, (uint64_t)off);
            return a.base = T4, a;
        }
        if (Fits(off, size)) return a.base = base, a.off = (int32_t)off, a;
        const int64_t low = off & 4095, high = off - low;
        if (high > 0 && high < 4096 << 12 && Fits(low, size)) {
            E(0x91400000 | (uint32_t)(high >> 12) << 10 | base << 5 | T4);
            return a.base = T4, a.off = (int32_t)low, a;
        }
        AddImm(8, T4, base, (uint64_t)off, false, false);
        return a.base = T4, a;
    }
    void Mem(int size, bool vec, int opc, int t, const SAddr &a) {
        const uint32_t s = size == 16 ? 0 : (uint32_t)__builtin_ctz(size);
        const uint32_t op = s << 30 | (vec ? 1u << 26 : 0) | (uint32_t)(size == 16 ? opc | 2 : opc) << 22 | (uint32_t)a.base << 5 | (uint32_t)t;
        if (a.off >= 0 && !(a.off & (size - 1))) E(0x39000000 | op | (uint32_t)(a.off / size) << 10);
        else E(0x38000000 | op | ((uint32_t)a.off & 0x1ff) << 12);
    }
    void Load(int size, int t, const SAddr &a) { Mem(size, false, kLoad, t, a); }
    void Store(int size, int t, const SAddr &a) { Mem(size, false, kStore, t, a); }
    int GetRmR(const SInsn &in, int n, int temp) {
        if (!in.mem) return GetR(in.rm, n, in.high8rm, temp);
        Load(n, temp, Resolve(in, n));
        return temp;
    }
    int GetX(const SInsn &in, int size) {  // the second operand of an SSE instruction
        if (!in.mem) return VReg(in.rm);
        Mem(size, true, kLoad, F1, Resolve(in, size));
        return F1;
    }

    // ---- analysis
    static uint8_t Reads(int cc) {
        static const uint8_t k[8] = {kO, kC, kZ, kC | kZ, kS, kP, kS | kO, kZ | kS | kO};
        return k[cc >> 1];
    }
    static void FlagUse(const SInsn &in, uint8_t &r, uint8_t &w) {
        r = w = 0;
        switch (in.op) {
        case kAdc: case kSbb: r = kC; w = kAll; break;
        case kAdd: case kOr: case kAnd: case kSub: case kXor: case kCmp: case kTest: case kNeg: case kMul1: case kImul1: case kImul2: case kImul3: case kComis: w = kAll; break;
        case kInc: case kDec: w = kAll & ~kC; break;
        case kShl: case kShr: case kSar: w = in.imm && (in.value & (in.size == 8 ? 63 : 31)) ? kAll : 0; break;
        case kBitTest: w = kC; break;
        case kJcc: case kSetcc: case kCmov: r = Reads(in.cc); break;
        case kCall: case kCallInd: case kJmpInd: case kRet: w = kAll; break;
        default: break;
        }
    }
    static uint16_t UpBefore(const SInsn &in, uint16_t up) {  // xmm registers whose bits 32..127 somebody reads later
        const uint16_t d = 1u << in.reg, s = in.mem ? 0 : 1u << in.rm;
        const bool live = up & d;
        switch (in.op) {
        case kMovFull:
            if (in.torm) return in.mem ? up | d : (uint16_t)((up & ~s) | (up & s ? d : 0));
            return (uint16_t)((up & ~d) | (live ? s : 0));
        case kMovLow4: return in.mem && !in.torm ? up & ~d : up;
        case kMovLow8:
            if (in.mem) return in.torm ? up | d : up & ~d;
            return up | d | s;
        case kMovHalf: case kShufps: case kUnpck: case kShiftX: return up | d | s;
        case kLogic: return !in.mem && in.reg == in.rm && in.cc == 3 ? up & ~d : live ? up | s : up;
        case kArithS: return in.sub == 1 ? up : up | d | s;
        case kArithP: return up | d | s;
        case kComis: return in.sub == 0 ? up : up | d | s;
        case kCvtF2I: return in.sub == 1 ? up : up | s;
        case kCvtFF: return in.sub == 1 ? up : up | s;
        case kCvtPs2Pd: return (up & ~d) | s;
        case kCvtDq2Ps: return (up & ~d) | (live ? s : 0);
        case kMovdToX: return up & ~d;
        case kMovdFromX: return up | d;
        case kCall: case kCallInd: return up & ~0x3f;
        case kRet: case kJmpInd: return 0xffc1;  // xmm0 and what the callee has to keep
        default: return up;
        }
    }

    bool Scan(uint64_t entry) {
        nodes.clear();
        todo.assign(1, entry);
        leaders.assign(1, entry);
        const bool ok = Reach();
        if (ok) {
            std::sort(nodes.begin(), nodes.end(), [](const SNode &a, const SNode &b) { return a.at < b.at; });
            for (size_t i = 0; i < nodes.size(); ++i) Index(nodes[i].at) = (int32_t)i + 1;
            Link();
        }
        for (const SNode &n : nodes) Index(n.at) = 0;
        return ok && !why;
    }
    bool Reach() {
        while (!todo.empty()) {
            uint64_t at = todo.back();
            todo.pop_back();
            for (;;) {
                if (at < begin || at >= end) return Fail("leaves the code"), false;
                if (Index(at)) break;
                SNode n = {};
                n.at = at;
                n.target = n.next = -1;
                if (!Decode(bytes + (at - begin), at, n.in)) n.in.op = kBad;
                nodes.push_back(n);
                Index(at) = (int32_t)nodes.size();
                if (nodes.size() > 20000) return Fail("too long"), false;
                const SInsn &in = nodes.back().in;
                if (in.op == kJmp || in.op == kJcc) {
                    todo.push_back((uint64_t)in.value);
                    leaders.push_back((uint64_t)in.value);
                }
                if (in.op == kBad || in.op == kJmp || in.op == kJmpInd || in.op == kRet) break;
                at += in.length;
                if (in.op == kJcc) leaders.push_back(at);
            }
        }
        return true;
    }
    void Link() {
        for (size_t i = 1; i < nodes.size(); ++i)
            if (nodes[i - 1].in.op != kBad && nodes[i - 1].at + nodes[i - 1].in.length > nodes[i].at) return Fail("overlap");
        for (uint64_t l : leaders) nodes[Index(l) - 1].leader = true;
        for (size_t i = 0; i < nodes.size(); ++i) {
            SNode &n = nodes[i];
            const uint8_t op = n.in.op;
            if (op == kJmp || op == kJcc) n.target = Index((uint64_t)n.in.value) - 1;
            if (op != kBad && op != kJmp && op != kJmpInd && op != kRet) n.next = (int)i + 1;
            if (op == kCall || op == kCallInd || op == kJmpInd || op == kBad) frame = true;
            if (op >= kMovFull) {
                if (n.in.reg >= 6 && op != kCvtF2I) hi |= 1u << n.in.reg;
                if (!n.in.mem && n.in.rm >= 6 && op != kMovdToX && op != kMovdFromX && op != kCvtI2F) hi |= 1u << n.in.rm;
            }
        }
        // backwards: flags and upper halves that are read later (live, up: after the instruction)
        inlive.assign(nodes.size(), 0);
        inup.assign(nodes.size(), 0);
        for (bool change = true; change;) {
            change = false;
            for (size_t i = nodes.size(); i-- > 0;) {
                SNode &n = nodes[i];
                uint8_t live = 0, r, w;
                uint16_t up = 0;
                if (n.next >= 0) live |= inlive[n.next], up |= inup[n.next];
                if (n.target >= 0) live |= inlive[n.target], up |= inup[n.target];
                n.live = live;
                n.up = up;
                FlagUse(n.in, r, w);
                live = (live & ~w) | r;
                up = UpBefore(n.in, up);
                if (live != inlive[i] || up != inup[i]) inlive[i] = live, inup[i] = up, change = true;
            }
        }
        // forwards: who made the flags before the instruction, 1 integer, 2 comiss, 3 both
        for (bool change = true; change;) {
            change = false;
            for (size_t i = 0; i < nodes.size(); ++i) {
                uint8_t r, w;
                FlagUse(nodes[i].in, r, w);
                const uint8_t after = nodes[i].in.op == kComis ? 2 : w & ~kC ? 1 : nodes[i].kind;
                for (int to : {nodes[i].next, nodes[i].target})
                    if (to >= 0 && (nodes[to].kind | after) != nodes[to].kind) nodes[to].kind |= after, change |= to <= (int)i;
            }
        }
    }

    // ---- flags
    void CInv(uint8_t live) { if (live & kC) E(0xd500401f); }
    void LogicFlags(int n, int r, uint8_t live) {  // cf = of = 0; `r` may have junk above n bytes
        if (!live) return;
        if (live & kP) Fail("parity");
        Reg3(0x2b000000, n == 8 ? 8 : 4, ZR, ZR, r, n < 4 ? 32 - n * 8 : 0);
        CInv(live);
    }
    int Cond(int cc, int kind, int &second) {  // second: another condition that also makes it true (cc even) or must hold too (cc odd)
        enum { EQ, NE, CS, CC, MI, PL, VS, VC, HI, LS, GE, LT, GT, LE };
        second = -1;
        if (kind == 1) {
            static const int8_t k[16] = {VS, VC, CC, CS, EQ, NE, LS, HI, MI, PL, -1, -1, LT, GE, LE, GT};
            if (k[cc] < 0) Fail("parity");
            return k[cc] < 0 ? 0 : k[cc];
        }
        if (kind == 2) {
            static const int8_t k[16] = {-1, -1, LT, GE, EQ, NE, LE, GT, -1, -1, VS, VC, -1, -1, -1, -1};
            if (cc == 4) second = VS;
            if (cc == 5) second = VC;
            if (k[cc] < 0) Fail("sign after comiss");
            return k[cc] < 0 ? 0 : k[cc];
        }
        Fail("flags from two sides");
        return 0;
    }
    void Branch(uint32_t op, int node) { local.push_back({(uint32_t)out.size(), node, 0}); E(op); }

    // ---- one instruction
    void Alu(int op, int n, int d, int a, int b, bool imm, uint64_t v, uint8_t live) {  // d = a op b; d = ZR for cmp and test
        if ((live & kP) && op != kXor) Fail("parity");
        const bool sub = op == kSub || op == kCmp;
        if (op == kAdc) return Fail("adc");
        if (op == kSbb) {
            if (n < 4) return Fail("sbb of a byte");
            if (imm) MovImm(n, b = T2, v);
            return Reg3(live ? 0x7a000000 : 0x5a000000, n, d, a, b);
        }
        if (op == kAdd || sub) {
            if (n >= 4) {
                if (imm) {
                    if (!live && d == ZR) return;
                    if (sub && v == 0 && live) { Reg3(0x6b000000, n, d, a, ZR); return; }  // cmp a, 0: no borrow, as subs
                    AddImm(n, d, a, v, sub, live != 0);
                } else
                    Reg3((sub ? 0x4b000000 : 0x0b000000) | (live ? 0x20000000 : 0), n, d, a, b);
                if (!sub) CInv(live);
                return;
            }
            if (live) {  // the operands at the top of a register give the right flags
                if (sub && imm && v == 0 && !(live & (kC | kO))) Reg3(0x2b000000, 4, ZR, ZR, a, 32 - n * 8);
                else {
                    if (imm) MovImm(4, b = T2, v);
                    Bfm(0x53000000, 4, T3, a, n * 8, n * 8 - 1);  // lsl
                    Reg3(sub ? 0x6b000000 : 0x2b000000, 4, ZR, T3, b, 32 - n * 8);
                    if (!sub) CInv(live);
                    imm = false;
                }
            }
            if (d == ZR) return;
            if (imm) AddImm(4, d, a, v, sub, false);
            else Reg3(sub ? 0x4b000000 : 0x0b000000, 4, d, a, b);
            return;
        }
        const uint32_t reg = op == kOr ? 0x2a000000 : op == kXor ? 0x4a000000 : 0x0a000000, im12 = op == kOr ? 0x32000000 : op == kXor ? 0x52000000 : 0x12000000;
        const bool and_ = op == kAnd || op == kTest;
        const int w = n == 8 ? 8 : 4;
        if (d == ZR) {
            if (!live) return;
            d = T2;
        }
        if (!imm && a == b && and_) {
            if (op != kTest) MovR(w, d, a);
            return LogicFlags(n, a, live);
        }
        uint32_t f;
        if (imm && v == (w == 8 ? ~0ull : n == 4 ? 0xffffffffull : n == 2 ? 0xffff : 0xff) && op == kOr) MovImm(w, d, v);
        else if (imm && v == 0) and_ ? MovImm(w, d, 0) : MovR(w, d, a);
        else if (imm && LogicalImm(v, w == 8, f)) E(im12 | Sf(w) | f | a << 5 | d);
        else {
            if (imm) MovImm(w, b = T3, v);
            Reg3(reg, w, d, a, b);
        }
        LogicFlags(n, d, live);
    }
    void SaveHi(bool load) {  // xmm6..15 of this function around a call: an engine function keeps only the low halves of v8..v15
        int regs[10], count = 0;
        for (int x = 6; x < 16; ++x) if (hi & 1u << x) regs[count++] = VReg(x);
        if (!count) return;
        const int bytes = (count + 1) / 2 * 32;
        if (!load) E(0xd1000000 | (uint32_t)bytes << 10 | 31 << 5 | 31);
        for (int i = 0; i < count; i += 2) {
            if (i + 1 < count) E((load ? 0xad400000 : 0xad000000) | (uint32_t)i << 15 | regs[i + 1] << 10 | 31 << 5 | regs[i]);
            else E((load ? 0x3dc00000 : 0x3d800000) | (uint32_t)i << 10 | 31 << 5 | regs[i]);
        }
        if (load) E(0x91000000 | (uint32_t)bytes << 10 | 31 << 5 | 31);
    }
    void Leave() {
        if (frame) E(0xa8c17bfd);  // ldp x29, x30, [sp], #16
        E(0xd65f03c0);
    }
    void Stub(uint32_t stub) { fixes.push_back({(uint32_t)out.size(), stub, 2}); E(0x94000000); }

    // The lowest lane of v`d` = that of v`s`, the rest of v`d` stays
    void Ins(int d, int s, bool dbl) { E((dbl ? 0x6e080400 : 0x6e040400) | s << 5 | d); }

    void One(size_t i) {
        SNode &n = nodes[i];
        const SInsn &in = n.in;
        const int sz = in.size;
        const uint8_t live = n.live;
        const uint8_t want = live;
        switch (in.op) {
        case kNop: break;
        case kAdd: case kOr: case kAdc: case kSbb: case kAnd: case kSub: case kXor: {
            if (in.op == kSbb && n.kind != 1) Fail("sbb after comiss");
            if (in.op == kXor && !in.imm && !in.mem && in.reg == in.rm && !in.high8reg && !in.high8rm) {
                if (sz >= 4) MovImm(4, kG[in.reg], 0);
                else PutR(in.reg, sz, false, ZR);
                LogicFlags(sz, ZR, want);
                break;
            }
            const uint64_t v = in.imm ? Zext(in.value, sz) : 0;
            if (in.torm) {
                if (in.mem) {
                    const int b = in.imm ? 0 : GetR(in.reg, sz, in.high8reg, T1);
                    const SAddr a = Resolve(in, sz);
                    Load(sz, T0, a);
                    // the address (T4) must live through: Alu uses T2 and T3 only
                    Alu(in.op, sz, T0, T0, b, in.imm, v, want);
                    Store(sz, T0, a);
                } else {
                    const int b = in.imm ? 0 : GetR(in.reg, sz, in.high8reg, T1);
                    const int a = GetR(in.rm, sz, in.high8rm, T0);
                    if (sz >= 4) Alu(in.op, sz, kG[in.rm], a, b, in.imm, v, want);
                    else { Alu(in.op, sz, T0, a, b, in.imm, v, want); PutR(in.rm, sz, in.high8rm, T0); }
                }
            } else {
                const int b = GetRmR(in, sz, T1), a = GetR(in.reg, sz, in.high8reg, T0);
                if (sz >= 4) Alu(in.op, sz, kG[in.reg], a, b, false, 0, want);
                else { Alu(in.op, sz, T0, a, b, false, 0, want); PutR(in.reg, sz, in.high8reg, T0); }
            }
            break; }
        case kCmp: case kTest: {
            const uint64_t v = in.imm ? Zext(in.value, sz) : 0;
            const int rm = GetRmR(in, sz, T0);
            const bool self = in.op == kTest && !in.imm && !in.mem && in.reg == in.rm && in.high8reg == in.high8rm;
            // compare with zero and a branch on it
            if (n.next >= 0 && !nodes[n.next].leader && nodes[n.next].in.op == kJcc && nodes[n.next].in.cc >> 1 == 2 && !nodes[n.next].live && (self || (in.op == kCmp && in.imm && v == 0))) {
                int r = rm;
                if (sz < 4 && !in.mem && !in.high8rm) ZextR(r = T0, rm, sz);
                SNode &j = nodes[n.next];
                j.host = (uint32_t)out.size();
                Branch((j.in.cc & 1 ? 0x35000000 : 0x34000000) | Sf(sz) | r, j.target);
                j.kind = 0xff;  // done
                break;
            }
            const int o = in.imm ? 0 : GetR(in.reg, sz, in.high8reg, T1);
            if (self) LogicFlags(sz, rm, want);
            else if (in.torm) Alu(in.op, sz, ZR, rm, o, in.imm, v, want);
            else Alu(in.op, sz, ZR, o, rm, false, 0, want);
            break; }
        case kMov:
            if (in.torm) {
                const int s = GetR(in.reg, sz, in.high8reg, T0);
                if (in.mem) Store(sz, s, Resolve(in, sz));
                else PutR(in.rm, sz, in.high8rm, s);
            } else if (in.mem && sz >= 4) Load(sz, kG[in.reg], Resolve(in, sz));
            else PutR(in.reg, sz, in.high8reg, GetRmR(in, sz, T0));
            break;
        case kMovImm: {
            const uint64_t v = Zext(in.value, sz);
            if (!in.mem && sz >= 4) { MovImm(sz, kG[in.rm], v); break; }
            int s = ZR;
            if (v) MovImm(sz, s = T0, v);
            if (in.mem) Store(sz, s, Resolve(in, sz));
            else PutR(in.rm, sz, in.high8rm, s);
            break; }
        case kLea: {
            if (sz == 2) { Fail("lea of 16 bits"); break; }
            const int d = kG[in.reg];
            if (in.ripbase) {
                Address(d, (uint64_t)in.disp);
                if (whole && (uint64_t)in.disp >= begin && (uint64_t)in.disp < end && !(in.disp & 15)) Want((uint64_t)in.disp);
                if (sz == 4) MovR(4, d, d);
                break;
            }
            int base = in.base >= 0 ? kG[in.base] : ZR;
            if (in.index >= 0) {
                const int t = in.disp ? T4 : d;
                Reg3(0x0b000000, sz, t, base, kG[in.index], in.scale);
                base = t;
            }
            if (in.base < 0 && in.index < 0) MovImm(sz, d, (uint64_t)in.disp);
            else if (in.disp) AddImm(sz, d, base, (uint64_t)in.disp, false, false);
            else if (in.index < 0) MovR(sz, d, base);
            break; }
        case kMovzx: {
            const int t = sz >= 4 ? kG[in.reg] : T0;
            if (in.mem) Load(in.srcsize, t, Resolve(in, in.srcsize));
            else if (in.high8rm) GetR(in.rm, 1, true, t);
            else ZextR(t, kG[in.rm], in.srcsize);
            if (sz < 4) PutR(in.reg, sz, false, t);
            break; }
        case kMovsx: {
            const int t = sz >= 4 ? kG[in.reg] : T0;
            if (in.mem) {
                if (in.srcsize >= sz) Load(sz, t, Resolve(in, sz));
                else Mem(in.srcsize, false, sz == 8 ? 2 : 3, t, Resolve(in, in.srcsize));
            } else SextR(sz == 8 ? 8 : 4, t, GetR(in.rm, 1, in.high8rm, T0), in.srcsize);
            if (sz < 4) PutR(in.reg, sz, false, t);
            break; }
        case kPush: {
            int s = ZR;
            if (in.imm) { if (in.value) MovImm(8, s = T0, (uint64_t)in.value); }
            else s = GetRmR(in, 8, T0);
            if (s == 20) MovR(8, s = T0, 20);
            E(0xf8000c00 | (uint32_t)(-8 & 0x1ff) << 12 | 20 << 5 | s);  // str s, [x20, #-8]!
            break; }
        case kPop:
            if (in.rm == 4) { Fail("pop rsp"); break; }
            E(0xf8400400 | 8u << 12 | 20 << 5 | kG[in.rm]);  // ldr d, [x20], #8
            break;
        case kInc: case kDec: case kNot: case kNeg: {
            if ((in.op == kInc || in.op == kDec) && (live & kC)) Fail("carry over inc");
            if ((in.op != kNot) && (live & kP)) Fail("parity");
            SAddr a = {};
            int s;
            if (in.mem) a = Resolve(in, sz), Load(sz, s = T0, a);
            else s = GetR(in.rm, sz, in.high8rm, T0);
            const int d = !in.mem && sz >= 4 ? kG[in.rm] : T0;
            if (in.op == kNot) Reg3(0x2a200000, sz == 8 ? 8 : 4, d, ZR, s);
            else if (in.op == kNeg) {
                if (sz < 4 && want) Reg3(0x6b000000, 4, ZR, ZR, s, 32 - sz * 8);
                Reg3(sz >= 4 && want ? 0x6b000000 : 0x4b000000, sz == 8 ? 8 : 4, d, ZR, s);
            } else Alu(in.op == kInc ? kAdd : kSub, sz, d, s, 0, true, 1, want);
            if (in.mem) Store(sz, d, a);
            else if (sz < 4) PutR(in.rm, sz, in.high8rm, d);
            break; }
        case kMul1: case kImul1: {
            if (want) Fail("flags of a multiplication");
            if (sz < 4) { Fail("multiplication of bytes"); break; }
            const int s = GetRmR(in, sz, T0);
            const bool sg = in.op == kImul1;
            if (sz == 8) {
                Reg3(sg ? 0x1b407c00 : 0x1bc07c00, 8, T1, kG[0], s);
                Reg3(0x1b007c00, 8, kG[0], kG[0], s);
                MovR(8, kG[2], T1);
            } else {
                Reg3(sg ? 0x1b207c00 : 0x1ba07c00, 8, T1, kG[0], s);
                MovR(4, kG[0], T1);
                Bfm(0x53000000, 8, kG[2], T1, 32, 63);
            }
            break; }
        case kDiv: case kIdiv: {
            if (sz == 8 && i && !n.leader && in.op == kIdiv && nodes[i - 1].in.op == kCdq && nodes[i - 1].in.size == 8) {  // rdx:rax is rax
                const int s = GetRmR(in, 8, T0);
                Branch(0xb5000000 | s, 0);
                Trap(n.at);
                local.back().to = -1 - (int64_t)out.size();
                Reg3(0x1ac00c00, 8, T3, kG[0], s);
                E(0x9b008000 | s << 16 | kG[0] << 10 | T3 << 5 | kG[2]);
                MovR(8, kG[0], T3);
                break;
            }
            if (sz != 4) { Fail("division, not 32 bits"); break; }
            const int s = GetRmR(in, 4, T0);
            Branch(0x35000000 | s, -1 - (int)i);  // cbnz over the trap
            Trap(n.at);
            local.back().to = -1 - (int64_t)out.size();
            const bool sg = in.op == kIdiv;
            Reg3(0x2a000000, 4, T1, ZR, kG[0]);
            Reg3(0x2a000000, 8, T1, T1, kG[2], 32);
            if (sg) SextR(8, T2, s, 4); else ZextR(T2, s, 4);
            Reg3(sg ? 0x1ac00c00 : 0x1ac00800, 8, T3, T1, T2);
            E(0x9b008000 | T2 << 16 | T1 << 10 | T3 << 5 | T1);  // msub: rest
            MovR(4, kG[0], T3);
            MovR(4, kG[2], T1);
            break; }
        case kImul2: case kImul3: {
            if (want) Fail("flags of a multiplication");
            const int s = GetRmR(in, sz, T0);
            int b;
            if (in.op == kImul3) MovImm(sz == 8 ? 8 : 4, b = T1, (uint64_t)in.value);
            else b = kG[in.reg];
            const int d = sz >= 4 ? kG[in.reg] : T0;
            Reg3(0x1b007c00, sz == 8 ? 8 : 4, d, s, b);
            if (sz < 4) PutR(in.reg, sz, false, d);
            break; }
        case kShl: case kShr: case kSar: {
            if (!in.imm) { Fail("shift by cl"); break; }
            if (live & (kC | kO | kP)) Fail("carry of a shift");
            const int count = (int)in.value & (sz == 8 ? 63 : 31), bits = sz * 8, w = sz == 8 ? 8 : 4;
            if (sz < 4 && count >= bits) { Fail("long shift"); break; }
            SAddr a = {};
            int s;
            if (in.mem) a = Resolve(in, sz), Load(sz, s = T0, a);
            else s = GetR(in.rm, sz, in.high8rm, T0);
            const int d = !in.mem && sz >= 4 ? kG[in.rm] : T0;
            if (count == 0) MovR(w, d, s);
            else if (in.op == kShl) Bfm(0x53000000, w, d, s, (w * 8 - count) & (w * 8 - 1), w * 8 - 1 - count);
            else Bfm(in.op == kShr ? 0x53000000 : 0x13000000, w, d, s, count, bits - 1);
            if (count) LogicFlags(sz, d, want);
            if (in.mem) Store(sz, d, a);
            else if (sz < 4) PutR(in.rm, sz, in.high8rm, d);
            break; }
        case kCwde:
            if (sz == 2) { SextR(4, T0, kG[0], 1); PutR(0, 2, false, T0); }
            else SextR(sz, kG[0], kG[0], sz / 2);
            break;
        case kCdq:
            if (sz == 2) { Fail("cwd"); break; }
            Bfm(0x13000000, sz, kG[2], kG[0], sz * 8 - 1, sz * 8 - 1);
            break;
        case kXchg: {
            SAddr a = {};
            if (in.mem) a = Resolve(in, sz), Load(sz, T0, a);
            else MovR(8, T0, GetR(in.rm, sz, in.high8rm, T0));
            const int r = GetR(in.reg, sz, in.high8reg, T1);
            if (in.mem) Store(sz, r, a);
            else PutR(in.rm, sz, in.high8rm, r);
            PutR(in.reg, sz, in.high8reg, T0);
            break; }
        case kJmp: Branch(0x14000000, n.target); break;
        case kJcc: {
            if (n.kind == 0xff) break;
            int second;
            const int c = Cond(in.cc, n.kind, second);
            if (second >= 0 && in.cc & 1) {  // both must hold
                E(0x54000000 | 2 << 5 | (c ^ 1));  // over the next one
                Branch(0x54000000 | second, n.target);
            } else {
                Branch(0x54000000 | c, n.target);
                if (second >= 0) Branch(0x54000000 | second, n.target);
            }
            break; }
        case kSetcc: {
            int second;
            const int c = Cond(in.cc, n.kind, second);
            E(0x1a9f07e0 | (c ^ 1) << 12 | T0);  // cset
            if (second >= 0) {
                if (in.cc & 1) E(0x1a800000 | ZR << 16 | second << 12 | T0 << 5 | T0);  // second ? t : 0
                else E(0x1a800400 | ZR << 16 | (second ^ 1) << 12 | T0 << 5 | T0);      // !second ? t : 1
            }
            if (in.mem) Store(1, T0, Resolve(in, 1));
            else PutR(in.rm, 1, in.high8rm, T0);
            break; }
        case kCmov: {
            if (sz < 4) { Fail("cmov of 16 bits"); break; }
            int second;
            const int s = GetRmR(in, sz, T0), c = Cond(in.cc, n.kind, second), d = kG[in.reg];
            if (second >= 0 && in.cc & 1) {
                Reg3(0x1a800000 | c << 12, sz, T1, s, d);
                Reg3(0x1a800000 | second << 12, sz, d, T1, d);
            } else {
                Reg3(0x1a800000 | c << 12, sz, d, s, d);
                if (second >= 0) Reg3(0x1a800000 | second << 12, sz, d, s, d);
            }
            break; }
        case kCall:
            SaveHi(false);
            AddImm(8, 20, 20, 8, true, false);
            fixes.push_back({(uint32_t)out.size(), in.value, 1});
            E(0x94000000);
            SaveHi(true);
            Want((uint64_t)in.value);
            break;
        case kCallInd: {
            const int s = GetRmR(in, 8, 16);
            if (s != 16) MovR(8, 16, s);
            SaveHi(false);
            Stub(gStubEngine);
            SaveHi(true);
            break; }
        case kJmpInd: {  // a tail call: a call and a return. The return address is on the stack already
            const int s = GetRmR(in, 8, 16);
            if (s != 16) MovR(8, 16, s);
            AddImm(8, 20, 20, 8, false, false);
            Stub(gStubEngine);
            Leave();
            break; }
        case kRet:
            AddImm(8, 20, 20, 8 + (in.value & 0xffff), false, false);
            Leave();
            break;

        case kMovFull:
            if (in.mem) Mem(16, true, in.torm ? kStore : kLoad, VReg(in.reg), Resolve(in, 16));
            else {
                const int d = VReg(in.torm ? in.rm : in.reg), s = VReg(in.torm ? in.reg : in.rm);
                if (d != s) E(0x4ea01c00 | s << 16 | s << 5 | d);
            }
            break;
        case kMovLow4: case kMovLow8: {
            const bool dbl = in.op == kMovLow8;
            if (in.mem) Mem(dbl ? 8 : 4, true, in.torm ? kStore : kLoad, VReg(in.reg), Resolve(in, dbl ? 8 : 4));
            else {
                const int dx = in.torm ? in.rm : in.reg, d = VReg(dx), s = VReg(in.torm ? in.reg : in.rm);
                if (in.sub == 9) E(0x1e604000 | s << 5 | d);  // movq clears the high half
                else if (!dbl && !(n.up >> dx & 1)) E(0x1e204000 | s << 5 | d);
                else Ins(d, s, dbl);
            }
            break; }
        case kMovHalf: {
            const int d = VReg(in.reg);
            if (in.torm) { E((in.srcsize ? 0x5e180400 : 0x1e604000) | d << 5 | F0); Mem(8, true, kStore, F0, Resolve(in, 8)); }
            else if (in.mem) { Mem(8, true, kLoad, F0, Resolve(in, 8)); E((in.srcsize ? 0x6e180400 : 0x6e080400) | F0 << 5 | d); }
            else E((in.srcsize ? 0x6e180400 : 0x6e084400) | VReg(in.rm) << 5 | d);
            break; }
        case kMovdToX: {
            if (in.mem) { Mem(sz, true, kLoad, VReg(in.reg), Resolve(in, sz)); break; }
            E((sz == 8 ? 0x9e670000 : 0x1e270000) | kG[in.rm] << 5 | VReg(in.reg));
            break; }
        case kMovdFromX:
            if (in.mem) Mem(sz, true, kStore, VReg(in.reg), Resolve(in, sz));
            else E((sz == 8 ? 0x9e660000 : 0x1e260000) | VReg(in.reg) << 5 | kG[in.rm]);
            break;
        case kLogic: {
            const int d = VReg(in.reg);
            if (!in.mem && in.reg == in.rm && in.cc == 3) { E(0x6f00e400 | d); break; }
            const int b = GetX(in, 16);
            if (in.cc == 1) E(0x4e601c00 | d << 16 | b << 5 | d);  // bic: ~d & b
            else E((in.cc == 0 ? 0x4e201c00 : in.cc == 2 ? 0x4ea01c00 : 0x6e201c00) | b << 16 | d << 5 | d);
            break; }
        case kArithS: case kArithP: {
            const bool packed = in.op == kArithP, dbl = packed ? in.sub == 3 : in.sub == 2;
            const int d = VReg(in.reg), b = GetX(in, packed ? 16 : dbl ? 8 : 4);
            const bool whole = packed || (!dbl && !(n.up >> in.reg & 1));
            const int t = whole ? d : F0;
            const uint32_t ty = dbl ? 0x00400000 : 0;
            if (in.cc == 13 || in.cc == 15) {  // min, max: a < b ? a : b, without the flags
                const int x = in.cc == 13 ? b : d, y = in.cc == 13 ? d : b;
                E(0x6ea0e400 | ty | y << 16 | x << 5 | F2);
                E(0x6e601c00 | b << 16 | d << 5 | F2);  // bsl
                if (whole && !packed) E(0x1e204000 | F2 << 5 | d);
                else if (packed) E(0x4ea01c00 | F2 << 16 | F2 << 5 | d);
                else Ins(d, F2, dbl);
                break;
            }
            uint32_t op = 0;
            if (packed) switch (in.cc) {
                case 1: op = 0x6ea1f800; break;
                case 8: op = 0x4e20d400; break;
                case 9: op = 0x6e20dc00; break;
                case 12: op = 0x4ea0d400; break;
                case 14: op = 0x6e20fc00; break;
            } else switch (in.cc) {
                case 1: op = 0x1e21c000; break;
                case 8: op = 0x1e202800; break;
                case 9: op = 0x1e200800; break;
                case 12: op = 0x1e203800; break;
                case 14: op = 0x1e201800; break;
            }
            if (!op) { Fail("arithmetic"); break; }
            if (in.cc == 1) E(op | ty | b << 5 | t);
            else E(op | ty | b << 16 | d << 5 | t);
            if (!whole) Ins(d, F0, dbl);
            break; }
        case kComis: {
            const bool dbl = in.sub != 0;
            const int b = GetX(in, dbl ? 8 : 4);
            if (want) E(0x1e202000 | (dbl ? 0x00400000 : 0) | b << 16 | VReg(in.reg) << 5);
            break; }
        case kCvtI2F: {
            const int s = GetRmR(in, in.srcsize, T0), d = VReg(in.reg);
            const bool dbl = in.sub == 2, whole = !dbl && !(n.up >> in.reg & 1);
            E(0x1e220000 | Sf(in.srcsize) | (dbl ? 0x00400000 : 0) | s << 5 | (whole ? d : F0));
            if (!whole) Ins(d, F0, dbl);
            break; }
        case kCvtF2I: {
            const bool dbl = in.sub == 2;
            int s = GetX(in, dbl ? 8 : 4);
            const uint32_t ty = dbl ? 0x00400000 : 0;
            if (in.cc) E(0x1e274000 | ty | s << 5 | F0), s = F0;  // frintx
            // |v| < 2^31 (2^63): the converted value, else 0x80000000...
            if (dbl) MovImm(8, T1, sz == 8 ? 0x43e0000000000000ull : 0x41e0000000000000ull), E(0x9e670000 | T1 << 5 | F2);
            else MovImm(4, T1, sz == 8 ? 0x5f000000u : 0x4f000000u), E(0x1e270000 | T1 << 5 | F2);
            E((dbl ? 0x7ee0ec00 : 0x7ea0ec00) | s << 16 | F2 << 5 | F2);  // facgt: |top| > |v|
            E(0x9e660000 | F2 << 5 | T1);
            if (!dbl) SextR(8, T1, T1, 4);
            E(0x1e380000 | ty | Sf(sz) | s << 5 | T0);  // fcvtzs
            Reg3(0x0a000000, sz, T0, T0, T1);
            MovImm(sz, T2, sz == 8 ? 1ull << 63 : 1ull << 31);
            Reg3(0x0a200000, sz, T2, T2, T1);  // bic
            Reg3(0x2a000000, sz, kG[in.reg], T0, T2);
            break; }
        case kCvtFF: {
            const int b = GetX(in, in.sub == 1 ? 4 : 8), d = VReg(in.reg);
            const bool todbl = in.sub == 1, whole = !todbl && !(n.up >> in.reg & 1);
            E((todbl ? 0x1e22c000 : 0x1e624000) | b << 5 | (whole ? d : F0));
            if (!whole) Ins(d, F0, todbl);
            break; }
        case kCvtPs2Pd: E(0x0e617800 | GetX(in, 8) << 5 | VReg(in.reg)); break;
        case kCvtDq2Ps: {
            const bool low = !(n.up >> in.reg & 1) && !in.mem;
            E((low ? 0x5e21d800 : 0x4e21d800) | GetX(in, 16) << 5 | VReg(in.reg));
            break; }
        case kShufps: {
            const int d = VReg(in.reg), b = GetX(in, 16);
            E(0x4ea01c00 | d << 16 | d << 5 | F0);
            E(0x4ea01c00 | b << 16 | b << 5 | F2);
            for (int k = 0; k < 4; ++k) E(0x6e000400 | (uint32_t)(k * 8 + 4) << 16 | (uint32_t)(in.value >> k * 2 & 3) << 13 | (k < 2 ? F0 : F2) << 5 | d);
            break; }
        case kUnpck: {
            const int d = VReg(in.reg);
            const int b = GetX(in, 16);
            if (in.sub == 0) E(0x4e803800 | b << 16 | d << 5 | d);
            else E(0x6e180400 | b << 5 | d);
            break; }
        case kShiftX: {
            const int d = VReg(in.rm), k = (in.value & 0xff) > 15 ? 16 : (int)in.value;
            if (k == 16) { E(0x6f00e400 | d); break; }
            if (k == 0) break;
            E(0x6f00e400 | F0);
            if (in.cc == 3) E(0x6e000000 | F0 << 16 | k << 11 | d << 5 | d);
            else E(0x6e000000 | d << 16 | (16 - k) << 11 | F0 << 5 | d);
            break; }
        case kBad: Trap(n.at); break;
        default: Fail("unknown operation");
        }
    }
    void Trap(uint64_t at) {
        Address(16, at);
        MovImm(8, 17, 0);
        Stub(gStubBad);
    }
    void Want(uint64_t f) {
        if (known.count(f)) return;
        known[f] = (int)funcs.size();
        funcs.push_back({f, 0, false});
    }
    void Function(int index) {
        const uint64_t at = funcs[index].at;
        const size_t words = out.size(), fix = fixes.size(), place = places.size();
        why = nullptr;
        hi = 0;
        frame = false;
        local.clear();
        literals.clear();
        if (Scan(at)) {
            places.push_back({(uint32_t)words, (uint32_t)(at - base)});
            if (frame) E(0xa9bf7bfd), E(0x910003fd);  // stp x29, x30, [sp, #-16]!; mov x29, sp
            if (nodes[0].at != at) {  // a function it ends in with a jump may lie in front of it
                int first = 0;
                while (nodes[first].at != at) ++first;
                Branch(0x14000000, first);
            }
            for (size_t i = 0; i < nodes.size() && !why; ++i) {
                if (nodes[i].kind != 0xff) nodes[i].host = (uint32_t)out.size();
                if (nodes[i].in.op == kCallInd || nodes[i].in.op == kCall || (nodes[i].leader && out.size() - places.back().first > 32)) places.push_back({(uint32_t)out.size(), (uint32_t)(nodes[i].at - base)});
                One(i);
            }
        }
        if (why) {
            out.resize(words);
            fixes.resize(fix);
            places.resize(place);
            ++refused;
            snprintf(whyall, sizeof(whyall), "%s+0x%llx: %s", name, (unsigned long long)(at - base), why);
            return;
        }
        if (!literals.empty()) {  // each value once, on 8 bytes
            if (out.size() & 1) E(0);
            std::sort(literals.begin(), literals.end(), [](const std::pair<uint32_t, uint64_t> &a, const std::pair<uint32_t, uint64_t> &b) { return a.second != b.second ? a.second < b.second : a.first < b.first; });
            for (size_t i = 0; i < literals.size(); ++i) {
                if (!i || literals[i].second != literals[i - 1].second) E((uint32_t)literals[i].second), E((uint32_t)(literals[i].second >> 32));
                local.push_back({literals[i].first, 1 - (int64_t)out.size(), 0});  // its first word
            }
        }
        for (const SFix &f : local) {
            const int64_t to = f.to >= 0 ? nodes[f.to].host : -1 - f.to, d = to - f.at;
            uint32_t &w = out[f.at];
            if ((w & 0x7c000000) == 0x14000000) w |= (uint32_t)d & 0x3ffffff;
            else {
                if (d < -(1 << 18) || d >= 1 << 18) abort();  // 20000 instructions cannot reach this
                w |= ((uint32_t)d & 0x7ffff) << 5;
            }
        }
        funcs[index].host = (uint32_t)words;
        funcs[index].ok = true;
        guest += nodes.size();
        ++functions;
    }
};

uint32_t JitStubs(uint32_t *const begin) {  // writes what every translated function calls, returns its size. Holds addresses of this process: never in a file
    uint32_t *p = begin;
    auto place = [&] { return (uint32_t)((uint8_t *)p - (uint8_t *)begin); };
    auto literal = [&](uint64_t v) { memcpy(p, &v, 8); p += 2; };
    gStubGuest = place(); *p++ = 0x58000051; *p++ = 0xd61f0220; literal((uint64_t)leqX64JitGuest);  // ldr x17, #8; br x17
    uint32_t *const bad = p;  // leqX64JitBad needs x17: its address goes through x15
    gStubBad = place(); *p++ = 0x5800004f; *p++ = 0xd61f01e0; literal((uint64_t)leqX64JitBad);
    uint32_t *const fix = p; *p++ = 0x5800004f; *p++ = 0xd61f01e0; literal((uint64_t)leqX64JitFix);
    // x16 = an engine function, or an address in an image. The images lie on a multiple of their size: the bits above 29 tell whether an address is one of them
    gStubEngine = place();
    std::vector<uint32_t *> tofix;
    *p++ = 0xd35dff8c;                                  // lsr x12, x28, #29
    *p++ = 0xca507591;                                  // eor x17, x12, x16, lsr #29
    uint32_t *const toguest = p; *p++ = 0xb4000011;     // cbz x17
    *p++ = 0xd350fe11;                                  // lsr x17, x16, #16
    uint32_t *const tobad = p; *p++ = 0xb4000011;
    *p++ = 0xa9bf7bfd; *p++ = 0x910003fd;               // stp x29, x30, [sp, #-16]!; mov x29, sp
    *p++ = 0xa9421684; *p++ = 0xa9431e86;               // ldp x4, x5, [x20, #32]; ldp x6, x7, [x20, #48]
    for (int i = 0; i < 8; ++i) {                       // a pointer to code of a script must become one the engine can call
        *p++ = 0xca40758b | i << 16;                    // eor x11, x12, xi, lsr #29
        *p++ = i ? 0xfa401964 : 0xf100017f;             // cmp x11, #0, then ccmp x11, #0, #4, ne: equal at the end if one of them was 0
    }
    uint32_t *const toslow = p; *p++ = 0x54000000;      // b.eq
    uint32_t *const call = p;
    *p++ = 0xd63f0200;                                  // blr x16
    *p++ = 0xaa0003e8;                                  // mov x8, x0
    *p++ = 0xa8c17bfd; *p++ = 0xd65f03c0;
    *toslow |= ((uint32_t)(p - toslow) & 0x7ffff) << 5;
    *p++ = 0xa9bb07e0; *p++ = 0xa9010fe2; *p++ = 0xa90217e4; *p++ = 0xa9031fe6;  // stp x0, x1, [sp, #-80]! ...
    *p++ = 0xf90023f0;                                  // str x16, [sp, #64]
    *p++ = 0x910003e0;                                  // mov x0, sp
    { const int64_t d = fix - p; *p++ = 0x94000000 | ((uint32_t)d & 0x3ffffff); }
    *p++ = 0xf94023f0;
    *p++ = 0xa9410fe2; *p++ = 0xa94217e4; *p++ = 0xa9431fe6; *p++ = 0xa8c507e0;
    { const int64_t d = call - p; *p++ = 0x14000000 | ((uint32_t)d & 0x3ffffff); }
    *tobad |= ((uint32_t)(p - tobad) & 0x7ffff) << 5;   // x17 is 0 here: say 1; x16 = target; the place is the return address
    *p++ = 0xd2800031;
    { const int64_t d = bad - p; *p++ = 0x14000000 | ((uint32_t)d & 0x3ffffff); }
    *toguest |= ((uint32_t)(p - toguest) & 0x7ffff) << 5;  // a function of a script: it expects room for the return address
    *p++ = 0xd1002294;                                  // sub x20, x20, #8
    { const int64_t d = begin - p; *p++ = 0x14000000 | ((uint32_t)d & 0x3ffffff); }
    return place();
}
bool JitStart() {  // gJitLock is held
    static int state;
    if (state) return state > 0;
    state = -1;
    if (!(getauxval(AT_HWCAP) & (1 << 27))) {  // HWCAP_FLAGM: cfinv
        Log("x64: this processor has no cfinv, scripts stay with the interpreter");
        return false;
    }
    void *const p = mmap(nullptr, kJitPage, PROT_READ | PROT_WRITE | PROT_EXEC, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (p == MAP_FAILED) {
        Log("x64: no executable memory, scripts stay with the interpreter");
        return false;
    }
    gStubBytes = JitStubs((uint32_t *)p);
    munmap(p, kJitPage);
    state = 1;
    return true;
}

// ---- where translated code lives: SX64Image::jit has its place behind the image + kRegion for every 16 bytes of code. 0: not tried yet, kJitNever: interpreter

uint8_t *JitCode(const SX64Image &im) { return im.base + kRegion; }
inline uint32_t *JitSlot(uint64_t address, SX64Image *&im) {
    if (!InImage(address) || address & 15) return nullptr;
    im = gImages[(address - (uint64_t)gRegion) / kSlot];
    if (!im || address - im->codebegin >= im->codeend - im->codebegin) return nullptr;
    return &im->jit[(address - im->codebegin) >> 4];
}
bool JitOpen(SX64Image &im) {  // the stubs in its first page
    if (im.jitlow) return true;
    uint8_t *const p = JitCode(im);
    if (mmap(p, kJitPage, PROT_READ | PROT_WRITE | PROT_EXEC, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) != p) return false;
    JitStubs((uint32_t *)p);
    __builtin___clear_cache((char *)p, (char *)p + gStubBytes);
    im.jitlow = p + im.slots * kSlot;
    return true;
}
uint8_t *JitAlloc(SX64Image &im, size_t bytes) {  // for single functions; gJitLock is held
    bytes = (bytes + 63) & ~(size_t)63;
    if (im.jitleft < bytes) {
        const size_t size = (bytes + kJitUnit - 1) & ~(kJitUnit - 1);
        if ((size_t)(im.jitlow - JitCode(im)) < kJitPage + im.jitwhole + size) return nullptr;
        if (mprotect(im.jitlow - size, size, PROT_READ | PROT_WRITE | PROT_EXEC)) return nullptr;
        im.jitnext = im.jitlow -= size;
        im.jitleft = size;
    }
    uint8_t *p = im.jitnext;
    im.jitnext += bytes;
    im.jitleft -= bytes;
    return p;
}
void JitFree(SX64Image &im) {  // gJitLock is held, or nobody knows the image yet
    mmap(JitCode(im), im.slots * kSlot, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE | MAP_FIXED, -1, 0);
    im.jitlow = im.jitnext = nullptr;
    im.jitleft = im.jitwhole = 0;
    im.wholeplaces = nullptr;
    im.wholecount = 0;
}

uint64_t ThreadNs() { timespec t; clock_gettime(CLOCK_THREAD_CPUTIME_ID, &t); return t.tv_sec * 1000000000ull + t.tv_nsec; }

// Translates jit.funcs and all they call. have(address): the code that is there already, 0: none, kJitNever: stays with the interpreter
template <class F> void JitBuild(SJit &jit, F have, std::unordered_map<uint64_t, uint32_t> &veneers) {
    for (size_t i = 0; i < jit.funcs.size(); ++i) {
        const uint64_t at = jit.funcs[i].at;
        if (at >= jit.begin && at < jit.end && !(at & 15) && !have(at)) jit.Function((int)i);
    }
    // calls of functions that stay with the interpreter: x16 = address, then the stub
    for (size_t k = 0, n = jit.fixes.size(); k < n; ++k) {
        const uint64_t to = (uint64_t)jit.fixes[k].to;
        if (jit.fixes[k].kind != 1 || veneers.count(to) || jit.funcs[jit.known[to]].ok || have(to) > kJitNever) continue;
        veneers[to] = (uint32_t)jit.out.size();
        jit.Address(16, to);
        jit.fixes.push_back({(uint32_t)jit.out.size(), gStubGuest, 2});
        jit.E(0x14000000);
    }
}
template <class F> void JitLink(SJit &jit, uint64_t mem, F have, std::unordered_map<uint64_t, uint32_t> &veneers) {  // the code is going to lie at mem
    uint32_t *const w = jit.out.data();
    const uint64_t code = jit.base + kRegion;
    for (const SJit::SFix &f : jit.fixes) {
        const uint64_t pc = mem + f.at * 4ull;
        if (f.kind == 3) {
            const int64_t d = (int64_t)((uint64_t)f.to >> 12) - (int64_t)(pc >> 12);
            w[f.at] |= ((uint32_t)d & 3) << 29 | ((uint32_t)(d >> 2) & 0x7ffff) << 5;
            continue;
        }
        uint64_t to = code + (uint64_t)f.to;
        if (f.kind == 1) {
            const SJit::SFunc &fn = jit.funcs[jit.known[(uint64_t)f.to]];
            auto v = veneers.find((uint64_t)f.to);
            to = fn.ok ? mem + fn.host * 4ull : v != veneers.end() ? mem + v->second * 4ull : code + have((uint64_t)f.to);
        }
        w[f.at] |= (uint32_t)((int64_t)(to - pc) >> 2) & 0x3ffffff;
    }
}
void JitCount(const SJit &jit, uint64_t ns) {  // gJitLock is held
    gX64Jit.functions += jit.functions;
    gX64Jit.refused += jit.refused;
    gX64Jit.guest += jit.guest;
    gX64Jit.bytes += jit.out.size() * 4;
    gX64Jit.ns += ns;
    if (jit.refused) memcpy(gX64Jit.why, jit.whyall, sizeof(gX64Jit.why));
}

// One function with all it calls that is not there yet, for its first call; gJitLock is held
uint32_t JitTranslate(uint64_t address, SX64Image &im) {
    SX64Image *found = nullptr;
    uint32_t *slot = JitSlot(address, found);
    if (!slot || found != &im) return 0;
    if (*slot) return *slot;
    if (!JitStart() || !JitOpen(im)) return 0;
    const uint64_t t0 = ThreadNs();
    SJit jit((uint64_t)im.base, im.codebegin, im.codeend, (const uint8_t *)im.codebegin, im.name);
    std::unordered_map<uint64_t, uint32_t> veneers;
    auto have = [&](uint64_t at) -> uint32_t { return at >= im.codebegin && at < im.codeend && !(at & 15) ? im.jit[(at - im.codebegin) >> 4] : 0; };
    jit.Want(address);
    JitBuild(jit, have, veneers);
    uint8_t *mem = jit.out.empty() ? nullptr : JitAlloc(im, jit.out.size() * 4);
    if (mem) {
        JitLink(jit, (uint64_t)mem, have, veneers);
        memcpy(mem, jit.out.data(), jit.out.size() * 4);
        __builtin___clear_cache((char *)mem, (char *)mem + jit.out.size() * 4);
        for (auto &p : jit.places) im.places.push_back({(uint32_t)(mem - JitCode(im)) + p.first * 4, p.second});
    } else if (!jit.out.empty())
        Log("[WARNING] x64: no room for translated code of %s, the interpreter does the rest", im.name);
    for (const SJit::SFunc &f : jit.funcs)
        if (f.at >= im.codebegin && f.at < im.codeend && !(f.at & 15) && !have(f.at))
            __atomic_store_n(&im.jit[(f.at - im.codebegin) >> 4], f.ok && mem ? (uint32_t)(mem - JitCode(im)) + f.host * 4 : kJitNever, __ATOMIC_RELEASE);
    JitCount(jit, ThreadNs() - t0);
    return *slot;
}

// ---- whole scripts, and the files that keep them for the next start
// <folder>/<hash of the DLL>: SJitFile, code from kJitPage on, then functions and places. Such a file is mapped as it is. It is never changed: a new one
// takes its place by rename, so that a mapped one stays whole. Whatever does not fit in it (other build, other DLL, wrong size or sum) means: translate again.

struct SJitFile {
    char magic[8];
    uint64_t sum;     // of all that follows
    uint64_t script;  // the DLL
    uint64_t build;   // of this translator
    uint32_t imagesize, code, functions, places;  // code in bytes
    uint32_t guest, refused;
};
struct SJitRow { uint32_t at, code; };  // functions: place in the image, place behind it + kRegion or kJitNever. Places: the other way round
const char kJitMagic[8] = {'L', 'E', 'Q', 'A', '6', '4', '0', '1'};

uint64_t JitHash(const void *data, size_t size, uint64_t seed = 0) {  // every step can be undone, so one wrong bit never gets lost
    const uint8_t *p = (const uint8_t *)data;
    const uint64_t k = 0x9e3779b97f4a7c15ull;
    uint64_t h[4] = {seed ^ size, seed + k, ~seed, seed ^ k << 1}, v[4];
    auto step = [&](const uint8_t *from) {
        memcpy(v, from, 32);
        for (int i = 0; i < 4; ++i) { h[i] = (h[i] ^ v[i]) * k; h[i] ^= h[i] >> 32; }
    };
    for (; size >= 32; size -= 32, p += 32) step(p);
    uint8_t rest[32] = {};
    memcpy(rest, p, size);
    step(rest);
    uint64_t r = h[0];
    for (int i = 1; i < 4; ++i) { r = (r ^ h[i]) * k; r ^= r >> 29; }
    return r;
}
uint64_t JitBuildId() {  // the time this file was compiled: a change of the translator can not meet old code
    static const char text[] = __DATE__ " " __TIME__;
    const uint32_t more[] = {gStubEngine, gStubGuest, gStubBad, gStubBytes, (uint32_t)kRegion};
    return JitHash(more, sizeof(more), JitHash(text, sizeof(text)));
}
std::string gJitFolder;  // empty: no files
std::atomic<bool> gJitMap{true};  // files can be mapped as code; false after the first refusal: they are copied to memory then
size_t PageUp(size_t n) { return (n + kJitPage - 1) & ~(kJitPage - 1); }
size_t JitFileSize(const SJitFile &h) { return kJitPage + PageUp(h.code) + ((size_t)h.functions + h.places) * sizeof(SJitRow); }
std::string JitPath(uint64_t script) {
    char name[24];
    snprintf(name, sizeof(name), "/%016llx", (unsigned long long)script);
    return gJitFolder + name;
}

// Puts a whole script to its place: from the file, or from memory if data is given (a file image, header first). The image must have no translated code yet
bool JitInstall(SX64Image &im, uint64_t script, const std::vector<uint8_t> *data) {
    if (im.jitlow) return false;
    uint8_t *const code = JitCode(im);
    const char *wrong = nullptr;
    SJitFile h = {};
    size_t size = 0;
    int fd = -1;
    if (data) memcpy(&h, data->data(), sizeof(h)), size = data->size();
    else {
        if (gJitFolder.empty() || (fd = open(JitPath(script).c_str(), O_RDONLY | O_CLOEXEC)) < 0) return false;  // usual at the first start
        struct stat st;
        if (fstat(fd, &st) || pread(fd, &h, sizeof(h), 0) != (ssize_t)sizeof(h)) wrong = "cannot be read";
        else size = (size_t)st.st_size;
    }
    if (!wrong) {
        if (memcmp(h.magic, kJitMagic, 8)) wrong = "damaged";
        else if (h.build != JitBuildId()) wrong = "";  // after an update: nothing to report
        else if (h.script != script || h.imagesize != im.size || h.code & 3 || size != JitFileSize(h)) wrong = "damaged";
        else if (size + kJitUnit > im.slots * kSlot) wrong = "too large";
    }
    if (!wrong) {
        bool copy = data || !gJitMap;
        if (!copy && mmap(code, size, PROT_READ | PROT_EXEC, MAP_PRIVATE | MAP_FIXED, fd, 0) != code) {
            Log("x64: files with translated code cannot be mapped as code here, they are copied to memory");
            gJitMap = false;
            copy = true;
        }
        if (copy) {
            if (mmap(code, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0) != code) wrong = "no memory";
            else if (data) memcpy(code, data->data(), size);
            else if (pread(fd, code, size, 0) != (ssize_t)size) wrong = "cannot be read";
            if (!wrong && mprotect(code, size, PROT_READ | PROT_EXEC)) wrong = "no executable memory";
            if (!wrong) __builtin___clear_cache((char *)code, (char *)code + size);
        }
    }
    if (!wrong && JitHash(code + 16, size - 16) != h.sum) wrong = "damaged";  // reads all of it: no page has to be fetched in the middle of a frame later
    const SJitRow *const rows = (const SJitRow *)(code + kJitPage + PageUp(h.code));
    for (uint32_t i = 0; !wrong && i < h.functions; ++i) {
        const uint64_t at = (uint64_t)im.base + rows[i].at;
        if (at < im.codebegin || at >= im.codeend || at & 15 || (rows[i].code != kJitNever && (rows[i].code & 3 || rows[i].code < kJitPage || rows[i].code >= kJitPage + h.code))) wrong = "damaged";
    }
    if (fd >= 0) close(fd);
    if (!wrong && !JitOpen(im)) wrong = "no executable memory";
    if (wrong) {
        if (*wrong) Log((std::string("[WARNING] x64: translated code of %s: ") + wrong).c_str(), im.name);
        JitFree(im);
        return false;
    }
    im.jitwhole = PageUp(size - kJitPage);
    im.wholeplaces = (const uint32_t *)(rows + h.functions);
    im.wholecount = h.places;
    for (uint32_t i = 0; i < h.functions; ++i) __atomic_store_n(&im.jit[((uint64_t)im.base + rows[i].at - im.codebegin) >> 4], rows[i].code, __ATOMIC_RELEASE);
    return true;
}
bool JitWrite(uint64_t script, const std::vector<uint8_t> &data) {
    if (gJitFolder.empty()) return false;
    const std::string path = JitPath(script), part = path + "." + std::to_string(gettid());
    const int fd = open(part.c_str(), O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, 0600);
    bool ok = fd >= 0;
    for (size_t at = 0; ok && at < data.size();) {
        const ssize_t n = write(fd, data.data() + at, data.size() - at);
        ok = n > 0;
        at += ok ? n : 0;
    }
    if (fd >= 0) ok = !close(fd) && ok;
    ok = ok && !rename(part.c_str(), path.c_str());
    if (!ok) {
        static std::atomic<bool> said;
        if (!said.exchange(true)) Log("[WARNING] x64: cannot write %s, scripts are translated at every start", path.c_str());
        if (fd >= 0) unlink(part.c_str());
    }
    return ok;
}

struct SJitJob {
    uint64_t base, serial, script, begin, end;
    uint32_t imagesize;
    std::string name;
    std::vector<uint8_t> bytes;  // a copy of the code: the script may be unloaded at any time
    std::vector<uint32_t> at;    // its functions
};
std::vector<uint8_t> JitWhole(const SJitJob &job, uint64_t &ns, SJit &jit) {  // the file image; without any lock
    const uint64_t t0 = ThreadNs();
    std::unordered_map<uint64_t, uint32_t> veneers;
    auto have = [](uint64_t) { return 0u; };
    jit.whole = true;
    for (uint32_t at : job.at) jit.Want(job.base + at);
    JitBuild(jit, have, veneers);
    JitLink(jit, job.base + kRegion + kJitPage, have, veneers);
    SJitFile h = {};
    memcpy(h.magic, kJitMagic, 8);
    h.script = job.script;
    h.build = JitBuildId();
    h.imagesize = job.imagesize;
    h.code = (uint32_t)jit.out.size() * 4;
    h.guest = jit.guest;
    h.refused = jit.refused;
    std::vector<SJitRow> rows;
    for (const SJit::SFunc &f : jit.funcs)
        if (f.at >= job.begin && f.at < job.end && !(f.at & 15)) rows.push_back({(uint32_t)(f.at - job.base), f.ok ? (uint32_t)kJitPage + f.host * 4 : kJitNever});
    h.functions = (uint32_t)rows.size();
    for (auto &p : jit.places) rows.push_back({(uint32_t)kJitPage + p.first * 4, p.second});
    h.places = (uint32_t)jit.places.size();
    std::vector<uint8_t> data(JitFileSize(h));
    memcpy(&data[kJitPage], jit.out.data(), h.code);
    if (!rows.empty()) memcpy(&data[kJitPage + PageUp(h.code)], rows.data(), rows.size() * sizeof(SJitRow));
    memcpy(data.data(), &h, sizeof(h));
    h.sum = JitHash(&data[16], data.size() - 16);
    memcpy(data.data(), &h, sizeof(h));
    ns = ThreadNs() - t0;
    return data;
}

// A script without a file is translated when it is loaded, by a thread that only takes what the game leaves. Until it is done the interpreter runs the script.
// To translate at the first call instead was a hitch each time: the first frames of a level took 40 to 100 ms longer.
// The scripts the game calls in the meantime come first. These four live for ever: the thread may wait here while the program ends.
std::mutex &gJobLock = *new std::mutex;
std::condition_variable &gJobWake = *new std::condition_variable, &gJobIdle = *new std::condition_variable;
std::deque<SJitJob> &gJobs = *new std::deque<SJitJob>;
int gJobsOpen;
uint8_t gJobState[kRegion / kSlot];  // of the image there. 1: waits for the thread, 2: and was called
#ifdef LEQ_X64_TEST
bool gJitBackground = false;  // the tests want a function at once
#else
bool gJitBackground = true;
#endif

void JitJob(const SJitJob &job) {
    uint64_t ns = 0;
    SJit jit(job.base, job.begin, job.end, job.bytes.data(), job.name.c_str());
    const std::vector<uint8_t> data = JitWhole(job, ns, jit);
    const bool written = job.script && JitWrite(job.script, data);
    std::lock_guard<std::mutex> l(gJitLock);
    JitCount(jit, ns);
    const size_t slot = (job.base - (uint64_t)gRegion) / kSlot;
    SX64Image *const im = gImages[slot];
    if (!im || im->serial != job.serial) return;  // gone, or another one has its place; the file is there for the next time
    if (!(written && JitInstall(*im, job.script, nullptr))) JitInstall(*im, job.script, &data);
    __atomic_store_n(&gJobState[slot], 0, __ATOMIC_RELEASE);
}
void JitWorker() {
    pthread_setname_np(pthread_self(), "leq scripts");
    setpriority(PRIO_PROCESS, gettid(), 10);
    for (;;) {
        SJitJob job;
        {
            std::unique_lock<std::mutex> l(gJobLock);
            gJobWake.wait(l, [] { return !gJobs.empty(); });
            auto next = std::find_if(gJobs.begin(), gJobs.end(), [](const SJitJob &j) { return __atomic_load_n(&gJobState[(j.base - (uint64_t)gRegion) / kSlot], __ATOMIC_RELAXED) == 2; });
            if (next == gJobs.end()) next = gJobs.begin();
            job = std::move(*next);
            gJobs.erase(next);
        }
        JitJob(job);
        std::lock_guard<std::mutex> l(gJobLock);
        if (!--gJobsOpen) gJobIdle.notify_all();
    }
}
void JitQueue(SX64Image &im, uint64_t script, uint64_t serial) {
    SJitJob job = {(uint64_t)im.base, serial, script, im.codebegin, im.codeend, (uint32_t)im.size, im.name, {}, {}};
    job.bytes.assign((const uint8_t *)im.codebegin, (const uint8_t *)im.codeend);
    job.bytes.resize(job.bytes.size() + 16);
    const uint8_t *b = im.base;
    const uint32_t pe = Lane<uint32_t>(b + 0x3c), pdata = Lane<uint32_t>(b + pe + 24 + 112 + 24), size = Lane<uint32_t>(b + pe + 24 + 112 + 28);
    for (uint32_t i = 0; pdata && i + 12 <= size && pdata + (uint64_t)i + 12 <= im.size; i += 12) {
        const uint32_t at = Lane<uint32_t>(b + pdata + i), info = Lane<uint32_t>(b + pdata + i + 8);
        if (at && info < im.size && !(b[info] >> 3 & 4)) job.at.push_back(at);  // 4: only a further piece of a function
    }
    std::lock_guard<std::mutex> l(gJobLock);
    static bool started;
    if (!started) started = true, std::thread(JitWorker).detach();
    gJobs.push_back(std::move(job));
    ++gJobsOpen;
    gJobWake.notify_one();
}
void JitPrepare(SX64Image *im, size_t at, uint64_t script) {  // the last step of loading: makes the image known. script: 0 = no file
    static uint64_t serial;
    im->jit.assign(((im->codeend - im->codebegin) >> 4) + 1, 0);
    bool whole = X64Mode() == 1;
    if (whole) {
        std::lock_guard<std::mutex> l(gJitLock);
        whole = JitStart();
    }
    const bool file = whole && script && JitInstall(*im, script, nullptr);
    uint64_t mine;
    {
        std::lock_guard<std::mutex> l(gLock);
        std::lock_guard<std::mutex> j(gJitLock);
        im->serial = mine = ++serial;
        gX64Jit.files += file;
        gJobState[at] = whole && !file && gJitBackground;
        for (size_t i = 0; i < im->slots; ++i) gImages[at + i] = im;
    }
    if (whole && !file && gJitBackground) JitQueue(*im, script, mine);
}
void JitWait() {  // for the tests
    std::unique_lock<std::mutex> l(gJobLock);
    gJobIdle.wait(l, [] { return !gJobsOpen; });
}

__attribute__((noinline)) void *JitFirst(uint64_t address, SX64Image &im) {  // no code there yet
    uint8_t &state = gJobState[((uint64_t)im.base - (uint64_t)gRegion) / kSlot];
    if (const uint8_t s = __atomic_load_n(&state, __ATOMIC_ACQUIRE)) {
        uint8_t waits = 1;
        if (s == 1) __atomic_compare_exchange_n(&state, &waits, 2, false, __ATOMIC_RELAXED, __ATOMIC_RELAXED);
        return nullptr;
    }
    std::unique_lock<std::mutex> lock(gJitLock, std::try_to_lock);
    if (!lock) return nullptr;  // another thread translates: the interpreter does this call, that is faster than to wait
    const uint32_t code = JitTranslate(address, im);
    return code > kJitNever ? JitCode(im) + code : nullptr;
}
// The translated function, or null: the interpreter has to do it
inline __attribute__((always_inline)) void *JitFind(uint64_t address) {
    SX64Image *im = nullptr;
    uint32_t *slot = JitSlot(address, im);
    if (!slot) return nullptr;
    const uint32_t code = __atomic_load_n(slot, __ATOMIC_ACQUIRE);
    if (__builtin_expect(code > kJitNever, 1)) return JitCode(*im) + code;
    return code ? nullptr : JitFirst(address, *im);
}

extern "C" {
void leqX64JitFix(uint64_t *args) {
    for (int i = 0; i < 8; ++i)
        if (InImage(args[i]))
            args[i] = (uint64_t)X64Native((void *)args[i]);
}
void *leqX64JitFind(uint64_t address) { return JitFind(address); }
void leqX64JitInterpret(SX64Cpu *c, uint64_t address) {
    Store(c->r[4], 8, kReturn);
    c->rip = address;
    c->res = 1;
    c->pf = c->cf = c->of = 0;
    if (!X64Run(*c, kReturn, ~0ull))
        leqX64JitFail(address, 2, 0);
}
void leqX64JitFail(uint64_t at, uint64_t what, uint64_t target) {
    SX64Cpu c;
    if (what == 0) Unknown(c, at);
    if (what == 1) snprintf(gError, sizeof(gError), "call of address 0x%llx in translated code at 0x%llx", (unsigned long long)at, (unsigned long long)target);
    if (gX64Jit.fail) gX64Jit.fail();
    char where[128] = "";
    X64Describe(what == 1 ? target : at, where, sizeof(where));
    Log("[ERROR] x64 %s", gError);
    Log("[ERROR] x64 in %s", where);
    abort();
}

#define LEQ_SAVE_GUEST(R) \
    "stp x8, x0, [" R "]\n stp x1, x19, [" R ", #16]\n stp x20, x21, [" R ", #32]\n stp x22, x23, [" R ", #48]\n" \
    "stp x2, x3, [" R ", #64]\n stp x9, x10, [" R ", #80]\n stp x24, x25, [" R ", #96]\n stp x26, x27, [" R ", #112]\n" \
    "stp q0, q1, [" R ", #128]\n stp q2, q3, [" R ", #160]\n stp q4, q5, [" R ", #192]\n stp q8, q9, [" R ", #224]\n" \
    "stp q10, q11, [" R ", #256]\n stp q12, q13, [" R ", #288]\n stp q14, q15, [" R ", #320]\n stp q16, q17, [" R ", #352]\n"
#define LEQ_LOAD_GUEST(R) \
    "ldp q0, q1, [" R ", #128]\n ldp q2, q3, [" R ", #160]\n ldp q4, q5, [" R ", #192]\n ldp q8, q9, [" R ", #224]\n" \
    "ldp q10, q11, [" R ", #256]\n ldp q12, q13, [" R ", #288]\n ldp q14, q15, [" R ", #320]\n ldp q16, q17, [" R ", #352]\n" \
    "ldp x8, x0, [" R "]\n ldp x1, x19, [" R ", #16]\n ldp x20, x21, [" R ", #32]\n ldp x22, x23, [" R ", #48]\n" \
    "ldp x2, x3, [" R ", #64]\n ldp x9, x10, [" R ", #80]\n ldp x24, x25, [" R ", #96]\n ldp x26, x27, [" R ", #112]\n"
#define LEQ_SAVE_HOST \
    "stp x29, x30, [sp, #-176]!\n mov x29, sp\n stp x19, x20, [sp, #16]\n stp x21, x22, [sp, #32]\n stp x23, x24, [sp, #48]\n" \
    "stp x25, x26, [sp, #64]\n stp x27, x28, [sp, #80]\n stp d8, d9, [sp, #96]\n stp d10, d11, [sp, #112]\n stp d12, d13, [sp, #128]\n stp d14, d15, [sp, #144]\n"
#define LEQ_LOAD_HOST \
    "ldp x19, x20, [sp, #16]\n ldp x21, x22, [sp, #32]\n ldp x23, x24, [sp, #48]\n" \
    "ldp x25, x26, [sp, #64]\n ldp x27, x28, [sp, #80]\n ldp d8, d9, [sp, #96]\n ldp d10, d11, [sp, #112]\n ldp d12, d13, [sp, #128]\n ldp d14, d15, [sp, #144]\n" \
    "ldp x29, x30, [sp], #176\n ret"

// x16 = the function; rsp is lowered for the return address already
__attribute__((naked)) void leqX64JitGuest() {
    asm volatile("stp x29, x30, [sp, #-416]!\n mov x29, sp\n str x16, [sp, #400]\n add x17, sp, #16\n" LEQ_SAVE_GUEST("x17")
                 "mov x0, x16\n bl leqX64JitFind\n str x0, [sp, #408]\n add x17, sp, #16\n" LEQ_LOAD_GUEST("x17")
                 "ldp x16, x17, [sp, #400]\n ldp x29, x30, [sp], #416\n cbz x17, 1f\n br x17\n"
                 "1: stp x29, x30, [sp, #-448]!\n mov x29, sp\n add x17, sp, #16\n" LEQ_SAVE_GUEST("x17")
                 "mov x0, x17\n mov x1, x16\n bl leqX64JitInterpret\n add x17, sp, #16\n" LEQ_LOAD_GUEST("x17")
                 "ldp x29, x30, [sp], #448\n ret");
}
__attribute__((naked)) void leqX64JitBad() { asm volatile("stp x29, x30, [sp, #-16]!\n mov x29, sp\n mov x0, x16\n mov x1, x17\n mov x2, x30\n bl leqX64JitFail\n brk #1"); }
// What Win64 makes a callee keep (rbx rbp rsi rdi r12..r15, xmm6..15) is what arm64 makes one keep (x19..x27, the low halves of v8..v15), and the scripts do keep it:
// the run test checks that. Only the two registers with a meaning of their own are saved here.
__attribute__((naked)) uint64_t leqX64JitEnter(void *, uint64_t, const uint64_t *, uint8_t *) {
    asm volatile("stp x29, x30, [sp, #-32]!\n mov x29, sp\n stp x20, x28, [sp, #16]\n"
                 "mov x16, x0\n mov x20, x1\n mov x28, x3\n mov x17, x2\n ldp x0, x1, [x17]\n ldp x2, x3, [x17, #16]\n mov x8, #0\n mov x9, #0\n mov x10, #0\n"
                 "blr x16\n mov x0, x8\n ldp x20, x28, [sp, #16]\n ldp x29, x30, [sp], #32\n ret");
}
__attribute__((naked)) void leqX64JitEnterCpu(void *, SX64Cpu *, uint8_t *) {
    asm volatile(LEQ_SAVE_HOST
                 "str x1, [sp, #160]\n mov x16, x0\n mov x28, x2\n mov x17, x1\n" LEQ_LOAD_GUEST("x17")
                 "blr x16\n ldr x17, [sp, #160]\n" LEQ_SAVE_GUEST("x17") LEQ_LOAD_HOST);
}
}

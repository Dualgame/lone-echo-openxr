// Atomic operations on misaligned addresses. The engine keeps counters and flags in packed structures; x86 does "lock" operations at any address, the
// headset's CPU (Cortex-A78C, FEAT_LSE2) only inside one 16-byte block and raises SIGBUS otherwise. An operation that crosses a block takes the lock here:
// an address either always crosses or never does, so every access to one variable goes the same way.
//   intrin.h    the engine's _Interlocked* functions test the address and call LeqSplitLock themselves
//   OnSplit     everything else (volatile loads and stores, std::atomic, the script interpreter) is emulated in the signal handler and logged once per site
#include <signal.h>
#include <stdint.h>
#include <string.h>
#include <ucontext.h>
#include <dlfcn.h>
#include "leq_platform.h"

static volatile int gSplitLock __attribute__((aligned(64)));
void LeqSplitLock() {
    while (__atomic_exchange_n(&gSplitLock, 1, __ATOMIC_ACQUIRE))
        while (__atomic_load_n(&gSplitLock, __ATOMIC_RELAXED))
            __asm__ volatile("yield");
}
void LeqSplitUnlock() { __atomic_store_n(&gSplitLock, 0, __ATOMIC_RELEASE); }

static void LogSite(uintptr_t pc, uint32_t insn, uintptr_t address) {
    static uintptr_t sites[64];
    for (uintptr_t &s : sites) {
        uintptr_t seen = 0;
        if (__atomic_compare_exchange_n(&s, &seen, pc, false, __ATOMIC_RELAXED, __ATOMIC_RELAXED)) {
            Dl_info di = {};
            dladdr((void *)pc, &di);
            NLeq::Log("misaligned atomic %08x at %s+0x%llx %s, address %p", insn, di.dli_fname ? strrchr(di.dli_fname, '/') + 1 : "?",
                (unsigned long long)(pc - (uintptr_t)di.dli_fbase), di.dli_sname ? di.dli_sname : "", (void *)address);
            return;
        }
        if (seen == pc)
            return;
    }
}

// true: the instruction was carried out and the program counter moved on
bool LeqOnSplitAtomic(int sig, siginfo_t *info, void *context) {
    if (sig != SIGBUS || info->si_code != BUS_ADRALN)
        return false;
    mcontext_t &mc = ((ucontext_t *)context)->uc_mcontext;
    const uint32_t insn = *(const uint32_t *)mc.pc;
    const unsigned bytes = 1u << (insn >> 30), rn = insn >> 5 & 31, rt = insn & 31, rs = insn >> 16 & 31;
    const uint64_t mask = bytes == 8 ? ~0ull : (1ull << bytes * 8) - 1;
    uintptr_t address = rn == 31 ? mc.sp : mc.regs[rn];
    const uint64_t source = (rs == 31 ? 0 : mc.regs[rs]) & mask, target = (rt == 31 ? 0 : mc.regs[rt]) & mask;
    enum { eLoad, eStore, eUpdate, eCompare } kind;
    if ((insn & 0x3ffffc00) == 0x08dffc00 || (insn & 0x3ffffc00) == 0x38bfc000)  // ldar, ldapr
        kind = eLoad;
    else if ((insn & 0x3ffffc00) == 0x089ffc00)  // stlr
        kind = eStore;
    else if ((insn & 0x3fa00c00) == 0x19000000) {  // stlur, ldapur
        kind = insn & 0x00400000 ? eLoad : eStore;
        address += (int64_t)((uint64_t)(insn >> 12 & 0x1ff) << 55) >> 55;
    } else if ((insn & 0x3fa07c00) == 0x08a07c00)  // cas
        kind = eCompare;
    else if ((insn & 0x3f200c00) == 0x38200000 && (insn >> 12 & 15) <= 8 && !(insn >> 12 & 4))  // ldadd, ldclr, ldeor, ldset, swp
        kind = eUpdate;
    else
        return false;
    LeqSplitLock();
    uint64_t old = 0, value = target;
    memcpy(&old, (void *)address, bytes);
    if (kind == eUpdate)
        switch (insn >> 12 & 15) {
            case 0: value = old + source; break;
            case 1: value = old & ~source; break;
            case 2: value = old ^ source; break;
            case 3: value = old | source; break;
            default: value = source;
        }
    if (kind != eLoad && !(kind == eCompare && old != source))
        memcpy((void *)address, &value, bytes);
    LeqSplitUnlock();
    const unsigned result = kind == eCompare ? rs : rt;
    if (kind != eStore && result != 31)
        mc.regs[result] = old;
    LogSite(mc.pc, insn, address);
    mc.pc += 4;
    return true;
}

// Android twin of csysfiber_win_xb1.cpp: cooperative stacks for arm64
#include "os/thread/csysfiber.h"
#include <stdint.h>
#include <sys/mman.h>
#include <unistd.h>

// Saves the callee-saved registers on the running stack and continues on the other one.
extern "C" void leq_fiber_switch(void **savesp, void *newsp);
__asm__(R"(
    .text
    .p2align 4
    .globl leq_fiber_switch
    .hidden leq_fiber_switch
    .type leq_fiber_switch, %function
leq_fiber_switch:
    sub sp, sp, #176
    stp x19, x20, [sp, #0]
    stp x21, x22, [sp, #16]
    stp x23, x24, [sp, #32]
    stp x25, x26, [sp, #48]
    stp x27, x28, [sp, #64]
    stp x29, x30, [sp, #80]
    stp d8, d9, [sp, #96]
    stp d10, d11, [sp, #112]
    stp d12, d13, [sp, #128]
    stp d14, d15, [sp, #144]
    mov x9, sp
    str x9, [x0]
    mov sp, x1
    ldp x19, x20, [sp, #0]
    ldp x21, x22, [sp, #16]
    ldp x23, x24, [sp, #32]
    ldp x25, x26, [sp, #48]
    ldp x27, x28, [sp, #64]
    ldp x29, x30, [sp, #80]
    ldp d8, d9, [sp, #96]
    ldp d10, d11, [sp, #112]
    ldp d12, d13, [sp, #128]
    ldp d14, d15, [sp, #144]
    add sp, sp, #176
    ret
    .size leq_fiber_switch, . - leq_fiber_switch
    .globl leq_fiber_start
    .hidden leq_fiber_start
    .type leq_fiber_start, %function
leq_fiber_start:
    mov x0, x20
    mov x29, xzr
    mov x30, xzr
    blr x19
    brk #0
    .size leq_fiber_start, . - leq_fiber_start
)");
extern "C" void leq_fiber_start();

namespace NRadEngine {
namespace {
struct SFiber {
    void *sp;
    void *context;
    char *stack;
    size_t size;
};
thread_local SFiber gThreadFiber;  // the thread's own stack
thread_local SFiber *gCurrent;     // 0: the thread itself
const size_t kStackSize = 1 << 20;  // CreateFiber(0): the reserve of the exe
}  // namespace

static __attribute__((noinline)) SFiber *&Current() { return gCurrent; }

void *CSysFiber::CurrentFiberID() { return Current(); }
void *CSysFiber::CurrentFiberContext() { return Current() ? Current()->context : 0; }
void *CSysFiber::CreateFiber(void (*func)(void *), void *context) {
    const size_t page = ::getpagesize();
    char *stack = (char *)::mmap(0, kStackSize + page, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE | MAP_STACK, -1, 0);
    if (stack == MAP_FAILED)
        return 0;
    ::mprotect(stack, page, PROT_NONE);
    SFiber *fiber = new SFiber;
    fiber->context = context;
    fiber->stack = stack;
    fiber->size = kStackSize + page;
    uint64_t *frame = (uint64_t *)(stack + fiber->size - 64 - 176);
    for (int i = 0; i < 22; ++i)
        frame[i] = 0;
    frame[0] = (uint64_t)func;               // x19
    frame[1] = (uint64_t)context;            // x20
    frame[11] = (uint64_t)&leq_fiber_start;  // x30
    fiber->sp = frame;
    return fiber;
}
void CSysFiber::DestroyFiber(void *fiberid) {
    SFiber *fiber = (SFiber *)fiberid;
    ::munmap(fiber->stack, fiber->size);
    delete fiber;
}
static __attribute__((noinline)) void Switch(SFiber *to) {
    SFiber *from = Current() ? Current() : &gThreadFiber;
    Current() = to == &gThreadFiber ? 0 : to;
    if (NLeq::Prof())
        NLeq::ProfFiber(Current());
    leq_fiber_switch(&from->sp, to->sp);
}
static __attribute__((noinline)) SFiber *ThreadFiber() { return &gThreadFiber; }
void CSysFiber::Resume(void *fiberid) { Switch((SFiber *)fiberid); }
void CSysFiber::Suspend() { Switch(ThreadFiber()); }
}  // namespace NRadEngine

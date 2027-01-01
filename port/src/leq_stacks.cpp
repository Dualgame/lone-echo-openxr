// See leq_stacks.h. A thread looks every 2 ms how long the frame already takes. Over the limit it sends the game thread a signal every millisecond; the handler
// follows the frame pointers. Every fourth time the threads it may wait for (tasks, DXVK, submission) get the signal too. So a usual frame costs nothing on the game thread, and a freeze of 50 ms gives about 40 stacks, also inside the kernel or a wait.
#include "leq_stacks.h"
#include "leq_platform.h"
#include <atomic>
#include <dirent.h>
#include <dlfcn.h>
#include <errno.h>
#include <fcntl.h>
#include <link.h>
#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <sys/resource.h>
#include <sys/syscall.h>
#include <sys/uio.h>
#include <time.h>
#include <ucontext.h>
#include <unistd.h>

namespace NLeq {
namespace {
const int kDepth = 24, kStacks = 2048;
const float kOver = 4;  // ms over the usual length
struct SStack {
    uint64_t when;
    uint32_t frame;
    int n, tid;
    std::atomic<bool> done;
    uintptr_t pc[kDepth];
};
SStack gStacks[kStacks];
std::atomic<uint32_t> gHead, gTail, gFrame;  // head: written by the handler; tail: by the thread
std::atomic<uint64_t> gBegin;
std::atomic<float> gUsual;
std::atomic<bool> gStarted;
std::atomic<bool> gAsked[256];  // by the last 8 bits of the thread: a signal is on the way
int gTid;

uint64_t Now() {
    timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec * 1000000000ull + t.tv_nsec;
}
// Only async-signal-safe calls. The memory is read through the kernel: a wrong frame pointer gives an error and not a crash
void Handler(int, siginfo_t *, void *context) {
    const int saved = errno;
    gAsked[gettid() & 255].store(false, std::memory_order_relaxed);
    uint32_t h = gHead.load(std::memory_order_relaxed);
    bool room;
    while ((room = h - gTail.load(std::memory_order_acquire) < (uint32_t)kStacks) && !gHead.compare_exchange_weak(h, h + 1)) {
    }
    if (room) {
        const mcontext_t &m = ((ucontext_t *)context)->uc_mcontext;
        SStack &s = gStacks[h % kStacks];
        s.when = Now();
        s.tid = gettid();
        s.frame = gFrame.load(std::memory_order_relaxed);
        s.pc[0] = m.pc;
        s.pc[1] = m.regs[30];  // a leaf function has no frame of its own; otherwise it is a second look at the caller
        s.n = 2;
        uintptr_t fp = m.regs[29];
        while (s.n < kDepth && fp && !(fp & 7)) {
            uintptr_t pair[2];
            iovec to = {pair, sizeof(pair)}, from = {(void *)fp, sizeof(pair)};
            if (syscall(SYS_process_vm_readv, getpid(), &to, 1, &from, 1, 0) != (ssize_t)sizeof(pair) || !pair[1])
                break;
            s.pc[s.n++] = pair[1] & 0x7fffffffffull;
            if (pair[0] <= fp)
                break;
            fp = pair[0];
        }
        s.done.store(true, std::memory_order_release);
    }
    errno = saved;
}
struct SOther {
    int tid;
    char name[32];
};
int Others(SOther *out, int room) {
    DIR *d = opendir("/proc/self/task");
    int n = 0;
    while (dirent *e = d ? readdir(d) : nullptr) {
        char path[64], name[32] = "";
        snprintf(path, sizeof(path), "/proc/self/task/%.12s/comm", e->d_name);
        const int f = open(path, O_RDONLY | O_CLOEXEC);
        if (f < 0)
            continue;
        const ssize_t got = read(f, name, sizeof(name) - 1);
        close(f);
        if (got > 0 && n < room && (!strncmp(name, "Task Kernel", 11) || !strncmp(name, "dxvk-", 5) || !strncmp(name, "VR Submission", 13) || !strncmp(name, "Streaming", 9))) {
            name[strcspn(name, "\n")] = 0;
            for (char *c = name; *c; ++c)
                *c = *c == ' ' ? '_' : *c;
            out[n].tid = atoi(e->d_name);
            int same = 1;
            for (int i = 0; i < n; ++i)
                same += !strncmp(out[i].name, name, strlen(name)) && out[i].name[strlen(name)] == '#';
            snprintf(out[n++].name, sizeof(out->name), "%.20s#%d", name, same);
        }
    }
    if (d)
        closedir(d);
    return n;
}
const char *Name(const SOther *others, int count, int tid) {
    for (int i = 0; i < count; ++i)
        if (others[i].tid == tid)
            return others[i].name;
    return "?";
}
void *Watch(void *) {
    pthread_setname_np(pthread_self(), "leq stacks");
    setpriority(PRIO_PROCESS, gettid(), -8);  // otherwise it sleeps exactly when all cores are busy
    Dl_info own = {};
    dladdr((void *)&StacksStart, &own);
    FILE *f = fopen((std::string(DataRoot()) + "/stacks.txt").c_str(), "w");
    if (!f)
        return nullptr;
    static SOther others[32];
    struct SMute {
        uint32_t frame;
        float ms, usual;
        int other;
        char state, where[40];
    };
    static SMute mute[512];
    int count = 0, round = 0, nmute = 0;
    uint64_t listed = 0;
    dl_iterate_phdr([](dl_phdr_info *i, size_t, void *arg) -> int {  // stacks.py compares it with its library
        void **a = (void **)arg;
        if ((void *)i->dlpi_addr != a[0])
            return 0;
        for (int n = 0; n < i->dlpi_phnum; ++n)
            if (i->dlpi_phdr[n].p_type == PT_NOTE) {
                const char *p = (const char *)i->dlpi_addr + i->dlpi_phdr[n].p_vaddr, *end = p + i->dlpi_phdr[n].p_memsz;
                while (p + 12 <= end) {
                    const uint32_t *h = (const uint32_t *)p;
                    const unsigned char *d = (const unsigned char *)p + 12 + ((h[0] + 3) & ~3u);
                    if (h[2] == 3 && h[0] == 4 && !memcmp(p + 12, "GNU", 4)) {
                        fprintf((FILE *)a[1], "# build ");
                        for (uint32_t k = 0; k < h[1]; ++k)
                            fprintf((FILE *)a[1], "%02x", d[k]);
                        fputc('\n', (FILE *)a[1]);
                    }
                    p = (const char *)d + ((h[1] + 3) & ~3u);
                }
            }
        return 1;
    }, (void *[]){own.dli_fbase, f});
    fprintf(f, "# thread, frame, ms since its begin, usual ms, addresses from the inside out; without a name: libloneecho.so\n");
    long written = 0;
    for (;;) {
        const float usual = gUsual.load(std::memory_order_relaxed);
        const uint64_t begin = gBegin.load(std::memory_order_relaxed), now = Now();
        const bool islong = usual > 0 && now > begin && (now - begin) * 1e-6f > usual + kOver && now - begin < 3000000000ull;
        if (islong) {
            syscall(SYS_tgkill, getpid(), gTid, SIGPROF);
            if (round++ % 4 == 0)
                for (int i = 0; i < count; ++i) {
                    std::atomic<bool> &asked = gAsked[others[i].tid & 255];
                    if (!asked.exchange(true)) {
                        if (syscall(SYS_tgkill, getpid(), others[i].tid, SIGPROF))
                            asked = false;  // it has ended
                    } else if (nmute < (int)(sizeof(mute) / sizeof(mute[0]))) {  // no answer for 4 ms: R wants a core or works in the kernel, D waits in the kernel
                        SMute &m = mute[nmute++];
                        m = {gFrame.load(std::memory_order_relaxed), (now - begin) * 1e-6f, usual, i, '?', ""};
                        char path[64], text[256] = "";
                        snprintf(path, sizeof(path), "/proc/self/task/%d/stat", others[i].tid);
                        int d = open(path, O_RDONLY | O_CLOEXEC);
                        if (d >= 0 && read(d, text, sizeof(text) - 1) > 0)
                            if (const char *c = strrchr(text, ')'))
                                m.state = c[2];
                        if (d >= 0)
                            close(d);
                        snprintf(path, sizeof(path), "/proc/self/task/%d/wchan", others[i].tid);
                        if ((d = open(path, O_RDONLY | O_CLOEXEC)) >= 0) {
                            if (read(d, m.where, sizeof(m.where) - 1) < 0)
                                m.where[0] = 0;
                            close(d);
                        }
                    }
                }
        } else {  // the frame is over: there is time to write
            uint32_t t = gTail.load(std::memory_order_relaxed);
            for (const uint32_t h = gHead.load(std::memory_order_acquire); t != h; ++t) {
                SStack &s = gStacks[t % kStacks];
                if (!s.done.load(std::memory_order_acquire))
                    break;  // its thread is not there yet
                s.done.store(false, std::memory_order_relaxed);
                static uint32_t frame;
                static uint64_t first;
                if (s.frame != frame)
                    frame = s.frame, first = s.when;
                if (written > 8 << 20)
                    continue;
                written += fprintf(f, "%s %u %.1f %.1f", s.tid == gTid ? "game" : Name(others, count, s.tid), s.frame, (s.when - first) * 1e-6 + usual + kOver, usual);
                for (int i = 0; i < s.n; ++i) {
                    Dl_info d = {};
                    if (dladdr((void *)s.pc[i], &d) && d.dli_fbase && d.dli_fbase != own.dli_fbase) {
                        const char *name = d.dli_fname ? strrchr(d.dli_fname, '/') : nullptr;
                        if (name && strstr(name, "dxvk"))
                            d.dli_sname = nullptr;  // stacks.py has its names
                        written += fprintf(f, " %s:%s+%zx", name ? name + 1 : "?", d.dli_sname ? d.dli_sname : "", s.pc[i] - (uintptr_t)(d.dli_sname ? d.dli_saddr : d.dli_fbase));
                    } else
                        written += fprintf(f, d.dli_fbase ? " %zx" : " ?%zx", s.pc[i] - (d.dli_fbase ? (uintptr_t)own.dli_fbase : 0));
                }
                fputc('\n', f);
            }
            for (int i = 0; i < nmute && written < 8 << 20; ++i)
                written += fprintf(f, "%s %u %.1f %.1f no_answer:%c:%s\n", others[mute[i].other].name, mute[i].frame, mute[i].ms, mute[i].usual, mute[i].state, mute[i].where);
            nmute = 0;
            if (t != gTail.load(std::memory_order_relaxed)) {
                gTail.store(t, std::memory_order_release);
                fflush(f);
            }
            if (usual > 0 && now - listed > 3000000000ull && t == gHead.load(std::memory_order_acquire))
                listed = now, count = Others(others, 32), round = 0;
        }
        usleep(islong ? 1000 : usual > 0 ? 2000 : 50000);
    }
}
}  // namespace

void StacksStart() {
    if (gStarted.exchange(true))
        return;
    gTid = gettid();
    struct sigaction a = {};
    a.sa_sigaction = Handler;
    a.sa_flags = SA_SIGINFO | SA_RESTART | SA_ONSTACK;
    sigaction(SIGPROF, &a, nullptr);
    pthread_t t;
    if (!pthread_create(&t, nullptr, Watch, nullptr))
        pthread_detach(t);
}
void StacksFrame(uint32_t frame, uint64_t now, float usual) {
    gUsual.store(0, std::memory_order_relaxed);
    gFrame.store(frame, std::memory_order_relaxed);
    gBegin.store(now, std::memory_order_relaxed);
    gUsual.store(usual, std::memory_order_release);
}
}  // namespace NLeq

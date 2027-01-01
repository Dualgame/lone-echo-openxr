// Android entry: a NativeActivity without Java code. The engine runs on the glue thread.
#include "leq_platform.h"
#include "leq_prof.h"
#include "leq_test.h"
#include <sys/syscall.h>
#include <linux/futex.h>
#include <atomic>
#include <android/log.h>
#include <android_native_app_glue.h>
#include <dlfcn.h>
#include <errno.h>
#include <fcntl.h>
#include <initializer_list>
#include <pthread.h>
#include <signal.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <sys/mman.h>
#include <sys/prctl.h>
#include <sys/stat.h>
#include <sys/system_properties.h>
#include <time.h>
#include <ucontext.h>
#include <unistd.h>
#include <sys/uio.h>
#include <unwind.h>
#include "leq_x64.h"

namespace NRadEngine {
int RADMainCRT(const char *commandline);
}

namespace NLeq {
static android_app *gApp;
static char gRoot[512] = "/sdcard/Android/data/com.leq.loneecho/files";
static int gLog = -1;

const char *DataRoot() { return gRoot; }
void ZeroPages(void *memory, size_t size) {
    const uintptr_t page = sysconf(_SC_PAGESIZE), begin = (uintptr_t)memory & 0xffffffffffffffull, first = (begin + page - 1) & ~(page - 1), last = (begin + size) & ~(page - 1);  // without the tag
    if (size < 64 << 10 || madvise((void *)first, last - first, MADV_DONTNEED)) {
        memset(memory, 0, size);
        return;
    }
    memset(memory, 0, first - begin);
    memset((char *)memory + (last - begin), 0, begin + size - last);
}
int gTaskWait = 1;
bool gTestSaves;
void WaitABit(unsigned int &tries) {
    if (!gTaskWait || ++tries < 400)  // one try of the task loop is 0.1 to 0.2 microseconds
        return;
    static thread_local bool exact;
    if (!exact)  // otherwise the kernel adds 50 microseconds
        exact = true, prctl(PR_SET_TIMERSLACK, 1000);
    const timespec t = {0, tries < 500 ? 10000 : 50000};
    nanosleep(&t, nullptr);
}
int gTaskSleep = 1, gPairSpan = 1, gMipEvery = 4;
unsigned int gSmallMap = 4;
bool TinyTask(const char *name) {  // the pieces of these are nearly always below 3 us (measured in the station)
    static const char *const kNames[] = {"ph|zone|res_indep_set", "ph|zone|finpartaccum", "ph|zone|softskincorr", "ph|zone|movetotime", "ph|zone|mass_props"};
    for (const char *n : kNames)
        if (!strcmp(n, name))
            return true;
    return false;
}
static std::atomic<unsigned int> gWork;
static std::atomic<int> gSleepers;
unsigned int WorkCount() { return gWork.load(std::memory_order_seq_cst); }
void WorkAdded() {
    if (!gTaskSleep)
        return;
    gWork.fetch_add(1, std::memory_order_seq_cst);
    if (gSleepers.load(std::memory_order_seq_cst) > 0)
        syscall(__NR_futex, &gWork, FUTEX_WAKE_PRIVATE, 1, nullptr, nullptr, 0);
}
void WaitForWork(unsigned int &tries, unsigned int seen) {
    if (!gTaskSleep || !gTaskWait)
        return WaitABit(tries);
    if (++tries < 400)
        return;
    gSleepers.fetch_add(1, std::memory_order_seq_cst);
    const timespec t = {0, 1000000};  // a task that another thread takes out and puts back is not counted: never sleep long
    syscall(__NR_futex, &gWork, FUTEX_WAIT_PRIVATE, seen, &t, nullptr, 0);
    gSleepers.fetch_sub(1, std::memory_order_seq_cst);
}
android_app *App() { return gApp; }
unsigned int GameCoreCount() {
    char prop[PROP_VALUE_MAX] = "";
    if (__system_property_get("debug.leq.cores", prop) > 0 && atoi(prop) > 0)
        return (unsigned int)atoi(prop);
    // The headset has six cores and gives an app in the headset three of them (cpuset "immersive"; an app that starts still sees all). The engine makes two task
    // threads of 4, beside the game thread. With four task threads a frame of the Fury took 31.7 ms of CPU time in place of 28.8; with one, a level load now and
    // then had only the game thread to run on
    return 4;
}
void Log(const char *format, ...) {
    char text[4096];
    timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    const int head = snprintf(text, sizeof(text), "%5ld.%03ld %5d ", ts.tv_sec, ts.tv_nsec / 1000000, gettid());
    va_list args;
    va_start(args, format);
    int n = vsnprintf(text + head, sizeof(text) - head - 1, format, args);
    va_end(args);
    if (n < 0)
        return;
    __android_log_write(ANDROID_LOG_INFO, "LoneEcho", text + head);
    if (gLog >= 0) {
        n = head + n < (int)sizeof(text) - 2 ? head + n : (int)sizeof(text) - 2;
        text[n] = '\n';
        (void)!write(gLog, text, n + 1);
    }
}

unsigned int PumpEvents() {
    int events;
    android_poll_source *source;
    while (ALooper_pollAll(0, 0, &events, (void **)&source) >= 0) {
        if (source)
            source->process(gApp, source);
        if (gApp->destroyRequested)
            return 0;
    }
    return 1;
}

struct SFrames {
    int count;
    int skip;
};
static _Unwind_Reason_Code PrintFrame(_Unwind_Context *context, void *data) {
    SFrames &f = *(SFrames *)data;
    const uintptr_t pc = _Unwind_GetIP(context);
    Dl_info info = {};
    if (pc && dladdr((void *)pc, &info)) {
        const char *file = info.dli_fname ? strrchr(info.dli_fname, '/') : 0;
        Log("  #%02d %s+0x%lx %s", f.count, file ? file + 1 : "?", (unsigned long)(pc - (uintptr_t)info.dli_fbase), info.dli_sname ? info.dli_sname : "");
    } else
        Log("  #%02d 0x%lx", f.count, (unsigned long)pc);
    return ++f.count < 48 ? _URC_NO_REASON : _URC_END_OF_STACK;
}
static struct sigaction gOldActions[32];
}
bool LeqOnSplitAtomic(int sig, siginfo_t *info, void *context);  // leq_atomic.cpp
namespace NLeq {
static void OnCrash(int sig, siginfo_t *info, void *ucontext) {
    if (LeqOnSplitAtomic(sig, info, ucontext))
        return;
    static volatile int entered;
    if (__sync_lock_test_and_set(&entered, 1) == 0) {
        const mcontext_t &mc = ((ucontext_t *)ucontext)->uc_mcontext;
        char name[16] = "";
        pthread_getname_np(pthread_self(), name, sizeof(name));
        Dl_info di = {};
        dladdr((void *)mc.pc, &di);
        Log("CRASH signal %d code %d address %p thread %s", sig, info->si_code, info->si_addr, name);
        Log("  pc 0x%llx (%s+0x%llx %s) lr 0x%llx sp 0x%llx", mc.pc, di.dli_fname ? di.dli_fname : "?", mc.pc - (unsigned long long)di.dli_fbase,
            di.dli_sname ? di.dli_sname : "", mc.regs[30], mc.sp);
        for (int i = 0; i < 28; i += 4)
            Log("  x%-2d %016llx %016llx %016llx %016llx", i, mc.regs[i], mc.regs[i + 1], mc.regs[i + 2], mc.regs[i + 3]);
        if (FILE *maps = fopen("/proc/self/maps", "re")) {  // the mapping of the address and its neighbours
            char line[400], last[400] = "";
            const unsigned long long at = (unsigned long long)info->si_addr & 0xffffffffffffffull;
            for (unsigned long long a, b; fgets(line, sizeof(line), maps); strcpy(last, line))
                if (sscanf(line, "%llx-%llx", &a, &b) == 2 && b > at) {
                    Log("  map %s  map %s%s", last, line, fgets(last, sizeof(last), maps) ? last : "");
                    break;
                }
            fclose(maps);
        }
        SFrames frames = {};
        _Unwind_Backtrace(PrintFrame, &frames);
        // translated script code has no unwind tables and the list above ends there; its frame pointers go on. Read through the kernel: the chain may be broken
        char script[128];
        if (X64Describe(mc.pc, script, sizeof(script)))
            Log("  pc in %s", script);
        unsigned long long frame[2] = {mc.regs[29], 0};
        for (int i = 0; i < 48 && frame[0] && !(frame[0] & 7); ++i) {
            iovec to = {frame, sizeof(frame)}, from = {(void *)frame[0], sizeof(frame)};
            if (process_vm_readv(getpid(), &to, 1, &from, 1, 0) != (ssize_t)sizeof(frame))
                break;
            if (X64Describe(frame[1] - 4, script, sizeof(script)))
                Log("  fp #%02d %s", i, script);
        }
        if (gLog >= 0)
            fsync(gLog);
    }
    sigaction(sig, &gOldActions[sig], 0);  // the tombstone comes from the default handler
}
static void InstallCrashHandler() {
    static char stack[1 << 16];
    stack_t ss = {stack, 0, sizeof(stack)};
    sigaltstack(&ss, 0);
    struct sigaction action = {};
    action.sa_sigaction = OnCrash;
    action.sa_flags = SA_SIGINFO | SA_ONSTACK;
    for (int sig : {SIGSEGV, SIGBUS, SIGILL, SIGABRT, SIGFPE, SIGTRAP})
        sigaction(sig, &action, &gOldActions[sig]);
}

// Command line: <data root>/commandline.txt, then the property debug.leq.args
static void ReadCommandLine(char *out, size_t size) {
    snprintf(out, size, "loneecho.exe ");
    char path[600];
    snprintf(path, sizeof(path), "%s/commandline.txt", gRoot);
    if (FILE *f = fopen(path, "re")) {
        const size_t used = strlen(out);
        const size_t n = fread(out + used, 1, size - used - 1, f);
        out[used + n] = 0;
        fclose(f);
    }
    char prop[PROP_VALUE_MAX] = "";
    if (__system_property_get("debug.leq.args", prop) > 0) {
        strncat(out, " ", size - strlen(out) - 1);
        strncat(out, prop, size - strlen(out) - 1);
    }
    for (char *c = out; *c; ++c)
        if (*c == '\n' || *c == '\r')
            *c = ' ';
}
// <data root>/env.txt: NAME=VALUE lines, for the debug options of DXVK (DXVK_HUD, DXVK_SHADER_DUMP_PATH, DXVK_CONFIG ...)
static void ReadEnvironment() {
    if (gApp->activity->internalDataPath) {
        setenv("DXVK_SHADER_CACHE_PATH", gApp->activity->internalDataPath, 1);
        // Translated scripts, one file each. Property debug.leq.x64files 0: none, every start translates them again
        char prop[PROP_VALUE_MAX] = "";
        if (__system_property_get("debug.leq.x64files", prop) <= 0 || atoi(prop))
            X64SetFolder((std::string(gApp->activity->internalDataPath) + "/scripts-arm64").c_str());
    }
    char line[600];
    snprintf(line, sizeof(line), "%s/env.txt", gRoot);
    FILE *f = fopen(line, "re");
    while (f && fgets(line, sizeof(line), f)) {
        line[strcspn(line, "\r\n")] = 0;
        if (char *v = strchr(line, '=')) {
            *v++ = 0;
            setenv(line, v, 1);
            Log("%s=%s", line, v);
        }
    }
    if (f)
        fclose(f);
    char prop[PROP_VALUE_MAX] = "";  // debug.leq.env: NAME=VALUE,NAME=VALUE for the starts until it is changed
    __system_property_get("debug.leq.env", prop);
    for (char *rest = prop, *one; (one = strsep(&rest, ","));)
        if (char *v = strchr(one, '=')) {
            *v++ = 0;
            setenv(one, v, 1);
            Log("%s=%s (property)", one, v);
        }
}
static void OnAppCmd(android_app *, int32_t cmd) { Log("activity command %d", cmd); }
}  // namespace NLeq

void android_main(android_app *app) {
    using namespace NLeq;
    gApp = app;
    app->onAppCmd = OnAppCmd;
    char saves[PROP_VALUE_MAX] = "";
    if (__system_property_get("debug.leq.saves", saves) > 0)
        gTestSaves = !strcmp(saves, "test");
    if (app->activity->externalDataPath)
        snprintf(gRoot, sizeof(gRoot), "%s", app->activity->externalDataPath);
    char path[600];
    snprintf(path, sizeof(path), "%s/leq.log", gRoot);
    char old[600];
    snprintf(old, sizeof(old), "%s/leq.prev.log", gRoot);
    rename(path, old);
    gLog = open(path, O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, 0660);
    dup2(gLog, STDOUT_FILENO);  // DXVK and the engine's printf
    dup2(gLog, STDERR_FILENO);
    InstallCrashHandler();
    chdir(gRoot);
    ReadEnvironment();
    char commandline[2048];
    ReadCommandLine(commandline, sizeof(commandline));
    Log("Lone Echo for Quest 3, data %s, command line: %s", gRoot, commandline);
    ProfInit();
    TestStart();
    const int result = NRadEngine::RADMainCRT(commandline);
    Log("engine returned %d", result);
    ANativeActivity_finish(app->activity);
    _exit(result);
}

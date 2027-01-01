#ifdef LEQ_VK
#include "../vk/leq_vk_recorder.h"
#endif
#include "leq_spin.h"
#include "leq_draws.h"
//
// Every thread writes 16-byte events to a ring of its own; one writer thread empties the rings into the file every 20 ms and adds the slow samples
// (memory, threads, temperature). GPU zones are D3D11 timestamp queries, read back some frames later, never waited for.
#include "leq_prof.h"
#include "leq_platform.h"
#include "leq_spikes.h"
#include "leq_stacks.h"
#include "leq_test.h"
#include <algorithm>
#include <android_native_app_glue.h>
#include <atomic>
#include <cxxabi.h>
#include <d3d11.h>
#include <dirent.h>
#include <dlfcn.h>
#include <dxgi1_4.h>
#include <fcntl.h>
#include <jni.h>
#include <mutex>
#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <stdlib.h>
#include <string>
#include <string.h>
#include <sys/mman.h>
#include <sys/resource.h>
#include <sys/system_properties.h>
#include <time.h>
#include <unistd.h>
#include <vector>

namespace NLeq {
unsigned gProf;
uint64_t gProfSum[kProfSums];
uint64_t gProfLoad;
std::atomic<int> gSpikeSkip;  // frames that a test has made long

namespace {
enum EEvent { kBegin = 1, kEnd, kFiber, kCount, kFrame, kMark, kGpuBegin, kGpuEnd, kGpuFrame, kDisplay, kGpuClock };
struct SEvent {
    uint64_t when;  // ticks << 8 | EEvent
    uint32_t a, b;
};
const uint32_t kRing = 1 << 16, kGameRing = 1 << 18, kReserve = 2048;  // events of a thread, of the game thread; the last ones are kept for the ends of open zones
struct SRing {
    SEvent *ev;
    uint32_t size;
    std::atomic<uint32_t> head, tail;
    std::atomic<uint32_t> dropped;
    unsigned run;    // recording the fields below belong to
    int marks;       // open ProfGpuBegin
    unsigned markrun[32];
    int tid;
    char name[16];
};
std::mutex gLock;  // the list of rings, start and stop
std::vector<SRing *> gRings;
thread_local SRing *tRing;
// The black box: no recording runs, but the zones are on and the rings overwrite their oldest events; only a spike writes them to a file
bool gBox;
inline bool Box() { return __atomic_load_n(&gBox, __ATOMIC_RELAXED); }
inline bool Records() { return Prof() && !Box(); }
unsigned gRun;  // the number of the last recording or box

inline uint64_t Ticks() {
    uint64_t t;
    asm volatile("mrs %0, cntvct_el0" : "=r"(t));
#ifdef LEQ_PROF_TEST  // the counter of qemu does not fit into the 56 bits of an event
    t = t << 8 >> 8;
#endif
    return t;
}
uint64_t TickRate() {
    uint64_t f;
    asm volatile("mrs %0, cntfrq_el0" : "=r"(f));
    return f;
}
int64_t MonotonicNs() {
    timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1000000000ll + ts.tv_nsec;
}

SEvent *NewEvents(uint32_t size) {  // null: no memory; Push counts the events as lost
    void *p = mmap(nullptr, size * sizeof(SEvent), PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
    if (p == MAP_FAILED)
        Log("profiler: no memory for events: %s", strerror(errno));
    return p == MAP_FAILED ? nullptr : (SEvent *)p;
}
SRing *NewRing(int tid, const char *name) {
    SRing *r = new SRing();
    r->ev = NewEvents(r->size = kRing);
    r->tid = tid;
    snprintf(r->name, sizeof(r->name), "%s", name);
    std::lock_guard<std::mutex> l(gLock);
    gRings.push_back(r);
    return r;
}
// Not inlined, as everything here that touches the thread's data: a fiber may come back on another thread
__attribute__((noinline)) SRing *Ring() {
    if (!tRing) {
        char name[16] = "";
        pthread_getname_np(pthread_self(), name, sizeof(name));
        tRing = NewRing(gettid(), name);
    }
    if (tRing->run != gProf) {
        tRing->run = gProf;
        tRing->marks = 0;
    }
    return tRing;
}
inline bool Push(SRing *r, uint64_t ticks, EEvent type, uint32_t a, uint32_t b, uint32_t reserve) {
    const uint32_t h = r->head.load(std::memory_order_relaxed);
    if (__builtin_expect(!r->ev, 0) || (h - r->tail.load(std::memory_order_acquire) >= r->size - reserve && !Box())) {
        r->dropped.fetch_add(1, std::memory_order_relaxed);
        return false;
    }
    r->ev[h & (r->size - 1)] = {ticks << 8 | type, a, b};
    r->head.store(h + 1, std::memory_order_release);
    return true;
}

// ---- names: a table that only grows

const uint32_t kNames = 1 << 14;
struct SName {
    std::atomic<uint64_t> hash;
    std::atomic<char *> text;
    bool written, wait;
} gNames[kNames];

struct SFunction {
    std::atomic<const void *> function;
    std::atomic<uint32_t> id;
} gFunctions[4096];

// ---- requests and state of the recording

std::mutex gRequestLock;
bool gWantStart, gWantStop;
double gWantSeconds;
bool gWantLight, gLight;  // light: frames, waits and counters, no other zones, no GPU queries
std::string gWantName;
std::atomic<bool> gDone{true};  // the writer closed the file
std::string gPath;
int gFile = -1;
const uint64_t kMaxBytes = 2ull << 30;  // a recording ends here, or when the storage is full
std::atomic<bool> gFull;
uint64_t gStartTicks, gStopTicks;  // stop 0: open end
std::atomic<uint64_t> gBytes, gEvents;
std::atomic<uint32_t> gGpuSkipped, gDisjoint;
std::atomic<uint32_t> gFrameNumber;
ID3D11Device *gDevice;

// for the summary of the command "prof"
struct SLive {
    float cpu[512], gpu[512];
    uint32_t frames, gpuframes;
    uint64_t last;
    uint32_t missed;
} gLive;

// ---- file

void Write(const void *p, size_t n) {
    for (const char *c = (const char *)p; n;) {
        const ssize_t w = write(gFile, c, n);
        if (w <= 0) {
            gFull = true;
            return;
        }
        c += w, n -= w, gBytes += w;
    }
}
void Chunk(char type, uint32_t tid, const std::string &data) {
    const uint32_t head[4] = {(uint32_t)type, tid, (uint32_t)data.size(), 0x4b4e4843};
    Write(head, 16);
    Write(data.data(), data.size());
}
template <class T> void Put(std::string &s, const T &v) { s.append((const char *)&v, sizeof(v)); }

void Drain() {
    std::vector<SRing *> rings;
    {
        std::lock_guard<std::mutex> l(gLock);
        rings = gRings;
    }
    static std::string data, names;
    for (SRing *r : rings) {
        const uint32_t t = r->tail.load(std::memory_order_relaxed), n = r->head.load(std::memory_order_acquire) - t;
        if (!n)
            continue;
        data.clear();
        const uint32_t at = t & (r->size - 1), first = std::min(n, r->size - at);
        data.append((const char *)(r->ev + at), first * sizeof(SEvent));
        data.append((const char *)r->ev, (n - first) * sizeof(SEvent));
        r->tail.store(t + n, std::memory_order_release);
        Chunk('E', r->tid, data);
        gEvents += n;
    }
    names.clear();
    for (uint32_t i = 0; i < kNames; ++i) {
        const char *text = gNames[i].text.load(std::memory_order_acquire);
        if (text && !gNames[i].written) {
            gNames[i].written = true;
            Put(names, i + 1);
            Put(names, (uint32_t)strlen(text));
            names += text;
        }
    }
    if (!names.empty())
        Chunk('N', 0, names);
}

// ---- samples of the writer thread

double ReadNumber(const char *path) {  // -1: not readable
    char text[64];
    const int f = open(path, O_RDONLY | O_CLOEXEC);
    if (f < 0)
        return -1;
    const ssize_t n = read(f, text, sizeof(text) - 1);
    close(f);
    if (n <= 0)
        return -1;
    text[n] = 0;
    return atof(text);
}
void SampleMemory() {
    static const unsigned kRss = ProfName("memory resident MB"), kSwap = ProfName("memory swapped MB"), kGpu = ProfName("memory DXVK local used MiB"), kFree = ProfName("memory free in the system MB");
    char line[200];
    if (FILE *f = fopen("/proc/self/status", "re")) {
        while (fgets(line, sizeof(line), f)) {
            if (!strncmp(line, "VmRSS:", 6))
                ProfCount(kRss, atof(line + 6) / 1024);
            else if (!strncmp(line, "VmSwap:", 7))
                ProfCount(kSwap, atof(line + 7) / 1024);
        }
        fclose(f);
    }
    if (FILE *f = fopen("/proc/meminfo", "re")) {
        while (fgets(line, sizeof(line), f))
            if (!strncmp(line, "MemAvailable:", 13))
                ProfCount(kFree, atof(line + 13) / 1024);
        fclose(f);
    }
    if (ID3D11Device *device = __atomic_load_n(&gDevice, __ATOMIC_ACQUIRE)) {
        static IDXGIAdapter3 *adapter;
        if (!adapter) {
            IDXGIDevice *d = nullptr;
            IDXGIAdapter *a = nullptr;
            if (SUCCEEDED(device->QueryInterface(__uuidof(IDXGIDevice), (void **)&d)) && SUCCEEDED(d->GetAdapter(&a)))
                a->QueryInterface(__uuidof(IDXGIAdapter3), (void **)&adapter);
            if (a)
                a->Release();
            if (d)
                d->Release();
        }
        // On Quest both DXGI segments report the same local heaps.
        DXGI_QUERY_VIDEO_MEMORY_INFO info;
        if (adapter && SUCCEEDED(adapter->QueryVideoMemoryInfo(0, DXGI_MEMORY_SEGMENT_GROUP_LOCAL, &info)))
            ProfCount(kGpu, info.CurrentUsage / 1048576.0);
    }
}
double BatteryTemperature() {  // the last ACTION_BATTERY_CHANGED, 0.1 degrees; -1: no answer
    ANativeActivity *a = App()->activity;
    JNIEnv *env = nullptr;  // of this thread; every recording has a new writer thread, which Writer detaches at its end
    JavaVMAttachArgs args = {JNI_VERSION_1_6, "leq prof", nullptr};  // without a name Java renames the thread
    if (a->vm->AttachCurrentThread(&env, &args) != JNI_OK)
        return -1;
    static jobject activity, filter;
    static jmethodID registerreceiver, getint;
    static jstring key;
    if (!activity) {
        activity = a->clazz;
        jclass fc = env->FindClass("android/content/IntentFilter"), ic = env->FindClass("android/content/Intent");
        filter = env->NewGlobalRef(env->NewObject(fc, env->GetMethodID(fc, "<init>", "(Ljava/lang/String;)V"), env->NewStringUTF("android.intent.action.BATTERY_CHANGED")));
        registerreceiver = env->GetMethodID(env->GetObjectClass(activity), "registerReceiver", "(Landroid/content/BroadcastReceiver;Landroid/content/IntentFilter;)Landroid/content/Intent;");
        getint = env->GetMethodID(ic, "getIntExtra", "(Ljava/lang/String;I)I");
        key = (jstring)env->NewGlobalRef(env->NewStringUTF("temperature"));
    }
    jobject intent = env->CallObjectMethod(activity, registerreceiver, (jobject) nullptr, filter);
    if (env->ExceptionCheck()) {
        env->ExceptionClear();
        return -1;
    }
    const int t = intent ? env->CallIntMethod(intent, getint, key, -1) : -1;
    if (intent)
        env->DeleteLocalRef(intent);
    return t < 0 ? -1 : t / 10.0;
}
struct SSource {
    std::string path;
    unsigned id;
    double scale;
};
std::vector<SSource> gSources;
std::string gUnreadable;
void FindSources() {
    char path[200], text[64];
    gSources.clear();
    gUnreadable.clear();
    auto add = [&](const std::string &p, const std::string &name, double scale) {
        if (ReadNumber(p.c_str()) > 0)
            gSources.push_back({p, ProfName(name.c_str()), scale});
        else
            gUnreadable += p + "\n";
    };
    for (int c = 0; c < 16; ++c) {
        snprintf(path, sizeof(path), "/sys/devices/system/cpu/cpu%d/cpufreq/scaling_cur_freq", c);
        if (c && access(path, F_OK))
            break;
        snprintf(text, sizeof(text), "clock CPU %d MHz", c);
        add(path, text, 1e-3);
    }
    add("/sys/class/kgsl/kgsl-3d0/gpuclk", "clock GPU MHz", 1e-6);
    add("/sys/class/kgsl/kgsl-3d0/gpu_busy_percentage", "GPU busy %", 1);
    add("/sys/class/kgsl/kgsl-3d0/temp", "temperature GPU C", 1e-3);
    for (int z = 0; z < 100; ++z) {
        snprintf(path, sizeof(path), "/sys/class/thermal/thermal_zone%d/type", z);
        const int f = open(path, O_RDONLY | O_CLOEXEC);
        if (f < 0) {
            if (!z)
                gUnreadable += "/sys/class/thermal/thermal_zone*\n";
            break;
        }
        const ssize_t n = read(f, text, sizeof(text) - 1);
        close(f);
        text[n > 0 ? n - 1 : 0] = 0;
        if (strstr(text, "gpu") || strstr(text, "cpu") || strstr(text, "soc") || strstr(text, "skin")) {
            snprintf(path, sizeof(path), "/sys/class/thermal/thermal_zone%d/temp", z);
            add(path, std::string("temperature ") + text + " C", 1e-3);
        }
    }
}
void SampleSlow() {  // once a second
    static const unsigned kBattery = ProfName("temperature battery C"), kStatus = ProfName("thermal status"), kHeadroom = ProfName("thermal headroom");
    const double t = BatteryTemperature();
    if (t >= 0)
        ProfCount(kBattery, t);
    static void *lib = dlopen("libandroid.so", RTLD_NOW);
    static auto acquire = (void *(*)())dlsym(lib, "AThermal_acquireManager");
    static auto status = (int (*)(void *))dlsym(lib, "AThermal_getCurrentThermalStatus");
    static auto headroom = (float (*)(void *, int))dlsym(lib, "AThermal_getThermalHeadroom");
    static void *manager = acquire ? acquire() : nullptr;
    if (manager && status)
        ProfCount(kStatus, status(manager));
    if (manager && headroom) {
        const float h = headroom(manager, 0);
        if (h == h)
            ProfCount(kHeadroom, h);
    }
}
// The scheduler's account of every thread of the process, also of those without zones (DXVK, sound): running and waiting-for-a-core time in ns
void SampleThreads() {
    std::string data;
    Put(data, Ticks());
    if (DIR *d = opendir("/proc/self/task")) {
        while (dirent *e = readdir(d)) {
            const int tid = atoi(e->d_name);
            if (!tid)
                continue;
            char path[64], text[128] = "", name[16] = "";
            snprintf(path, sizeof(path), "/proc/self/task/%d/schedstat", tid);
            int f = open(path, O_RDONLY | O_CLOEXEC);
            if (f < 0)
                continue;
            ssize_t n = read(f, text, sizeof(text) - 1);
            close(f);
            unsigned long long run = 0, wait = 0;
            if (n <= 0 || sscanf(text, "%llu %llu", &run, &wait) != 2)
                continue;
            snprintf(path, sizeof(path), "/proc/self/task/%d/comm", tid);
            f = open(path, O_RDONLY | O_CLOEXEC);
            if (f >= 0) {
                n = read(f, name, sizeof(name) - 1);
                name[n > 0 ? n - 1 : 0] = 0;
                close(f);
            }
            Put(data, (uint32_t)tid);
            data.append(name, 16);
            Put(data, (uint64_t)run);
            Put(data, (uint64_t)wait);
        }
        closedir(d);
    }
    Chunk('S', 0, data);
}
void ClockChunk() {
    std::string data;
    const uint64_t a = Ticks();
    const int64_t m = MonotonicNs();
    const uint64_t b = Ticks();
    Put(data, a + (b - a) / 2);
    Put(data, m);
    Put(data, TickRate());
    Chunk('C', 0, data);
}
void *Writer(void *) {
    pthread_setname_np(pthread_self(), "leq prof");
    std::string info = "version=1\n";
    char prop[PROP_VALUE_MAX];
    for (const char *p : {"ro.product.model", "ro.build.version.incremental"}) {
        prop[0] = 0;
        __system_property_get(p, prop);
        info += std::string(p) + "=" + prop + "\n";
    }
    ClockChunk();
    Chunk('I', 0, info + "start=" + std::to_string(gStartTicks) + (gLight ? "\nlight=1\n" : "\n"));
    FindSources();
    for (int turn = 0;; ++turn) {
        const bool last = !gProf;
        Drain();
        if (last)
            break;
        if (gFull.exchange(false) || gBytes > kMaxBytes) {
            Log("[ERROR] profiler: the file is full, the recording ends");
            std::lock_guard<std::mutex> l(gRequestLock);
            gWantStop = true;
        }
        if (turn % 5 == 0) {
            static const unsigned kSample = ProfName("profiler samples");
            const unsigned run = ProfBegin(kSample);
            SampleMemory();
            for (const SSource &s : gSources)
                ProfCount(s.id, ReadNumber(s.path.c_str()) * s.scale);
            SampleThreads();
            if (turn % 50 == 0)
                SampleSlow();
            ProfEnd(run);
        }
        usleep(20000);
    }
    SampleThreads();
    ClockChunk();
    std::string end = "stop=" + std::to_string(gStopTicks) + "\ngpu_frames_skipped=" + std::to_string(gGpuSkipped) + "\ngpu_disjoint=" + std::to_string(gDisjoint) + "\n";
    {
        std::lock_guard<std::mutex> l(gLock);
        for (SRing *r : gRings) {
            char name[16] = "";
            std::string data;
            snprintf(name, sizeof(name), "%s", r->name);
            data.append(name, 16);
            Put(data, r->dropped.exchange(0));
            Chunk('T', r->tid, data);
            if (r->ev)
                madvise(r->ev, r->size * sizeof(SEvent), MADV_DONTNEED);
        }
    }
    for (size_t i = 0, e; (e = gUnreadable.find('\n', i)) != std::string::npos; i = e + 1)
        end += "unreadable=" + gUnreadable.substr(i, e - i) + "\n";
    Chunk('I', 0, end);
    App()->activity->vm->DetachCurrentThread();
    close(gFile);
    gFile = -1;
    Log("profiler: %s, %llu events, %llu KB", gPath.c_str(), (unsigned long long)gEvents, (unsigned long long)gBytes >> 10);
    gDone = true;
    return nullptr;
}

// ---- GPU

struct SGpuFrame {
    enum { kFree, kOpen, kWaiting } state;
    unsigned run;
    uint32_t number, used;
    uint64_t clock;  // CPU ticks when the last command was recorded
    ID3D11Query *disjoint;
    std::vector<ID3D11Query *> queries;
    std::vector<uint32_t> names;  // 0: an end
};
const uint32_t kGpuFrames = 8, kGpuQueries = 2048;
std::mutex gGpuLock;
SGpuFrame gGpu[kGpuFrames];
uint32_t gGpuAt;
ID3D11DeviceContext *gImmediate;
SRing *gGpuRing;
int gGpuDepth;            // open zones of the frame
uint32_t gGpuLost;        // zones that found no query: their ends are left out as well
uint64_t gGpuRate;

#ifdef LEQ_VK
// The same with a pool of Vulkan timestamps. Each ends the render pass that is open: a pass is one piece of work for the tiler, a time in the middle of it says nothing
VkQueryPool gTimes;
uint64_t gLastNumber[kGpuFrames];
bool Usable(ID3D11DeviceContext *) {
    if (!gTimes) {
        VkQueryPoolCreateInfo ci = {VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO, nullptr, 0, VK_QUERY_TYPE_TIMESTAMP, kGpuFrames * kGpuQueries};
        if (vkCreateQueryPool(NLeqVk::Device().device, &ci, nullptr, &gTimes))
            return false;
        gGpuRate = (uint64_t)(1e9 / NLeqVk::Device().properties.limits.timestampPeriod + 0.5);
        gGpuRing = NewRing(0, "GPU");
        Log("profiler: GPU timestamps of %llu Hz", (unsigned long long)gGpuRate);
    }
    return true;
}
bool Stamp(uint32_t name) {  // lock held
    SGpuFrame &f = gGpu[gGpuAt];
    if (f.state == SGpuFrame::kFree) {
        NLeqVk::vkResetQueryPool(NLeqVk::Device().device, gTimes, gGpuAt * kGpuQueries, kGpuQueries);
        f.state = SGpuFrame::kOpen, f.run = gProf, f.number = gFrameNumber, f.used = 0;
        f.names.clear();
    }
    if (f.state != SGpuFrame::kOpen || (name && f.used >= kGpuQueries - 64) || f.used >= kGpuQueries)
        return false;
    NLeqVk::vkCmdWriteTimestamp2(NLeqVk::Recorder().Outside(), VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, gTimes, gGpuAt * kGpuQueries + f.used++);
    f.names.push_back(name);
    return true;
}
void EndGpuFrame(SGpuFrame &) { gLastNumber[gGpuAt] = NLeqVk::FrameNumber(); }
void Collect() {  // lock held
    for (uint32_t i = 1; i <= kGpuFrames; ++i) {
        const uint32_t at = (gGpuAt + i) % kGpuFrames;
        SGpuFrame &f = gGpu[at];
        if (f.state != SGpuFrame::kWaiting)
            continue;
        if (NLeqVk::FrameDone() < gLastNumber[at])
            return;
        const uint64_t now = Ticks();
        f.state = SGpuFrame::kFree;
        if (f.run != gProf)
            continue;
        std::vector<uint64_t> t(f.used);
        if (f.used && vkGetQueryPoolResults(NLeqVk::Device().device, gTimes, at * kGpuQueries, f.used, f.used * 8, t.data(), 8, VK_QUERY_RESULT_64_BIT))
            continue;
        Push(gGpuRing, f.clock, kGpuFrame, f.number, f.used, 0);
        uint64_t first = ~0ull, last = 0;
        for (uint32_t q = 0; q < f.used; ++q) {
            Push(gGpuRing, t[q], f.names[q] ? kGpuBegin : kGpuEnd, f.names[q], 0, f.names[q] ? kReserve : 0);
            first = std::min(first, t[q]), last = std::max(last, t[q]);
        }
        Push(gGpuRing, now, kGpuClock, (uint32_t)gGpuRate, (uint32_t)(gGpuRate >> 32), 0);
        if (last > first)
            gLive.gpu[gLive.gpuframes++ % 512] = (float)((last - first) * 1e3 / gGpuRate);
    }
}
#else
ID3D11Query *Query(SGpuFrame &f, uint32_t i) {
    if (i == f.queries.size()) {
        const D3D11_QUERY_DESC d = {D3D11_QUERY_TIMESTAMP, 0};
        ID3D11Query *q = nullptr;
        if (FAILED(gDevice->CreateQuery(&d, &q)))
            return nullptr;
        f.queries.push_back(q);
    }
    return f.queries[i];
}
bool Stamp(uint32_t name) {  // lock held
    SGpuFrame &f = gGpu[gGpuAt];
    if (f.state == SGpuFrame::kFree) {
        if (!f.disjoint) {
            const D3D11_QUERY_DESC d = {D3D11_QUERY_TIMESTAMP_DISJOINT, 0};
            if (FAILED(gDevice->CreateQuery(&d, &f.disjoint)))
                return false;
        }
        gImmediate->Begin(f.disjoint);
        f.state = SGpuFrame::kOpen;
        f.run = gProf;
        f.number = gFrameNumber;
        f.used = 0;
        f.names.clear();
    }
    if (f.state != SGpuFrame::kOpen || (name && f.used >= kGpuQueries - 64) || f.used >= kGpuQueries)
        return false;
    ID3D11Query *q = Query(f, f.used);
    if (!q)
        return false;
    gImmediate->End(q);
    f.names.push_back(name);
    ++f.used;
    return true;
}
void Collect() {  // lock held; the frames whose results are there, oldest first
    for (uint32_t i = 1; i <= kGpuFrames; ++i) {
        SGpuFrame &f = gGpu[(gGpuAt + i) % kGpuFrames];
        if (f.state != SGpuFrame::kWaiting)
            continue;
        D3D11_QUERY_DATA_TIMESTAMP_DISJOINT dj = {};
        if (gImmediate->GetData(f.disjoint, &dj, sizeof(dj), D3D11_ASYNC_GETDATA_DONOTFLUSH) != S_OK)
            return;
        const uint64_t now = Ticks();
        f.state = SGpuFrame::kFree;
        if (f.run != gProf)
            continue;
        if (dj.Disjoint || !dj.Frequency) {
            ++gDisjoint;
            continue;
        }
        if (gGpuRate != dj.Frequency) {
            gGpuRate = dj.Frequency;
            Log("profiler: GPU timestamps of %llu Hz", (unsigned long long)gGpuRate);
        }
        SRing *r = gGpuRing;
        // The frame: number and query count; then the two moments between which the GPU finished it, and the rate of its clock
        Push(r, f.clock, kGpuFrame, f.number, f.used, 0);
        uint64_t first = ~0ull, last = 0;
        for (uint32_t q = 0; q < f.used; ++q) {
            uint64_t t = 0;
            if (gImmediate->GetData(f.queries[q], &t, sizeof(t), D3D11_ASYNC_GETDATA_DONOTFLUSH) != S_OK)
                t = 0;
            Push(r, t, f.names[q] ? kGpuBegin : kGpuEnd, f.names[q], 0, f.names[q] ? kReserve : 0);
            first = std::min(first, t), last = std::max(last, t);
        }
        Push(r, now, kGpuClock, (uint32_t)gGpuRate, (uint32_t)(gGpuRate >> 32), 0);
        if (last > first && gGpuRate)
            gLive.gpu[gLive.gpuframes++ % 512] = (float)((last - first) * 1e3 / gGpuRate);
    }
}
bool Usable(ID3D11DeviceContext *c) {  // lock held; timestamps belong on the immediate context
    if (!gDevice || !c)
        return false;
    if (!gImmediate) {
        gDevice->GetImmediateContext(&gImmediate);
        SRing *r = NewRing(0, "GPU");
        gGpuRing = r;
    }
    return c == gImmediate;
}
void EndGpuFrame(SGpuFrame &f) { gImmediate->End(f.disjoint); }
#endif

void Start(const std::string &name, double seconds, bool light) {
    if (Box()) {
        __atomic_store_n(&gProf, 0u, __ATOMIC_RELEASE);
        __atomic_store_n(&gBox, false, __ATOMIC_RELEASE);
    }
    if (gProf || !gDone)
        return;
    gPath = std::string(DataRoot()) + "/" + name + ".leqprof";
    gFile = open(gPath.c_str(), O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, 0660);
    if (gFile < 0) {
        Log("profiler: cannot write %s", gPath.c_str());
        return;
    }
    gDone = false;
    gBytes = gEvents = 0;
    gFull = false;
    gGpuSkipped = gDisjoint = 0;
    gLight = light;
    gLive = SLive();
    for (uint64_t &s : gProfSum)
        s = 0;
    for (SName &n : gNames)
        n.written = false;
    {
        std::lock_guard<std::mutex> l(gLock);
        for (SRing *r : gRings)
            r->tail.store(r->head.load()), r->dropped = 0;
    }
    Write("LEQPROF1", 8);
    gStartTicks = Ticks();
    gStopTicks = seconds > 0 ? gStartTicks + (uint64_t)(seconds * TickRate()) : 0;
    __atomic_store_n(&gProf, ++gRun, __ATOMIC_RELEASE);
    pthread_t t;
    if (const int error = pthread_create(&t, nullptr, Writer, nullptr)) {
        __atomic_store_n(&gProf, 0u, __ATOMIC_RELEASE);
        close(gFile);
        gFile = -1;
        gDone = true;
        Log("profiler: no thread for the recording: %s", strerror(error));
        return;
    }
    pthread_detach(t);
    Log("profiler: records to %s", gPath.c_str());
}
void Stop() {
    if (!Records())
        return;
    gStopTicks = Ticks();
    __atomic_store_n(&gProf, 0u, __ATOMIC_RELEASE);
}

// ---- spikes: counted in every run; the black box keeps the zones around some of them

const int kBoxFiles = 8, kBoxAfter = 8;  // files of a run; frames after a spike that belong to it
const double kBoxPause = 10;             // s between two files
enum { kBoxOff, kBoxFull, kBoxLight };
std::atomic<int> gBoxWant{kBoxOff};
bool gWatch;             // the property is not 0
sem_t gBoxWake;
// What the system did to the game thread in a frame: a long frame with little CPU time waited; major faults: pages read from storage; taken: another thread got its core
struct SFrameUse {
    uint32_t number;
    float cpu;
    uint32_t faults, minor, taken;
};
SFrameUse gUse[32];  // the last frames, on the game thread only
void FrameUse(uint32_t number) {
    static uint64_t cpu;
    static rusage before;
    timespec ts;
    rusage now;
    clock_gettime(CLOCK_THREAD_CPUTIME_ID, &ts);
    getrusage(RUSAGE_THREAD, &now);
    const uint64_t t = ts.tv_sec * 1000000000ull + ts.tv_nsec;
    gUse[number % 32] = {number, (float)((t - cpu) * 1e-6), (uint32_t)(now.ru_majflt - before.ru_majflt), (uint32_t)(now.ru_minflt - before.ru_minflt), (uint32_t)(now.ru_nivcsw - before.ru_nivcsw)};
    cpu = t, before = now;
}
struct SBoxJob {
    SSpike spike;
    double at;     // s since the start of the process
    int file;      // -1: only the line for the log
    float cpu;     // of the game thread in the longest frame, and what else FrameUse has; < 0: not known
    uint32_t faults, minor, taken;
};
SBoxJob gJobs[32];  // from the game thread to the thread of the box, which does all that may block
std::atomic<uint32_t> gJobHead, gJobTail;
std::atomic<bool> gDumping;
int gGameTid;

struct SSpikeCount {
    uint32_t n[kSpikeClasses], paces;
    float worst, extra;
    double worstat;
    uint64_t frames;
    double ms;
};
std::mutex gCountLock;
SSpikeCount gCount[2];                       // since the start, since the last query
uint32_t gQueried[4];                        // intervals, pictures, swing and beat frames at the last query
std::atomic<uint32_t> gIntervals, gPictures;  // display intervals passed, new pictures in them
std::atomic<uint32_t> gRow[2];               // longest row of intervals without a new picture
std::atomic<float> gPeriod;
CSpikeWatch gSpikeWatch;
const uint64_t gProcessStart = Ticks();

const char *const kSpikeText[] = {"micro", "one display interval lost", "several display intervals lost", "new pace"};

void BoxStart() {  // on the game thread
    SRing *mine = Ring();
    if (mine->size < kGameRing)  // it writes 130,000 to 240,000 events a second, 3 times as many as a thread of the tasks
        if (SEvent *more = NewEvents(kGameRing)) {
            std::lock_guard<std::mutex> l(gLock);
            if (mine->ev)
                munmap(mine->ev, mine->size * sizeof(SEvent));
            mine->ev = more, mine->size = kGameRing;
        }
    {
        std::lock_guard<std::mutex> l(gLock);
        for (SRing *r : gRings)
            r->tail.store(r->head.load());
    }
    gLight = gBoxWant == kBoxLight;
    __atomic_store_n(&gBox, true, __ATOMIC_RELEASE);
    __atomic_store_n(&gProf, ++gRun, __ATOMIC_RELEASE);
}
void BoxWrite(const SBoxJob &job) {  // no recording runs or starts while gDumping is set, so the file functions of the recorder are free
    const std::string path = std::string(DataRoot()) + "/spike" + std::to_string(job.file) + ".leqprof";
    gFile = open(path.c_str(), O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, 0660);
    if (gFile < 0) {
        Log("profiler: cannot write %s", path.c_str());
        return;
    }
    SEvent *copy = NewEvents(kGameRing);
    if (!copy) {
        close(gFile);
        gFile = -1;
        return;
    }
    gBytes = 0;
    gFull = false;
    std::vector<SRing *> rings;
    {
        std::lock_guard<std::mutex> l(gLock);
        rings = gRings;
    }
    // The busiest thread keeps the shortest time: the file begins with the first whole frame in the ring of the game thread
    std::stable_partition(rings.begin(), rings.end(), [](SRing *r) { return r->tid == gGameTid; });
    Write("LEQPROF1", 8);
    ClockChunk();
    uint64_t begin = 0;
    std::string threads;
    for (SRing *r : rings) {
        uint32_t count = 0;
        const uint32_t tail = r->tail.load(), first = r->ev ? CopyRing(r->ev, r->size, r->head, tail, copy, count) : 0;
        SEvent *e = copy + first, *end = copy + count;
        if (!begin) {
            while (e < end && (e->when & 0xff) != kFrame)
                ++e;
            if (e == end)
                break;
            begin = e->when >> 8;
            Chunk('I', 0, "version=1\nbox=1\nstart=" + std::to_string(begin) + "\nspike_frame=" + std::to_string(job.spike.number) + (gLight ? "\nlight=1\n" : "\n"));
        } else
            e = std::lower_bound(e, end, begin, [](const SEvent &x, uint64_t t) { return x.when >> 8 < t; });
        if (e < end) {
            const uint32_t head[4] = {'E', (uint32_t)r->tid, (uint32_t)((end - e) * sizeof(SEvent)), 0x4b4e4843};
            Write(head, 16);
            Write(e, (end - e) * sizeof(SEvent));
        }
    }
    munmap(copy, kGameRing * sizeof(SEvent));
    std::string data;
    for (uint32_t i = 0; i < kNames; ++i)
        if (const char *text = gNames[i].text.load(std::memory_order_acquire)) {
            Put(data, i + 1);
            Put(data, (uint32_t)strlen(text));
            data += text;
        }
    Chunk('N', 0, data);
    for (SRing *r : rings) {
        data.assign(r->name, 16);
        Put(data, 0u);
        Chunk('T', r->tid, data);
    }
    Chunk('I', 0, "stop=" + std::to_string(Ticks()) + "\n");
    close(gFile);
    gFile = -1;
    Log("spike: %s, %llu KB%s", path.c_str(), (unsigned long long)gBytes >> 10, gFull ? ", NOT COMPLETE: no space" : "");
}
void *BoxThread(void *) {
    pthread_setname_np(pthread_self(), "leq spikes");
    setpriority(PRIO_PROCESS, gettid(), 10);
    for (uint32_t lines = 0;;) {
        while (sem_wait(&gBoxWake)) {
        }
        const uint32_t t = gJobTail.load(std::memory_order_relaxed);
        const SBoxJob job = gJobs[t % 32];
        gJobTail.store(t + 1, std::memory_order_release);
        if (job.file >= 0) {
            BoxWrite(job);
            gDumping = false;
            continue;
        }
        if (++lines > 1000)  // the counters go on
            continue;
        const SSpike &s = job.spike;
        char load[64] = "no level load", scripts[64] = "", use[128] = "";
        if (s.load >= 0)
            snprintf(load, sizeof(load), "level load running, %.1f ms of it here", s.load);
        if (s.scripts > 1.5f * s.usualscripts + 100)
            snprintf(scripts, sizeof(scripts), ", %u script calls instead of %u", s.scripts, s.usualscripts);
        if (job.cpu >= 0)
            snprintf(use, sizeof(use), ", game thread ran %.1f ms, %u pages read, %u new, core lost %u times", job.cpu, job.faults, job.minor, job.taken);
        if (s.type == kNewPace)
            Log("spike: none, the frames take longer from here on: %.1f ms before, frame %u at %.2f s, %s", s.usual, s.number, job.at, load);
        else
            Log("spike: %.1f ms (+%.1f), %s, frame %u at %.2f s, %u long frames with %.1f ms extra, %s%s%s", s.ms, s.worst, kSpikeText[s.type], s.number, job.at, s.frames, s.extra, load, scripts, use);
    }
    return nullptr;
}
void BoxJob(const SSpike &spike, double at, int file) {
    const uint32_t h = gJobHead.load(std::memory_order_relaxed);
    if (h - gJobTail.load(std::memory_order_acquire) >= 32) {
        if (file >= 0)
            gDumping = false;
        return;
    }
    const SFrameUse &u = gUse[spike.number % 32];
    gJobs[h % 32] = {spike, at, file, u.number == spike.number ? u.cpu : -1, u.faults, u.minor, u.taken};
    gJobHead.store(h + 1, std::memory_order_release);
    sem_post(&gBoxWake);
}
// At the top of the loop, on the game thread. skip: the frame contained the start or the end of a recording
void WatchFrame(uint64_t t, uint32_t frame, bool skip, uint32_t scripts) {
    static uint64_t last;
    static float kept[kBoxFiles];
    static int after = 0, file = -1;
    static double written = -1e9, spikeat;
    static SSpike waiting;
    const float load = gProfLoad ? (float)(gProfLoad * 1e3 / TickRate()) : -1;
    gProfLoad = 0;
    const float ms = last ? (float)((t - last) * 1e3 / TickRate()) : 0;
    last = t;
    if (Box())
        StacksStart();
    timespec clock;
    clock_gettime(CLOCK_MONOTONIC, &clock);
    StacksFrame(frame, clock.tv_sec * 1000000000ull + clock.tv_nsec, Box() ? gSpikeWatch.Usual() : 0);
    if (gSpikeSkip.load(std::memory_order_relaxed) > 0)
        --gSpikeSkip, skip = true;
    if (!ms || skip)
        return;
    gGameTid = gettid();
    FrameUse(frame - 1);
    const double at = (double)(t - gProcessStart) / TickRate();
    SSpike s;
    bool spike;
    {
        std::lock_guard<std::mutex> l(gCountLock);
        spike = gSpikeWatch.Frame(frame - 1, ms, gIntervals.load(std::memory_order_relaxed), gPictures.load(std::memory_order_relaxed), gPeriod.load(std::memory_order_relaxed), load, scripts, s);
        for (SSpikeCount &c : gCount) {
            ++c.frames;
            c.ms += ms;
            if (!spike)
                continue;
            if (s.type == kNewPace) {
                ++c.paces;
                continue;
            }
            ++c.n[s.type];
            c.extra += s.extra;
            if (s.worst > c.worst)
                c.worst = s.worst, c.worstat = at;
        }
    }
    if (after && !--after) {
        if (Box() && !gDumping) {
            gDumping = true;
            kept[file] = waiting.worst;
            written = at;
            BoxJob(waiting, spikeat, file);
        }
    }
    if (!spike)
        return;
    BoxJob(s, at, -1);
    const double pause = file >= 0 && s.worst > 2 * kept[file] ? kBoxPause / 6 : kBoxPause;  // a far larger one than the last must not be lost
    if (after || !Box() || gDumping || s.type == kNewPace || at - written < pause)
        return;
    // Free files first, half of them not for micro spikes; then the file with the smallest spike, for one that is clearly larger
    file = (int)(std::min_element(kept, kept + kBoxFiles) - kept);
    const int used = kBoxFiles - (int)std::count(kept, kept + kBoxFiles, 0.f);
    if (s.type == kSpikeMicro ? used >= kBoxFiles / 2 : kept[file] * 1.5f > s.worst)
        return;
    waiting = s, spikeat = at, after = kBoxAfter;
}
std::string CountText(const SSpikeCount &c, uint32_t intervals, uint32_t pictures, uint32_t row, uint32_t swing, uint32_t beat) {
    char text[400];
    snprintf(text, sizeof(text), "%.1f s, %llu frames, %u spikes (%u several intervals, %u one, %u micro), worst +%.1f ms at %.1f s, %.0f ms extra; %u of %u display intervals without a new picture, longest row %u; %u frames in turn, %u beat, %u times slower",
             c.ms / 1e3, (unsigned long long)c.frames, c.n[0] + c.n[1] + c.n[2], c.n[kSpikeSeveral], c.n[kSpikeOne], c.n[kSpikeMicro], c.worst, c.worstat, c.extra, intervals - std::min(intervals, pictures), intervals, row, swing, beat, c.paces);
    return text;
}
}  // namespace

CProfLoad::CProfLoad() : begin(Ticks()) {}
CProfLoad::~CProfLoad() { gProfLoad += std::max<uint64_t>(1, Ticks() - begin); }
bool ProfRecords() { return Records(); }
void SpikeSkip() { gSpikeSkip = 3; }

std::string SpikeState() {  // for "state"; does not count as a query
    std::lock_guard<std::mutex> l(gCountLock);
    const SSpikeCount &c = gCount[0];
    char text[220];
    rusage all;
    getrusage(RUSAGE_SELF, &all);
    const SSpinStats spin = SpinStats();
    snprintf(text, sizeof(text), " lock waits %llu %.1f ms storage reads %ld spikes %u worst +%.1f ms missed %u", spin.sleeps, spin.ns * 1e-6, all.ru_majflt, c.n[0] + c.n[1] + c.n[2], c.worst, gIntervals - std::min(gIntervals.load(), gPictures.load()));
    return text;
}
std::string SpikeCommand(const std::string &line) {
    char verb[16] = "", what[16] = "";
    sscanf(line.c_str(), "%*s %15s %15s", verb, what);
    if (!strcmp(verb, "box")) {
        if (!gWatch)
            return "error the property debug.leq.spikes is 0";
        gBoxWant = !strcmp(what, "off") ? kBoxOff : !strcmp(what, "light") ? kBoxLight : kBoxFull;
        return "ok with the next frame";
    }
    if (!strcmp(verb, "cost")) {  // what a zone costs on this processor, on this thread
        if (!Box())
            return "error the box is off, or a recording runs";
        const unsigned name = ProfName("wait: cost of a zone");  // "wait": also recorded in the light box
        const int kLoops = 50000;
        const uint64_t a = Ticks();
        for (int i = 0; i < kLoops; ++i)
            ProfEnd(ProfBegin(name));
        const double ns = (Ticks() - a) * 1e9 / TickRate() / (2 * kLoops);
        uint64_t events[2] = {};
        for (uint64_t &e : events) {
            if (&e != events)
                usleep(1000000);
            std::lock_guard<std::mutex> l(gLock);
            for (SRing *r : gRings)
                e += r->head.load();  // wraps after 4 billion events of a thread
        }
        char text[160];
        snprintf(text, sizeof(text), "ok %.1f ns an event, %llu events in the last second: %.2f ms a second over all threads", ns, (unsigned long long)(events[1] - events[0]), ns * (events[1] - events[0]) * 1e-6);
        return text;
    }
    if (verb[0])
        return "error spikes | spikes box full|light|off | spikes cost";
    if (!gWatch)
        return "ok off (property debug.leq.spikes is 0)";
    std::lock_guard<std::mutex> l(gCountLock);
    const uint32_t now[4] = {gIntervals, gPictures, gSpikeWatch.swingframes, gSpikeWatch.beatframes};
    const std::string out = "ok since the start: " + CountText(gCount[0], now[0], now[1], gRow[0], now[2], now[3]) + " | since the last query: " +
                            CountText(gCount[1], now[0] - gQueried[0], now[1] - gQueried[1], gRow[1].exchange(0), now[2] - gQueried[2], now[3] - gQueried[3]) + " | usual " + std::to_string(gSpikeWatch.Usual()).substr(0, 5) + " ms, box " +
                            (Records() ? "waits for the end of the recording" : !Box() ? "off" : gLight ? "light" : "full");
    gCount[1] = SSpikeCount();
    memcpy(gQueried, now, sizeof(now));
    return out;
}

// ---- interface

unsigned ProfName(const char *text) {
    if (!text)
        text = "?";
    uint64_t h = 0xcbf29ce484222325ull;
    for (const char *c = text; *c; ++c)
        h = (h ^ (uint8_t)*c) * 0x100000001b3ull;
    h |= !h;
    for (uint32_t i = (uint32_t)(h ^ h >> 32) & (kNames - 1), n = 0; n < kNames; i = (i + 1) & (kNames - 1), ++n) {
        uint64_t have = gNames[i].hash.load(std::memory_order_relaxed);
        if (!have && gNames[i].hash.compare_exchange_strong(have, h)) {
            gNames[i].wait = !strncmp(text, "wait", 4);
            gNames[i].text.store(strdup(text), std::memory_order_release);
            return i + 1;
        }
        if (have == h)
            return i + 1;
    }
    return 1;
}
unsigned ProfFunction(const void *f) {
    for (uint32_t i = (uint32_t)((uintptr_t)f >> 2) * 2654435761u >> 20, n = 0; n < 4096; i = (i + 1) & 4095, ++n) {
        const void *have = gFunctions[i].function.load(std::memory_order_relaxed);
        if (have == f)
            if (const uint32_t id = gFunctions[i].id.load(std::memory_order_acquire))
                return id;
        if (have && have != f)
            continue;
        Dl_info info = {};
        char text[300];
        if (dladdr(f, &info) && info.dli_sname && info.dli_saddr == f) {
            int status = 0;
            char *name = abi::__cxa_demangle(info.dli_sname, nullptr, nullptr, &status);
            const char *c = name ? name : info.dli_sname;
            for (const char *space : {"NRadEngine::", "NRadGame::"})
                if (!strncmp(c, space, strlen(space)))
                    c += strlen(space);
            snprintf(text, sizeof(text), "%.*s", (int)strcspn(c, "("), c);
            free(name);
        } else
            snprintf(text, sizeof(text), "function 0x%lx", (unsigned long)((uintptr_t)f - (uintptr_t)info.dli_fbase));
        const uint32_t id = ProfName(text);
        if (have == f || gFunctions[i].function.compare_exchange_strong(have, f))
            gFunctions[i].id.store(id, std::memory_order_release);
        return id;
    }
    return ProfName("function");
}
unsigned ProfBegin(unsigned name, unsigned arg) {
    const unsigned run = gProf;
    if (gLight && (!gNames[name - 1].text.load(std::memory_order_acquire) || !gNames[name - 1].wait))
        return 0;
    return run && Push(Ring(), Ticks(), kBegin, name, arg, kReserve) ? run : 0;
}
void ProfEnd(unsigned run, unsigned arg) {
    if (run && run == gProf)
        Push(Ring(), Ticks(), kEnd, arg, 0, 0);
}
void ProfCount(unsigned name, double value) {
    if (!gProf)
        return;
    const float v = (float)value;
    uint32_t b;
    memcpy(&b, &v, 4);
    Push(Ring(), Ticks(), kCount, name, b, kReserve);
}
void ProfMark(const char *text) {
    if (gProf)
        Push(Ring(), Ticks(), kMark, ProfName(text), 0, kReserve);
}
void ProfFiber(const void *fiber) {
    if (gProf)
        Push(Ring(), Ticks(), kFiber, (uint32_t)(uintptr_t)fiber, (uint32_t)((uintptr_t)fiber >> 32), 0);
}

void ProfGpuBegin(ID3D11DeviceContext *c, const char *name) {
    if (!gProf || gLight)
        return;
    SRing *r = Ring();
    const unsigned id = ProfName(name);
    if (r->marks < 32)
        r->markrun[r->marks] = ProfBegin(id);
    ++r->marks;
    if (Box())  // timestamps cost GPU time and a flush of the tiler: not in the box
        return;
    std::lock_guard<std::mutex> l(gGpuLock);
    if (!Usable(c))
        return;
    if (gGpuLost || !Stamp(id))
        ++gGpuLost;
    else
        ++gGpuDepth;
}
void ProfGpuEnd(ID3D11DeviceContext *c) {
    if (!gProf)
        return;
    SRing *r = Ring();
    if (!r->marks)  // begun before the recording
        return;
    if (!Box()) {
        std::lock_guard<std::mutex> l(gGpuLock);
        if (Usable(c)) {
            if (gGpuLost)
                --gGpuLost;
            else if (gGpuDepth) {
                --gGpuDepth;
                Stamp(0);
            }
        }
    }
    if (--r->marks < 32)
        ProfEnd(r->markrun[r->marks]);
}
void ProfGpuFrame(ID3D11DeviceContext *c) {
    if (!Records())
        return;
    std::lock_guard<std::mutex> l(gGpuLock);
    if (!Usable(c))
        return;
    SGpuFrame &f = gGpu[gGpuAt];
    if (f.state == SGpuFrame::kOpen) {
        for (; gGpuDepth; --gGpuDepth)
            Stamp(0);
        EndGpuFrame(f);
        f.clock = Ticks();
        f.state = SGpuFrame::kWaiting;
        gGpuAt = (gGpuAt + 1) % kGpuFrames;
    }
    gGpuDepth = 0;
    gGpuLost = 0;
    Collect();
    if (gGpu[gGpuAt].state == SGpuFrame::kWaiting)  // the GPU is that far behind: the next frame goes without, the CPU does not wait
        ++gGpuSkipped;
}

void ProfDisplay(int64_t displaytime, int64_t period) {
    static int64_t last;
    if (gProf && displaytime)
        Push(Ring(), Ticks(), kDisplay, (uint32_t)displaytime, (uint32_t)(displaytime >> 32), 0);
    if (displaytime && last && period > 0 && displaytime > last && displaytime - last >= period - period / 2) {
        const uint32_t steps = (uint32_t)((displaytime - last + period / 2) / period);
        if (Records())
            gLive.missed += steps - 1;
        if (steps < 500) {  // more: the headset was off
            gIntervals += steps, ++gPictures;
            for (std::atomic<uint32_t> &row : gRow)
                if (steps - 1 > row)
                    row = steps - 1;
        }
        gPeriod = period * 1e-6f;
    }
    last = displaytime;
}
void ProfDevice(ID3D11Device *d) { __atomic_store_n(&gDevice, d, __ATOMIC_RELEASE); }

void ProfFrame() {
    bool start = false, skip = false;
    double seconds = 0;
    bool light = false;
    std::string name;
    {
        std::lock_guard<std::mutex> l(gRequestLock);
        if (Records() && (gWantStop || (gStopTicks && Ticks() >= gStopTicks))) {
            Stop();
            skip = true;
        }
        gWantStop = false;
        if (gWantStart && gDone && !gDumping) {
            start = true, seconds = gWantSeconds, name = gWantName, light = gWantLight;
            gWantStart = false;
        }
    }
    static bool started;  // the start is in the frame that begins here
    skip |= started;
    started = start;
    if (start)
        Start(name, seconds, light);
    const int want = gBoxWant;
    if (Box() && (!want || gLight != (want == kBoxLight)) && !gDumping) {
        __atomic_store_n(&gProf, 0u, __ATOMIC_RELEASE);
        __atomic_store_n(&gBox, false, __ATOMIC_RELEASE);
    } else if (want && !gProf && gDone && !gDumping)
        BoxStart();
    const uint32_t frame = ++gFrameNumber;
    DrawFrame(frame);
    const uint64_t t = Ticks();
    if (gWatch)
        WatchFrame(t, frame, skip, (uint32_t)__atomic_load_n(&gProfSum[kProfScripts], __ATOMIC_RELAXED));
    if (!gProf)
        return;
    Push(Ring(), t, kFrame, frame, 0, 0);
    if (Records()) {
        if (gLive.last)
            gLive.cpu[gLive.frames++ % 512] = (float)((t - gLive.last) * 1e3 / TickRate());
        gLive.last = t;
    }
    static const char *const kSums[kProfSums] = {"draws", "dispatches", "script calls", "script instructions"};
    static unsigned ids[kProfSums];
    for (int i = 0; i < kProfSums; ++i) {
        if (!ids[i])
            ids[i] = ProfName(kSums[i]);
        ProfCount(ids[i], (double)__atomic_exchange_n(&gProfSum[i], 0, __ATOMIC_RELAXED));
    }
}
void ProfInit() {
    char prop[PROP_VALUE_MAX] = "";
    if (__system_property_get("debug.leq.spikes", prop) <= 0)
        if (const char *e = getenv("LEQ_SPIKES"))
            snprintf(prop, sizeof(prop), "%s", e);
    gWatch = strcmp(prop, "0") != 0;
    if (gWatch) {
        gBoxWant = !strcmp(prop, "light") ? kBoxLight : prop[0] && strcmp(prop, "count") ? kBoxFull : kBoxOff;
        sem_init(&gBoxWake, 0, 0);
        pthread_t t;
        if (pthread_create(&t, nullptr, BoxThread, nullptr))
            gWatch = false, gBoxWant = kBoxOff;
        else
            pthread_detach(t);
    }
    prop[0] = 0;
    if (__system_property_get("debug.leq.prof", prop) <= 0)
        if (const char *e = getenv("LEQ_PROF"))
            snprintf(prop, sizeof(prop), "%s", e);
    if (atof(prop) > 0)
        Start("boot", atof(prop), strstr(prop, "light") != nullptr);
}

std::string ProfCommand(const std::string &line) {
    char verb[16] = "", a[64] = "", b[64] = "", c[16] = "";
    sscanf(line.c_str(), "%*s %15s %63[A-Za-z0-9._-] %63[A-Za-z0-9._-] %15s", verb, a, b, c);
    if (!strcmp(b, "light"))
        strcpy(c, b), b[0] = 0;
    if (!strcmp(verb, "start")) {
        std::lock_guard<std::mutex> l(gRequestLock);
        if (Records() || gWantStart)
            return "error records already";
        char *end = a;
        const double seconds = strtod(a, &end);
        const bool number = end != a && !*end;
        gWantSeconds = number ? seconds : 0;
        gWantName = number ? b : a;
        gWantLight = !strcmp(c, "light");
        if (gWantName.empty())
            gWantName = "prof";
        gWantStart = true;
        return "ok starts with the next frame";
    }
    if (!strcmp(verb, "stop")) {
        if (!Records() && gDone)
            return gPath.empty() ? "error no recording" : "ok " + gPath;
        {
            std::lock_guard<std::mutex> l(gRequestLock);
            gWantStop = true;
        }
        for (int i = 0; i < 400 && (Records() || !gDone); ++i)
            usleep(10000);
        return gDone ? "ok " + gPath + " " + std::to_string(gBytes >> 10) + " KB, " + std::to_string(gEvents) + " events" : std::string("error the game loop does not run");
    }
    if (verb[0])
        return "error prof | prof start [seconds] [name] [light] | prof stop";
    auto part = [](const float *v, uint32_t n, const char *what) {
        n = std::min(n, 512u);
        if (!n)
            return std::string(" | ") + what + " none";
        std::vector<float> s(v, v + n);
        std::sort(s.begin(), s.end());
        char text[160];
        snprintf(text, sizeof(text), " | %s ms p50 %.2f p95 %.2f p99 %.2f max %.2f", what, s[n / 2], s[n * 95 / 100], s[n * 99 / 100], s[n - 1]);
        return std::string(text);
    };
    std::string out = Records() ? "ok on" : "ok off, last";
    out += " " + std::to_string(gLive.frames) + " frames" + part(gLive.cpu, gLive.frames, "frame") + part(gLive.gpu, gLive.gpuframes, "GPU span") + " | missed intervals " + std::to_string(gLive.missed) + " | " +
           std::to_string(gBytes >> 10) + " KB";
    return out;
}
}  // namespace NLeq

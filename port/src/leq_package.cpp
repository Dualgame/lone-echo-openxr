// See leq_package.h.
#include "leq_package.h"

#include "leq_platform.h"

#include <thread>
#include <sys/resource.h>
#include <pthread.h>
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <map>
#include <mutex>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/statvfs.h>
#include <sys/system_properties.h>
#include <time.h>
#include <unistd.h>

namespace NLeq {
namespace {
constexpr size_t kSmallest = 4 << 20, kChunk = 8 << 20;
constexpr uint64_t kSpare = 2ull << 30;  // storage that always stays free
std::mutex gLock;
std::map<void *, size_t> gMaps;
std::map<const void *, std::string> gExpected;

bool Enabled() {
    static const bool on = [] {
        char v[PROP_VALUE_MAX] = "";
        return __system_property_get("debug.leq.packages", v) <= 0 || atoi(v) != 0;
    }();
    return on;
}
// Android marks heap pointers in the highest byte; mmap refuses such an address
void *Plain(const void *memory) { return (void *)((uintptr_t)memory & 0x00ffffffffffffffull); }
double Seconds() {
    timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec + t.tv_nsec * 1e-9;
}
// folder/<type and name of the packed file>-<its size>-<its time>: a changed package never meets an old file
bool Name(const char *enginepath, std::string &folder, std::string &stem, std::string &file) {
    std::string native = enginepath;  // the engine writes paths as Windows does
    for (char &c : native)
        c = c == '\\' ? '/' : c;
    const char *packed = native.c_str();
    const char *root = getenv("DXVK_SHADER_CACHE_PATH");  // the private folder of the app
    struct stat st;
    if (!Enabled() || !root || stat(packed, &st))
        return false;
    const char *name = strrchr(packed, '/');
    name = name ? name + 1 : packed;
    uint64_t path = 0xcbf29ce484222325ull;
    for (const char *p = packed; *p; ++p)
        path = (path ^ (unsigned char)*p) * 0x100000001b3ull;
    char text[64];
    snprintf(text, sizeof(text), "-%08x-", (unsigned)(path ^ path >> 32));
    folder = std::string(root) + "/packages";
    stem = name + std::string(text);
    snprintf(text, sizeof(text), "%llx-%llx%09lx", (unsigned long long)st.st_size, (unsigned long long)st.st_mtim.tv_sec, (unsigned long)st.st_mtim.tv_nsec);
    file = folder + "/" + stem + text;
    return true;
}
void DeleteOlder(const std::string &folder, const std::string &stem) {
    if (DIR *dir = opendir(folder.c_str())) {
        while (const dirent *entry = readdir(dir))
            if (!strncmp(entry->d_name, stem.c_str(), stem.size()))
                unlink((folder + "/" + entry->d_name).c_str());
        closedir(dir);
    }
}
// Written in pieces that go to the storage at once: hundreds of MB of unwritten pages would take the memory this file is to save
bool Write(const std::string &folder, const std::string &file, const void *memory, size_t size) {
    struct statvfs space;
    if (statvfs(folder.c_str(), &space) || (uint64_t)space.f_bavail * space.f_frsize < size + kSpare)
        return false;
    const std::string half = file + ".new";
    const int f = open(half.c_str(), O_CREAT | O_TRUNC | O_RDWR | O_CLOEXEC, 0600);
    if (f < 0)
        return false;
    bool good = true;
    for (size_t at = 0; good && at < size;) {
        const ssize_t n = write(f, (const char *)memory + at, size - at < kChunk ? size - at : kChunk);
        good = n > 0;
        if (good) {
            sync_file_range(f, at, n, SYNC_FILE_RANGE_WRITE);
            if (at >= kChunk) {
                sync_file_range(f, at - kChunk, kChunk, SYNC_FILE_RANGE_WAIT_BEFORE | SYNC_FILE_RANGE_WRITE | SYNC_FILE_RANGE_WAIT_AFTER);
                posix_fadvise(f, at - kChunk, kChunk, POSIX_FADV_DONTNEED);
            }
            at += n;
        }
    }
    good = good && !fsync(f);
    if (good) {
        const void *map = mmap(nullptr, size, PROT_READ, MAP_PRIVATE, f, 0);
        good = map != MAP_FAILED && !memcmp(map, memory, size);
        if (map != MAP_FAILED)
            munmap(const_cast<void *>(map), size);
    }
    good = !close(f) && good && !rename(half.c_str(), file.c_str());
    if (!good)
        unlink(half.c_str());
    return good;
}
// Otherwise each page is read at its first use, in the middle of a frame: the task for the texture detail alone waited up to 40 ms for the storage.
// The pages are only cache: the system takes them back whenever it needs memory
void ReadAhead(const std::string &file, size_t size) {
    char off[PROP_VALUE_MAX] = "";
    if (__system_property_get("debug.leq.readahead", off) > 0 && off[0] == '0')
        return;
    size_t available = 0;
    if (FILE *m = fopen("/proc/meminfo", "r")) {
        char line[128];
        while (fgets(line, sizeof(line), m) && !sscanf(line, "MemAvailable: %zu", &available)) {
        }
        fclose(m);
    }
    if (available << 10 < size + (900u << 20))
        return;
    std::thread([file, size] {
        pthread_setname_np(pthread_self(), "leq readahead");
        setpriority(PRIO_PROCESS, gettid(), 10);
        const int f = open(file.c_str(), O_RDONLY | O_CLOEXEC);
        for (size_t at = 0; f >= 0 && at < size; at += 2 << 20)
            readahead(f, at, 2 << 20);
        if (f >= 0)
            close(f);
    }).detach();
}
// Whole pages come from the mapping, the piece of a page at the end is read: the bytes behind it belong to the allocator
bool Map(const std::string &file, void *memory, size_t size) {
    const size_t page = sysconf(_SC_PAGESIZE), whole = size & ~(page - 1);
    if ((uintptr_t)memory & (page - 1)) {
        Log("error package: memory %p is not aligned to a page", memory);
        return false;
    }
    const int f = open(file.c_str(), O_RDONLY | O_CLOEXEC);
    if (f < 0)
        return false;
    char cold[PROP_VALUE_MAX] = "";
    if (__system_property_get("debug.leq.cold", cold) > 0 && cold[0] == '1')  // test: as after a restart of the headset, nothing of the file is in memory
        posix_fadvise(f, 0, 0, POSIX_FADV_DONTNEED);
    const bool good = pread(f, (char *)memory + whole, size - whole, whole) == (ssize_t)(size - whole) &&
                      mmap(Plain(memory), whole, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_FIXED, f, 0) != MAP_FAILED;
    if (!good)
        Log("error package: map of %zu bytes at %p: %s", size, memory, strerror(errno));
    close(f);
    if (good) {
        std::lock_guard<std::mutex> lock(gLock);
        gMaps[Plain(memory)] = whole;
    }
    if (good)
        ReadAhead(file, whole);
    return good;
}
}  // namespace

size_t PackageReady(const char *packed) {
    std::string folder, stem, file;
    struct stat st;
    return Name(packed, folder, stem, file) && !stat(file.c_str(), &st) ? (size_t)st.st_size : 0;
}
bool PackageMap(const char *packed, void *memory, size_t size) {
    std::string folder, stem, file;
    return Name(packed, folder, stem, file) && Map(file, memory, size);
}
void PackageExpect(const void *request, const char *packed) {
    std::lock_guard<std::mutex> lock(gLock);
    gExpected[request] = packed;
}
void PackageKeep(const void *request, void *memory, size_t size) {
    std::string packed, folder, stem, file;
    {
        std::lock_guard<std::mutex> lock(gLock);
        const auto it = gExpected.find(request);
        if (it == gExpected.end())
            return;
        packed = it->second;
        gExpected.erase(it);
    }
    if (size < kSmallest || !memory || !Name(packed.c_str(), folder, stem, file))
        return;
    const double begin = Seconds();
    mkdir(folder.c_str(), 0700);
    DeleteOlder(folder, stem);
    const bool written = Write(folder, file, memory, size), mapped = written && Map(file, memory, size);
    Log("package %s: %zu MB %s, %.0f ms", stem.c_str(), size >> 20, mapped ? "written and mapped" : written ? "written, not mapped" : "stays in memory", (Seconds() - begin) * 1e3);
}
void PackageRelease(const void *memory) {
    std::lock_guard<std::mutex> lock(gLock);
    const auto it = gMaps.find(Plain(memory));
    if (it == gMaps.end())
        return;
    mmap(it->first, it->second, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED, -1, 0);
    gMaps.erase(it);
}
}  // namespace NLeq

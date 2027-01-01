// shaders GAME OUT - every shader of the game as SPIR-V in OUT/shaders.leqspv, the file that the Vulkan renderer reads (port/vk/leq_vk_shaderfile.h).
// It looks for the DXBC containers in the packages below GAME/_data, converts each one once, on eight threads, then reads every one back and compares.
// The packages are read, never written. Same input, same file.
#include <algorithm>
#include <atomic>
#include <map>
#include <mutex>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <thread>
#include <vector>
#include "../../port/vk/leq_vk_shaderfile.h"
#include "oodle.h"

static std::string gRoot;
namespace NLeq {
const char *DataRoot() { return gRoot.c_str(); }
void Log(const char *format, ...) {
    va_list a;
    va_start(a, format), vprintf(format, a), va_end(a), puts("");
}
}
using namespace NLeqVk;

static std::mutex gLock;
static std::map<std::string, std::vector<char>> gShaders;  // by the checksum in the container
static std::atomic<uint64_t> gRaw, gFound;
static std::atomic<int> gBad;

static const char *Mark(const char *p, const char *end) {
    for (; p + 4 <= end && (p = (const char *)memchr(p, 'D', end - p - 3)); ++p)
        if (!memcmp(p, "DXBC", 4))
            return p;
    return nullptr;
}

// Shaders may lie across two chunks: `buf` holds the rest of the last one
static void Scan(std::vector<char> &buf, bool end) {
    size_t at = 0, keep = buf.size() > 3 ? buf.size() - 3 : 0;
    while (at + 32 <= buf.size()) {
        const char *p = Mark(&buf[at], buf.data() + buf.size());
        if (!p)
            break;
        const size_t i = p - buf.data();
        uint32_t h[8];
        if (i + 32 > buf.size()) { keep = i; break; }
        memcpy(h, p, 32);
        if (h[5] != 1 || h[6] < 48 || h[6] > (4u << 20) || h[7] > 32) { at = i + 4; continue; }
        if (i + h[6] > buf.size() && !end) { keep = i; break; }
        if (i + h[6] > buf.size()) break;
        bool known = false;  // one of the six kinds of shader
        for (uint32_t c = 0; c < h[7]; ++c) {
            uint32_t o, version;
            memcpy(&o, p + 32 + c * 4, 4);
            if (o + 12 > h[6]) break;
            if (memcmp(p + o, "SHEX", 4) && memcmp(p + o, "SHDR", 4)) continue;
            memcpy(&version, p + o + 8, 4);
            known |= version >> 16 < 6;
        }
        if (known) {
            ++gFound;
            std::lock_guard<std::mutex> l(gLock);
            gShaders.emplace(std::string(p + 4, 16), std::vector<char>(p, p + h[6]));
        }
        at = i + h[6];
        keep = at > keep ? at : keep;
    }
    buf.erase(buf.begin(), buf.begin() + (keep < buf.size() ? keep : buf.size()));
}

static void File(const std::string &path) {
    FILE *f = fopen(path.c_str(), "rb");
    uint64_t h[3];
    std::vector<char> in, raw, buf;
    if (!f) { ++gBad; return; }
    _fseeki64(f, 0, SEEK_END);
    const uint64_t size = _ftelli64(f);
    rewind(f);
    const auto unpack = [&](size_t n) {
        raw.resize(n + 0x1000);
        if (Decompress(in.data(), in.size(), raw.data(), n, 0, 0, 0, 0, 0, 0) != (__int64)n)
            return false;
        buf.insert(buf.end(), raw.begin(), raw.begin() + n), gRaw += n, Scan(buf, false);
        return true;
    };
    if (fread(h, 8, 3, f) != 3 || h[0] != kMagic) {
        rewind(f);
        in.resize(4 << 20);
        for (size_t n; (n = fread(in.data(), 1, in.size(), f)) > 0; gRaw += n) buf.insert(buf.end(), in.begin(), in.begin() + n), Scan(buf, false);
    } else if (h[2] + 24 == size) {
        in.resize(h[2]);
        if (h[1] > (1ull << 30) || fread(in.data(), 1, in.size(), f) != in.size() || !unpack(h[1])) ++gBad;
    } else {
        for (uint64_t at = 0; at < h[1]; at += kChunk) {
            uint64_t c[2];
            if (fread(c, 8, 2, f) != 2 || c[0] != at || c[1] > 2 * kChunk) { ++gBad; break; }
            in.resize(c[1]);
            if (fread(in.data(), 1, in.size(), f) != in.size() || !unpack(h[1] - at < kChunk ? h[1] - at : kChunk)) { ++gBad; break; }
        }
    }
    Scan(buf, true);
    fclose(f);
}

static void Find(const std::string &dir, std::vector<std::string> &files) {
    WIN32_FIND_DATAA fd;
    HANDLE h = FindFirstFileA((dir + "\\*").c_str(), &fd);
    if (h == INVALID_HANDLE_VALUE)
        return;
    do {
        if (fd.cFileName[0] == '.')
            continue;
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
            Find(dir + "\\" + fd.cFileName, files);
        else
            files.push_back(dir + "\\" + fd.cFileName);
    } while (FindNextFileA(h, &fd));
    FindClose(h);
}

int main(int argc, char **argv) {
    if (argc < 3)
        return puts("shaders GAME OUT"), 2;
    const float kMetres[] = {0, 16};  // as on the PC, and the light grid of the Quest (cgcomputelighting.cpp)
    gRoot = argv[2];
    const std::string out = gRoot + "/shaders.leqspv";
    if (!LoadOodle(argv[1]))
        return printf("no oodle_11_win64.dll below %s\n", argv[1]), 2;
    std::vector<std::string> files;
    Find(std::string(argv[1]) + "\\_data", files);
    {
        std::atomic<size_t> next(0);
        std::vector<std::thread> pool;
        for (int t = 0; t < 4; ++t)
            pool.emplace_back([&] { for (size_t i; (i = next++) < files.size();) File(files[i]); });
        for (auto &t : pool) t.join();
    }
    printf("%zu files, %.1f GB unpacked, %llu shaders, %zu different, %d files unreadable\n", files.size(), gRaw / 1e9, (unsigned long long)gFound, gShaders.size(), (int)gBad);
    fflush(stdout);
    if (gBad || gShaders.empty())
        return 1;
    std::vector<const std::vector<char> *> list;
    for (auto &s : gShaders) list.push_back(&s.second);
    struct SRecord { std::string key; float metres; uint32_t many; std::vector<uint8_t> data; };
    std::vector<std::vector<SRecord>> made(list.size());
    std::atomic<int> next(0), bad(0);
    std::vector<std::thread> threads;
    for (int t = 0; t < 8; ++t)
        threads.emplace_back([&] {
            for (int a; (a = next++) < (int)list.size();) {
                const std::vector<char> &d = *list[a];
                std::string error;
                std::vector<uint8_t> one;  // of the first round
                for (int many = 0; many < 2; ++many) {
                SShader s[2];
                std::vector<uint8_t> p[2];
                for (int m = 0; m < 2; ++m) {
                    if (d.size() < 32 || !Convert(d.data(), d.size(), kMetres[m], s[m], error, many != 0)) {
                        printf("FAIL shader %d: %s\n", a, error.c_str()), ++bad;
                        break;
                    }
                    PackShader(s[m], p[m]);
                }
                if (p[1].empty() || (many && p[0] == one))
                    break;
                one = p[0];
                const std::string key(d.data() + 4, 16);
                if (p[0] == p[1])
                    made[a].push_back({key, -1, (uint32_t)many, p[0]});
                else
                    made[a].push_back({key, kMetres[0], (uint32_t)many, p[0]}), made[a].push_back({key, kMetres[1], (uint32_t)many, p[1]});
                }
            }
        });
    for (auto &t : threads) t.join();
    std::map<std::pair<std::string, std::pair<uint32_t, float>>, std::vector<uint8_t>> all;
    size_t grid = 0, many = 0;
    for (auto &m : made)
        for (auto &r : m) {
            auto &to = all[{r.key, {r.many, r.metres}}];
            if (!to.empty() && to != r.data)
                return puts("two shaders with one checksum"), 1;
            to = r.data, grid += r.metres > 0, many += r.many;
        }
    SShaderFileHead h = {{'L', 'E', 'Q', 'S', 'P', 'I', 'R', 'V'}, kShaderFileVersion, (uint32_t)all.size()};
    size_t at = sizeof(h) + all.size() * sizeof(SShaderEntry);
    FILE *f = fopen(out.c_str(), "wb");
    if (!f)
        return printf("cannot write %s\n", out.c_str()), 1;
    fwrite(&h, sizeof(h), 1, f);
    for (auto &r : all) {
        SShaderEntry e;
        memcpy(e.key, r.first.first.data(), 16), e.metres = r.first.second.second, e.many = r.first.second.first, e.offset = (uint32_t)at, e.size = (uint32_t)r.second.size();
        fwrite(&e, sizeof(e), 1, f), at += r.second.size();
    }
    for (auto &r : all) fwrite(r.second.data(), 1, r.second.size(), f);
    if (fclose(f) || at >> 31)
        return puts("the file is not whole or too large"), 1;
    int wrong = 0, read = 0;
    for (int a = 0; a < (int)list.size(); ++a) {
        const std::vector<char> &d = *list[a];
        for (const SRecord &r : made[a]) {
            SShader s;
            std::string error;
            std::vector<uint8_t> p;
            ++read;
            if (FindShader(d.data(), d.size(), r.metres < 0 ? 16 : r.metres, s, error, r.many != 0)) PackShader(s, p);
            wrong += p != r.data;
        }
    }
    printf("%d shaders, %zu records (%zu read the light grid, %zu are for several samples), %.1f MB; %d read back, %d wrong, %d failed\n", (int)list.size(), all.size(), grid, many, at * 1e-6, read, wrong, bad.load());
    return wrong || bad;
}

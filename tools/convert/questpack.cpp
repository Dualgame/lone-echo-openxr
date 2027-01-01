// questpack - rewrites the packages of the PC game (Oodle 1.1) for the Quest build (LZ4). Runs on Windows; loads oodle_11_win64.dll of the game.
//
//   questpack <game dir> <output dir> [-j threads] [-list file]     game dir holds _data\ and bin\win7\oodle_11_win64.dll
//
// -list: a text file with paths relative to <game dir>, one per line (default: every file below _data\). Files that exist with the right size are kept.
// Format of the packed bytes: port/src/leq_oodle.cpp. A chunk that does not shrink is stored raw, with packed size = raw size.
#include <windows.h>
#include <atomic>
#include <mutex>
#include <stdint.h>
#include <stdio.h>
#include <string>
#include <thread>
#include <vector>
#include "../../src/externals/lz4/lz4.h"
#include "oodle.h"

static const size_t kQuantum = 0x20000;
static std::mutex gLock;
static std::atomic<uint64_t> gIn, gOut, gRaw;
static std::atomic<int> gDone, gFailed, gSkipped;

static bool ReadAll(const std::string &path, std::vector<char> &data) {
    FILE *f = fopen(path.c_str(), "rb");
    if (!f)
        return false;
    _fseeki64(f, 0, SEEK_END);
    data.resize((size_t)_ftelli64(f));
    _fseeki64(f, 0, SEEK_SET);
    const bool ok = data.empty() || fread(data.data(), 1, data.size(), f) == data.size();
    fclose(f);
    return ok;
}
static bool WriteAll(const std::string &path, const std::vector<char> &data) {
    for (size_t i = path.find('\\', 3); i != std::string::npos; i = path.find('\\', i + 1))
        CreateDirectoryA(path.substr(0, i).c_str(), 0);
    const std::string temp = path + ".part";
    FILE *f = fopen(temp.c_str(), "wb");
    if (!f)
        return false;
    bool ok = data.empty() || fwrite(data.data(), 1, data.size(), f) == data.size();
    ok = fclose(f) == 0 && ok;
    return ok && MoveFileExA(temp.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING);
}
static void Put64(std::vector<char> &out, uint64_t v) { out.insert(out.end(), (char *)&v, (char *)&v + 8); }

static void Pack(const char *raw, size_t size, std::vector<char> &out) {
    std::vector<char> packed;
    for (size_t at = 0; at < size; at += kQuantum) {
        const size_t n = size - at < kQuantum ? size - at : kQuantum;
        const size_t head = packed.size();
        packed.resize(head + 4 + LZ4_compressBound((int)n));
        uint32_t c = (uint32_t)LZ4_compress_default(raw + at, &packed[head + 4], (int)n, LZ4_compressBound((int)n));
        if (!c || c + 4 >= n) {
            memcpy(&packed[head + 4], raw + at, n);
            packed.resize(head + 4 + n);
            c = (uint32_t)n | 0x80000000u;
        } else
            packed.resize(head + 4 + c);
        memcpy(&packed[head], &c, 4);
    }
    if (packed.size() >= size)
        packed.assign(raw, raw + size);
    out.insert(out.end(), packed.begin(), packed.end());
}

// Returns an error text, empty when it went well
static std::string Convert(const std::vector<char> &in, std::vector<char> &out) {
    const uint64_t *h = (const uint64_t *)in.data();
    if (in.size() < 24 || h[0] != kMagic) {
        out = in;
        return "";
    }
    const uint64_t rawsize = h[1];
    out.assign(in.begin(), in.begin() + 24);
    std::vector<char> raw(kChunk + 0x1000);
    if (h[2] + 24 == in.size()) {  // one block, no chunk headers
        raw.resize((size_t)rawsize + 0x1000);
        if (Decompress(&in[24], h[2], raw.data(), rawsize, 0, 0, 0, 0, 0, 0) != (__int64)rawsize)
            return "Oodle failed on the block";
        Pack(raw.data(), (size_t)rawsize, out);
        ((uint64_t *)out.data())[2] = out.size() - 24;
        gRaw += rawsize;
        return "";
    }
    if (h[2] != in.size())
        return "unknown container";
    size_t pos = 24;
    for (uint64_t at = 0; at < rawsize; at += kChunk) {
        if (pos + 16 > in.size())
            return "truncated chunk list";
        uint64_t head[2];
        memcpy(head, &in[pos], 16);
        pos += 16;
        const size_t n = (size_t)(rawsize - at < kChunk ? rawsize - at : kChunk);
        if (head[0] != at || pos + head[1] > in.size())
            return "unexpected chunk header";
        if (Decompress(&in[pos], head[1], raw.data(), n, 0, 0, 0, 0, 0, 0) != (__int64)n)
            return "Oodle failed on a chunk";
        pos += (size_t)head[1];
        Put64(out, at);
        const size_t where = out.size();
        Put64(out, 0);
        Pack(raw.data(), n, out);
        const uint64_t packed = out.size() - where - 8;
        memcpy(&out[where], &packed, 8);
    }
    if (pos != in.size())
        return "bytes left after the last chunk";
    ((uint64_t *)out.data())[2] = out.size();
    gRaw += rawsize;
    return "";
}

static void Find(const std::string &root, const std::string &dir, std::vector<std::string> &files) {
    WIN32_FIND_DATAA fd;
    HANDLE h = FindFirstFileA((root + "\\" + dir + "\\*").c_str(), &fd);
    if (h == INVALID_HANDLE_VALUE)
        return;
    do {
        const std::string name = fd.cFileName;
        if (name == "." || name == "..")
            continue;
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
            Find(root, dir + "\\" + name, files);
        else
            files.push_back(dir + "\\" + name);
    } while (FindNextFileA(h, &fd));
    FindClose(h);
}

int main(int argc, char **argv) {
    if (argc < 3)
        return puts("questpack <game dir> <output dir> [-j threads] [-list file]"), 2;
    const std::string root = argv[1], dst = argv[2];
    int threads = 6;
    std::vector<std::string> files;
    for (int i = 3; i + 1 < argc; i += 2) {
        if (!strcmp(argv[i], "-j"))
            threads = atoi(argv[i + 1]);
        else if (!strcmp(argv[i], "-list")) {
            char line[1024];
            FILE *f = fopen(argv[i + 1], "r");
            while (f && fgets(line, sizeof(line), f)) {
                line[strcspn(line, "\r\n")] = 0;
                for (char *c = line; *c; ++c)
                    if (*c == '/')
                        *c = '\\';
                if (*line)
                    files.push_back(line);
            }
        }
    }
    if (files.empty())
        Find(root, "_data", files);
    if (!LoadOodle(root))
        return printf("no oodle_11_win64.dll below %s\n", root.c_str()), 2;
    std::atomic<size_t> next(0);
    std::vector<std::thread> pool;
    for (int t = 0; t < threads; ++t)
        pool.emplace_back([&] {
            std::vector<char> in, out;
            for (size_t i; (i = next++) < files.size();) {
                const std::string path = dst + "\\" + files[i];
                if (GetFileAttributesA(path.c_str()) != INVALID_FILE_ATTRIBUTES) {
                    ++gSkipped;
                    continue;
                }
                std::string error = ReadAll(root + "\\" + files[i], in) ? Convert(in, out) : "cannot read";
                if (error.empty() && !WriteAll(path, out))
                    error = "cannot write";
                std::lock_guard<std::mutex> lock(gLock);
                if (!error.empty()) {
                    ++gFailed;
                    printf("FAILED %s: %s\n", files[i].c_str(), error.c_str());
                } else {
                    gIn += in.size();
                    gOut += out.size();
                    if (++gDone % 200 == 0)
                        printf("%d of %d files, %.2f GB -> %.2f GB\n", (int)gDone, (int)files.size(), gIn / 1e9, gOut / 1e9), fflush(stdout);
                }
            }
        });
    for (auto &t : pool)
        t.join();
    printf("done: %d converted, %d were there, %d failed; %.3f GB -> %.3f GB (raw %.3f GB)\n", (int)gDone, (int)gSkipped, (int)gFailed, gIn / 1e9, gOut / 1e9, gRaw / 1e9);
    return gFailed ? 1 : 0;
}

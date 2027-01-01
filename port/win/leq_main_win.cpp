// What port/src/leq_main.cpp, leq_prof.cpp, leq_draws.cpp and leq_warp.cpp give on Android, for the PC exe: the log, the data folder, and empty bodies for the tools that only the Quest has so far.
#include <windows.h>
#include <atomic>
#include <mutex>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <string>
#include "../../src/engine/libs/gs/leq_backend.h"
#include "leq_draws.h"
#include "leq_os.h"
#include "leq_platform.h"
#include "leq_prof.h"
#include "leq_test.h"
#include "leq_warp.h"

namespace NLeq {
const char *DataRoot() {  // <root>\bin\win7\loneecho.exe
    static const std::string root = [] {
        char path[MAX_PATH] = "";
        GetModuleFileNameA(nullptr, path, MAX_PATH);
        std::string p = path;
        for (char &c : p) c = c == '\\' ? '/' : c;
        for (int i = 0; i < 3; ++i) p = p.substr(0, p.rfind('/'));
        return p;
    }();
    return root.c_str();
}
void Log(const char *format, ...) {  // <root>/leq.log, new for each start
    static std::mutex lock;
    static FILE *const file = fopen((std::string(DataRoot()) + "/leq.log").c_str(), "w");
    std::lock_guard<std::mutex> l(lock);
    if (!file)
        return;
    const int64_t t = MonotonicNow();
    fprintf(file, "%5lld.%03lld %5d ", t / 1000000000, t / 1000000 % 1000, ThreadId());
    va_list a;
    va_start(a, format);
    vfprintf(file, format, a);
    va_end(a);
    fputc('\n', file);
    fflush(file);
}

bool ChooseVulkan(bool setting) {
    const char *line = GetCommandLineA();
    bool vulkan = strstr(line, "-vulkan") || (setting && !strstr(line, "-d3d11"));
    const char *why = "";
    if (vulkan && !LoadLibraryA("vulkan-1.dll"))
        vulkan = false, why = ": this PC has no Vulkan driver";
    else if (vulkan && GetFileAttributesA((std::string(DataRoot()) + "/shaders.leqspv").c_str()) == INVALID_FILE_ATTRIBUTES)
        vulkan = false, why = ": shaders.leqspv is missing";
    Log("renderer: %s%s", vulkan ? "Vulkan" : "Direct3D 11", why);
    return vulkan;
}

unsigned gProf;
uint64_t gProfSum[kProfSums];
unsigned ProfName(const char *) { return 1; }
unsigned ProfBegin(unsigned, unsigned) { return 0; }
void ProfEnd(unsigned, unsigned) {}
void ProfCount(unsigned, double) {}
void ProfMark(const char *) {}
bool ProfRecords() { return false; }
void ProfGpuBegin(ID3D11DeviceContext *, const char *) {}
void ProfGpuEnd(ID3D11DeviceContext *) {}
void ProfDevice(ID3D11Device *) {}
void ProfGpuFrame(ID3D11DeviceContext *) {}
void ProfDisplay(int64_t, int64_t) {}
void SpikeSkip() {}
std::string SpikeState() { return ""; }
std::string SpikeCommand(const std::string &) { return "error only on the Quest"; }
std::string ProfCommand(const std::string &) { return "error only on the Quest"; }
std::string DrawCommand(const std::string &) { return "error only on the Quest"; }
void DrawCollect() {}

int WarpMode() { return 0; }
void WarpInterval(double) {}
}  // namespace NLeq

// The link points the functions that have no source here (config/link.json, "no_source"). Only code that the linker drops calls them, so the linker drops this one, too; tools/build.py checks it.
extern "C" void LeqNoSource() {
    NLeq::Log("a function without source was called");
    __fastfail(1);
}

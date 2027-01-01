#include <windows.h>
#include <psapi.h>
#include <stdlib.h>
#include <intrin.h>
extern "C" const GUID FOLDERID_LocalAppData;
extern "C" HRESULT __stdcall SHGetKnownFolderPath(const GUID &rfid, DWORD flags, HANDLE token, PWSTR *path);
#include "os/csysstring.h"
#include "resource/cresource.h"
#include "resource/cresourceinstance.h"
#include "runtime/cpassthroughresource.h"
#include "animation/cskeletonresource.h"
#include "gs/cgtexturestreamingresource.h"
#include "gs/cgstandaloneshader.h"
#include "gs/cgfseffectsresource.h"
#include "gs/cgmeshlistresource.h"
#include "gs/cgvisibilityresource.h"
#include "engine/libs/containers/cstring.h"
#include "engine/libs/simd/intrin_x86.h"
#include "engine/libs/presence/cpresencefactory.h"
#include "engine/libs/essentials/ccomputesizestream.h"
#include "engine/libs/io/serializers.h"
#include "animation/canimsetresource.h"
#include "runtime/cquantizerresource.h"
#include "archive/carchiveresource.h"
#include "io/cfilesp.h"
#include "containers/cfixedstring.h"
#include "essentials/cmemory.h"
#include "os/csysinfo.h"
#include "essentials/cmemorycontext.h"
namespace NRadEngine {

static CFixedStringT<128> adaptername;
static CFixedStringT<128> driverversion;
static unsigned __int64 gpumemory;
static EGPUType gputype;
static double gputeraflops;

void CSysInfo::GetLocalAppDataDirectory(CFixedStringT<512> &path) {
    wchar_t *out = 0;
    SHGetKnownFolderPath(FOLDERID_LocalAppData, 0, 0, &out);
    WideCharToMultiByte(CP_UTF8, 0, out, -1, path.data, 512, 0, 0);
    CoTaskMemFree(out);
}

void CSysInfo::GetEnvironment(const char *varname, CFixedStringT<512> &result) {
    CFixedStringT<2048> env;
    GetEnvironmentVariableA(varname, env.data, 2048);
    result = env.data;
}

void CSysInfo::GetHostIP(CFixedStringT<64> &ip) { ip = "127.0.0.1"; }

void CSysInfo::FindProjectDirFromExeDir(const CFixedStringT<512> &exedir, CFixedStringT<512> &outpath) {
    CFixedStringT<512> app_path = exedir;
    CFixedStringT<512> current_dir;
    do {
        current_dir = CFileSp::PathFileBase(app_path);
        app_path = CFileSp::PathFilePath(app_path);
    } while (current_dir != "" && !current_dir.EndsWith("win7") && !current_dir.EndsWith("win10") &&
             !current_dir.EndsWith("tools") && !current_dir.EndsWith("win32"));
    if (current_dir != "")
        outpath = CFileSp::PathFilePath(app_path);
    else {
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "ERROR: Unable to find the project root dir!!!"); } while (0);
        outpath = ".";
    }
}

unsigned __int64 CSysInfo::GetNumberOfProcessors() {
    SYSTEM_INFO info;
    GetSystemInfo(&info);
    return info.dwNumberOfProcessors;
}

unsigned __int64 CSysInfo::GetNumPhysicalProcessors() {
    unsigned char buffer[4096] = {};
    unsigned RAD_LONG size = sizeof(buffer);
    int res = GetLogicalProcessorInformationEx(RelationProcessorCore, (PSYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX)buffer, &size);
    if (!res)
        return 1;
    unsigned __int64 numcores = 0;
    for (unsigned __int64 offset = 0; offset < size;) {
        const PSYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX info = (PSYSTEM_LOGICAL_PROCESSOR_INFORMATION_EX)(buffer + offset);
        if (!info->Size)
            break;
        offset += info->Size;
        ++numcores;
    }
    return numcores;
}

unsigned __int64 CSysInfo::GetProcessCommittedMemoryUsage() {
    PROCESS_MEMORY_COUNTERS_EX meminfo = {};
    GetProcessMemoryInfo(GetCurrentProcess(), (PROCESS_MEMORY_COUNTERS *)&meminfo, sizeof(meminfo));
    return meminfo.PrivateUsage;
}
unsigned __int64 CSysInfo::GetProcessPeakCommittedMemoryUsage() {
    PROCESS_MEMORY_COUNTERS_EX meminfo = {};
    GetProcessMemoryInfo(GetCurrentProcess(), (PROCESS_MEMORY_COUNTERS *)&meminfo, sizeof(meminfo));
    return meminfo.PeakPagefileUsage;
}
unsigned __int64 CSysInfo::GetProcessWorkingSetSize() {
    PROCESS_MEMORY_COUNTERS_EX meminfo = {};
    GetProcessMemoryInfo(GetCurrentProcess(), (PROCESS_MEMORY_COUNTERS *)&meminfo, sizeof(meminfo));
    return meminfo.WorkingSetSize;
}
unsigned __int64 CSysInfo::GetProcessPeakWorkingSetSize() {
    PROCESS_MEMORY_COUNTERS_EX meminfo = {};
    GetProcessMemoryInfo(GetCurrentProcess(), (PROCESS_MEMORY_COUNTERS *)&meminfo, sizeof(meminfo));
    return meminfo.PeakWorkingSetSize;
}

unsigned __int64 CSysInfo::GetSystemCommittedMemoryUsage() {
    PERFORMANCE_INFORMATION perfinfo = {};
    GetPerformanceInfo(&perfinfo, sizeof(perfinfo));
    return perfinfo.CommitTotal * perfinfo.PageSize;
}
unsigned __int64 CSysInfo::GetSystemMaxCommittedMemory() {
    PERFORMANCE_INFORMATION perfinfo = {};
    GetPerformanceInfo(&perfinfo, sizeof(perfinfo));
    return perfinfo.CommitLimit * perfinfo.PageSize;
}

unsigned __int64 CSysInfo::GetSystemPhysicalMemoryUsage() {
    MEMORYSTATUSEX memstatus = {};
    memstatus.dwLength = sizeof(memstatus);
    GlobalMemoryStatusEx(&memstatus);
    return (unsigned __int64)(memstatus.dwMemoryLoad * 0.01 * memstatus.ullTotalPhys);
}

void CSysInfo::GetProcessorInfo(CFixedStringT<64> &info) {
    int cpuinfo[4] = {-1};
    __cpuid(cpuinfo, 0x80000000);
    unsigned int nexids = cpuinfo[0];
    for (unsigned int i = 0x80000000; i <= nexids; ++i) {
        __cpuid(cpuinfo, i);
        if (i == 0x80000002)
            CMemory::Copy(info.data, cpuinfo, sizeof(cpuinfo));
        else if (i == 0x80000003)
            CMemory::Copy(info.data + 16, cpuinfo, sizeof(cpuinfo));
        else if (i == 0x80000004)
            CMemory::Copy(info.data + 32, cpuinfo, sizeof(cpuinfo));
    }
}

void CSysInfo::SetGPUType(EGPUType gputype_) { gputype = gputype_; }
EGPUType CSysInfo::GPUType() { return gputype; }
unsigned __int64 CSysInfo::PhysicalCPUMemory() {
    unsigned __int64 memoryinkb = 0;
    GetPhysicallyInstalledSystemMemory(&memoryinkb);
    return memoryinkb * 1024;
}
void CSysInfo::SetAdapterName(const CFixedStringT<128> &name) { adaptername = name; }
const char *CSysInfo::AdapterName() { return adaptername.data; }
void CSysInfo::SetDriverVersion(const CFixedStringT<128> &version) { driverversion = version; }
const char *CSysInfo::DriverVersion() { return driverversion.data; }
void CSysInfo::SetGPUMemory(unsigned __int64 gpumem) { gpumemory = gpumem; }
unsigned __int64 CSysInfo::GPUMemory() { return gpumemory; }
void CSysInfo::SetGPUTeraFlops(double flops) { gputeraflops = flops; }
double CSysInfo::GPUTeraFlops() { return gputeraflops; }

}

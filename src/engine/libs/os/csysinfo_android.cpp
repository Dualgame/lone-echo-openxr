// Android twin of csysinfo_win.cpp and csysinfo_win_xb1.cpp
#include "containers/cfixedstring.h"
#include "io/cfilesp.h"
#include "os/csysinfo.h"
#include "os/csysmodule.h"
#include "os/csystime.h"
#include "leq_platform.h"
#include <stdio.h>
#include <stdlib.h>
#include <sys/system_properties.h>
#include <unistd.h>

namespace NRadEngine {
static CFixedStringT<128> adaptername;
static CFixedStringT<128> driverversion;
static CFixedStringT<512> project_dir;
static unsigned __int64 gpumemory;
static EGPUType gputype;
static double gputeraflops;

// "<key>: <n> kB" of a /proc file, in bytes
static unsigned __int64 ProcValue(const char *file, const char *key) {
    FILE *f = ::fopen(file, "re");
    unsigned __int64 value = 0;
    char line[256];
    const size_t keylen = ::strlen(key);
    while (f && ::fgets(line, sizeof(line), f))
        if (!::strncmp(line, key, keylen) && line[keylen] == ':') {
            value = ::strtoull(line + keylen + 1, 0, 10) * 1024;
            break;
        }
    if (f)
        ::fclose(f);
    return value;
}

void CSysInfo::GetLocalAppDataDirectory(CFixedStringT<512> &path) {
    path = NLeq::DataRoot();
    path.ReplaceAll('/', '\\');
    path.Append("\\appdata");
}
void CSysInfo::GetEnvironment(const char *varname, CFixedStringT<512> &result) {
    const char *value = ::getenv(varname);
    result = value ? value : "";
}
void CSysInfo::GetHostIP(CFixedStringT<64> &ip) { ip = "127.0.0.1"; }
void CSysInfo::FindProjectDirFromExeDir(const CFixedStringT<512> &, CFixedStringT<512> &outpath) {
    outpath = NLeq::DataRoot();
    outpath.ReplaceAll('/', '\\');
}
unsigned __int64 CSysInfo::GetNumberOfProcessors() { return NLeq::GameCoreCount(); }
unsigned __int64 CSysInfo::GetNumPhysicalProcessors() { return NLeq::GameCoreCount(); }
unsigned __int64 CSysInfo::GetProcessCommittedMemoryUsage() { return ProcValue("/proc/self/status", "RssAnon"); }
unsigned __int64 CSysInfo::GetProcessPeakCommittedMemoryUsage() { return ProcValue("/proc/self/status", "VmHWM"); }
unsigned __int64 CSysInfo::GetProcessWorkingSetSize() { return ProcValue("/proc/self/status", "VmRSS"); }
unsigned __int64 CSysInfo::GetProcessPeakWorkingSetSize() { return ProcValue("/proc/self/status", "VmHWM"); }
unsigned __int64 CSysInfo::GetSystemCommittedMemoryUsage() { return ProcValue("/proc/meminfo", "Committed_AS"); }
unsigned __int64 CSysInfo::GetSystemMaxCommittedMemory() { return ProcValue("/proc/meminfo", "MemTotal"); }
unsigned __int64 CSysInfo::GetSystemPhysicalMemoryUsage() { return ProcValue("/proc/meminfo", "MemTotal") - ProcValue("/proc/meminfo", "MemAvailable"); }
unsigned __int64 CSysInfo::PhysicalCPUMemory() { return ProcValue("/proc/meminfo", "MemTotal"); }
void CSysInfo::GetProcessorInfo(CFixedStringT<64> &info) {
    char model[PROP_VALUE_MAX] = "";
    ::__system_property_get("ro.soc.model", model);
    info = model;
}
void CSysInfo::SetGPUType(EGPUType gputype_) { gputype = gputype_; }
EGPUType CSysInfo::GPUType() { return gputype; }
void CSysInfo::SetAdapterName(const CFixedStringT<128> &name) { adaptername = name; }
const char *CSysInfo::AdapterName() { return adaptername.data; }
void CSysInfo::SetDriverVersion(const CFixedStringT<128> &version) { driverversion = version; }
const char *CSysInfo::DriverVersion() { return driverversion.data; }
void CSysInfo::SetGPUMemory(unsigned __int64 gpumem) { gpumemory = gpumem; }
unsigned __int64 CSysInfo::GPUMemory() { return gpumemory; }
void CSysInfo::SetGPUTeraFlops(double flops) { gputeraflops = flops; }
double CSysInfo::GPUTeraFlops() { return gputeraflops; }

unsigned int CSysInfo::UID() { return (unsigned int)CSysTime::GetInstructionCounter(); }
void CSysInfo::GetExecutableFile(CFixedStringT<512> &path) { CSysModule::GetModuleFile(0, path); }
void CSysInfo::GetExecutableDirectory(CFixedStringT<512> &path) { CSysModule::GetModuleDirectory(0, path); }
void CSysInfo::SetProjectDirFrom(const CFixedStringT<512> &exedir) { FindProjectDirFromExeDir(exedir, project_dir); }
const char *CSysInfo::GetProjectDir() { return project_dir.data; }
}  // namespace NRadEngine

#include <windows.h>
#include <dbghelp.h>
#include "containers/cfixedstring.h"
#include "debug/logging/cdebugcrashreport.h"
#include "threading/cspinlock.h"
#include "engine/libs/essentials/cmemory.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/io/cfilesp.h"
#include "engine/libs/logging/cloggingdata.h"
#include "engine/libs/os/csysfile.h"
#include "engine/libs/os/csysinfo.h"
#include "engine/libs/os/csysos.h"
#include "engine/libs/os/csysstring.h"
#include "engine/libs/os/csystime.h"
#include <stdio.h>

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
}

class __declspec(dllimport) MiniDmpSender {
public:
    MiniDmpSender(const wchar_t *, const wchar_t *, const wchar_t *, const wchar_t *, unsigned RAD_LONG);
    virtual ~MiniDmpSender();
    bool setFlags(unsigned RAD_LONG);
    unsigned RAD_LONG getFlags() const;
    void sendAdditionalFile(const wchar_t *);
    void createReport(_EXCEPTION_POINTERS *);
private:
    void *impl;
};
extern "C" const int gBugSplatShowDialog;
extern "C" extern const int gBugSplatShowDialog_Default = 1;
#pragma comment(linker, "/alternatename:gBugSplatShowDialog=gBugSplatShowDialog_Default")

namespace NRadEngine {
extern const unsigned __int64 kEnableBugSplat;
static CFixedStringT<512> kDefaultDumpFilePath("\\\\airship\\Tools\\crashlogs\\");
static CFixedStringT<512> kDumpFilePath("");
static CFixedStringT<512> kGlobalDestAddress("");
static CFixedStringT<512> kGlobalDestName("");
static const char *kDumpFileName = "RAD_CRASHDUMP_%s.DMP";
static const char *kTempLogDir = "%s\\_temp\\crashes";
static const char *kFileTimeStamp = "%s_%s_%02d_%02d_%02d_%02d_%02d_%02d";
static const char *kEnvironmentVariables[] = {
    "USERNAME", "COMPUTERNAME", "RAD_MAYA_LOCATION", "RAD_PROJECT_DIR", "PROCESSOR_ARCHITECTURE",
    "PROCESSOR_ARCHITEW6432", "PROCESSOR_IDENTIFIER", "PROCESSOR_LEVEL", "PROCESSOR_REVISION"};
}

namespace NRadEngine {
void GetFileStamp(CFixedStringT<512> &stamp, CFixedStringT<512> filename, const CFixedStringT<512> &user)
{
    CSysTime::SSystemTime now;
    CSysTime::GetSystemTimeLtz(now);
    filename.Truncate(filename.Length() - 4);
    stamp.SPrintF(kFileTimeStamp, user.Ascii(), filename.Ascii(), now.year, now.month, now.day, now.hour, now.minute, now.second);
}

void GetDumpFilePath(CFixedStringT<512> &path, const CFixedStringT<512> &stamp)
{
    if (kEnableBugSplat && kDumpFilePath.Length() == 0)
        kDumpFilePath = "_temp/crashes";
    const unsigned int custom = kDumpFilePath.Length() != 0;
    CFixedStringT<512> dir;
    if (custom)
        dir.SPrintF("%s\\%s", CSysInfo::GetProjectDir(), kDumpFilePath.Ascii());
    else
        dir.SPrintF("%s", kDefaultDumpFilePath.Ascii());
    RAD_CHECK_NOBREAK(CSysFile::EnsureDirsExist(dir));
    CFixedStringT<512> name;
    name.SPrintF(kDumpFileName, stamp.Ascii());
    path.SPrintF("%s\\%s", dir.Ascii(), name.Ascii());
}
}

namespace NRadEngine {
void GetTempFilePath(CFixedStringT<512> &path, CFixedStringT<512> &projectdir, const CFixedStringT<512> &stamp)
{
    CFixedStringT<512> dir;
    dir.SPrintF(kTempLogDir, projectdir.Ascii());
    RAD_CHECK_NOBREAK(CSysFile::EnsureDirsExist(dir));
    path.SPrintF("%s\\%s.log", dir.Ascii(), stamp.Ascii());
}
}

namespace NRadEngine {
unsigned int WriteDumpFile(const CFixedStringT<512> &path, _EXCEPTION_POINTERS *exception) {
    void *file = CreateFileA(path.Ascii(), GENERIC_WRITE, FILE_SHARE_READ, nullptr, OPEN_ALWAYS,
                             FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE)
        return 0;

    _MINIDUMP_EXCEPTION_INFORMATION info;
    info.ThreadId = GetCurrentThreadId();
    info.ExceptionPointers = exception;
    info.ClientPointers = FALSE;

    if (!MiniDumpWriteDump(GetCurrentProcess(), GetCurrentProcessId(), file,
                          MiniDumpWithIndirectlyReferencedMemory, exception ? &info : nullptr, nullptr,
                          nullptr))
        return 0;

    CloseHandle(file);
    return 1;
}
}

namespace NRadEngine {
unsigned int WriteLogFile(const CFixedStringT<512> &path)
{
    void *file = CreateFileA(path.Ascii(), GENERIC_WRITE, FILE_SHARE_READ, nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE)
        return 0;
    CLoggingData *logging = CEnvData<CLoggingData, 0>::Instance();
    if (logging)
    {
        CFixedStringT<64> cpu;
        CSysInfo::GetProcessorInfo(cpu);
        unsigned __int64 memory = 0;
        GetPhysicallyInstalledSystemMemory(&memory);
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "=== System Info ==="); } while (0);
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "CPU: %s", cpu.Ascii()); } while (0);
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Num Physical Cores: %llu", CSysInfo::GetNumPhysicalProcessors()); } while (0);
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Num Logical Cores: %llu", CSysInfo::GetNumberOfProcessors()); } while (0);
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Memory: %llu GB", memory >> 20); } while (0);
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Process Committed Memory: %llu MB", CSysInfo::GetProcessCommittedMemoryUsage() >> 20); } while (0);
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Process Peak Committed Memory: %llu MB", CSysInfo::GetProcessPeakCommittedMemoryUsage() >> 20); } while (0);
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Process Working Set: %llu MB", CSysInfo::GetProcessWorkingSetSize() >> 20); } while (0);
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Process Peak Working Set: %llu MB", CSysInfo::GetProcessPeakWorkingSetSize() >> 20); } while (0);
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "System Committed Memory: %llu MB", CSysInfo::GetSystemCommittedMemoryUsage() >> 20); } while (0);
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "System Max Committed Memory: %llu MB", CSysInfo::GetSystemMaxCommittedMemory() >> 20); } while (0);
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "System Physical Memory Used: %llu MB", CSysInfo::GetSystemPhysicalMemoryUsage() >> 20); } while (0);
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Video Card: %s", CSysInfo::AdapterName()); } while (0);
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Driver Version: %s", CSysInfo::DriverVersion()); } while (0);
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Dedicated GPU Memory: %llu MB", CSysInfo::GPUMemory() >> 20); } while (0);
        CSimpleQueue<CFixedStringT<256> > &history = logging->History();
        CFixedStringT<256> line;
        while (history.Dequeue(line))
        {
            line += "\n";
            unsigned RAD_LONG written = 0;
            const unsigned int length = static_cast<unsigned int>(line.Length());
            if (!WriteFile(file, line.Ascii(), length, &written, nullptr))
                return 0;
        }
    }
    CloseHandle(file);
    return 1;
}
}

namespace NRadEngine {
unsigned int WriteTempLog(const CFixedStringT<512> &path, CFixedStringT<4096> &report)
{
    void *file = CreateFileA(path.Ascii(), GENERIC_WRITE, FILE_SHARE_READ, nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE)
        return 0;
    unsigned RAD_LONG written = 0;
    if (!WriteFile(file, report.Ascii(), static_cast<unsigned int>(report.Length()), &written, nullptr))
        return 0;
    return 1;
}

RAD_LONG ProcessException(const char *emailaddr, const char *recipientname, _EXCEPTION_POINTERS *exception, unsigned __int64 skipframes)
{
    CFixedStringT<4096> report;
    report += "Build Perforce Label:  ";
    report += "";
    report += "\\n";
    CFixedStringT<512> exefile;
    CSysInfo::GetExecutableFile(exefile);
    CFixedStringT<512> filename = CFileSp::PathFileName(exefile);
    CFixedStringT<512> user;
    CSysInfo::GetEnvironment("USERNAME", user);
    CFixedStringT<512> stamp;
    GetFileStamp(stamp, filename, user);
    CFixedStringT<512> dumppath;
    GetDumpFilePath(dumppath, stamp);
    CFixedStringT<512> computer;
    CSysInfo::GetEnvironment("COMPUTERNAME", computer);
    CFixedStringT<128> subject("CRASH_REPORT-");
    subject += filename + "-" + user + "(" + computer + ")";
    CFixedStringT<2048> body;
    report += body.Ascii();
    CFixedStringT<512> machine;
    CSysInfo::GetEnvironment(kEnvironmentVariables[1], machine);
    CFixedStringT<512> from;
    from.SPrintF("%s@readyatdawn.com", emailaddr);
    CFixedStringT<512> to;
    to.SPrintF("%s@readyatdawn.com", recipientname);
    report += "PROCESS: ";
    report += exefile.Ascii();
    report += "\\n";
    CFixedStringT<512> cmdline;
    cmdline += GetCommandLineA();
    cmdline.ReplaceAll('"', ' ');
    report += "COMMANDLINE: ";
    report += cmdline.Ascii();
    report += "\\n\\n";
    CFixedStringT<64> code;
    code.SPrintF("%08X", exception->ExceptionRecord->ExceptionCode);
    report += "EXCEPTION CODE: ";
    report += code;
    report += "\\n\\n";
    if (!WriteDumpFile(dumppath, exception))
        return 0;
    report += "CRASH DUMP: ";
    report += dumppath.Ascii();
    CFixedStringT<512> logpath = dumppath;
    logpath.Truncate(dumppath.Length() - 3);
    logpath += "log";
    WriteLogFile(logpath);
    report += "\\nCRASH LOG: ";
    report += logpath.Ascii();
    report += "\\n\\nCALLSTACK:\\n";
    CFixedStringT<2048> callstack;
    CSysOS::CurrentCallstack(callstack, skipframes, 50, "\n");
    report += callstack;
    report += "\\n\\nOPEN COMMANDS:\\n";
    CFixedStringT<128> sync;
    sync.SPrintF("p4 sync %s\\src\\...@%s\\n", CSysInfo::GetProjectDir(), "");
    report += sync.Ascii();
    report += dumppath.Ascii();
    CFixedStringT<512> projectdir;
    CSysInfo::GetEnvironment(kEnvironmentVariables[3], projectdir);
    CFixedStringT<512> templog;
    GetTempFilePath(templog, projectdir, stamp);
    WriteTempLog(templog, report);
    if (kEnableBugSplat)
    {
        wchar_t appname[256];
        CSysString::ToWideChar(appname, filename.Ascii(), 256);
        CFixedStringT<256> version;
        version.SPrintF("%d.%s", 298315, "localization_dev");
        wchar_t wversion[256];
        CSysString::ToWideChar(wversion, version.Ascii(), 256);
        MiniDmpSender sender(L"RAD", appname, wversion, nullptr, 4);
        wchar_t wlogpath[256];
        CSysString::ToWideChar(wlogpath, logpath.Ascii(), 256);
        sender.sendAdditionalFile(wlogpath);
        const unsigned int showdialog = gBugSplatShowDialog == 1;
        if (!showdialog)
            sender.setFlags(sender.getFlags() | 1);
        sender.setFlags(sender.getFlags() | 0x20);
        sender.createReport(exception);
    }
    else
    {
        CFixedStringT<512> cmd;
        cmd.SPrintF("%s\\scripts\\python\\cmdemail.py %s %s %s", projectdir.Ascii(), emailaddr, subject.Ascii(), templog.Ascii());
        RAD_CHECK_NOBREAK(CSysOS::System(cmd.Ascii()));
        printf("\nCrash Detected in %s!\n\nException Code: %s\n\nCallstack:\n%s\nDump File: %s\n\n", filename.Ascii(), code.Ascii(), callstack.Ascii(), dumppath.Ascii());
    }
    return 1;
}
}

namespace NRadEngine {
RAD_LONG ProcessException(const char *, const char *, _EXCEPTION_POINTERS *, unsigned __int64);

unsigned int CDebugCrashReport::ExceptionHandler(const char *emailaddr, const char *recipientname, void *exceptioninfo) {
    static __declspec(align(64)) CSpinLock lock;
    if (_InterlockedCompareExchange(&lock.data, 1, 0) != 0)
        return 1;

    _EXCEPTION_POINTERS *ep = static_cast<_EXCEPTION_POINTERS *>(exceptioninfo);
    if (ep != nullptr && ep->ExceptionRecord != nullptr && ep->ExceptionRecord->ExceptionCode == 0xC00000FD) {
        CDebugCrashReport::exceptioninfo = exceptioninfo;
        lock.Unlock();
        return 1;
    }

    unsigned int ret = static_cast<unsigned int>(ProcessException(emailaddr, recipientname, ep, 8));
    lock.Unlock();
    return ret;
}
}

namespace NRadEngine {
void *CDebugCrashReport::exceptioninfo;
}

namespace NRadEngine {
unsigned int gCmdLineEnableBugSplat = 0;
void CDebugCrashReport::SetReportCrashes(unsigned int enable) { gCmdLineEnableBugSplat = enable; }
}

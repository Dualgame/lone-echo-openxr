#include "essentials/csymbol64.h"
#include "numerics/cmath.h"
#include "containers/cfixedstring.h"
#include "containers/cmemparms.h"
#include "os/csystime.h"
#include "essentials/cmemorycontext.h"
#include "containers/ctable.h"
#include "containers/cstring.h"
#include "os/csysinfo.h"
#include "os/csysfile.h"
#include "os/csyswindow.h"
#include "io/cfilesp.h"
#include "error/cerrordb.h"
#include "error/cerrmsg.h"
#include "profile/ctimer.h"
#include "os/thread/csysthread.h"
#include "essentials/cmemory.h"
#include "os/csysos.h"
#include "os/csysstring.h"
#include <windows.h>

#include <DbgHelp.h>
namespace NRadEngine {

unsigned RAD_LONG gWinMainThread;
static CFixedStringT<512> tempdir;

static unsigned int ExecuteEx(const char *file, const char *cmdline, STARTUPINFOA &startupinfo,
                              PROCESS_INFORMATION &processinfo, void *stdoutwrite, void *stdinread, unsigned int newconsole) {
    CMemory::Fill(&startupinfo, 0, sizeof(startupinfo));
    startupinfo.cb = sizeof(startupinfo);
    if (stdoutwrite || stdinread) {
        startupinfo.dwFlags |= STARTF_USESTDHANDLES;
        startupinfo.hStdOutput = stdoutwrite;
        startupinfo.hStdError = stdoutwrite;
        startupinfo.hStdInput = stdinread;
    }
    CMemory::Fill(&processinfo, 0, sizeof(processinfo));
    CString commandline(cmdline, 0, CMemParmsT<unsigned __int64>());
    return CreateProcessA(file, &commandline[0], NULL, NULL, (stdoutwrite || stdinread) ? TRUE : FALSE, newconsole ? CREATE_NEW_CONSOLE : CREATE_NO_WINDOW, NULL,
                          NULL, &startupinfo, &processinfo) != 0;
}

template <class T>
static void LookupCallstack(T &output, unsigned __int64 start, unsigned __int64 maxframes, const char *delim) {
    {
        HANDLE process = GetCurrentProcess();
        if (!SymRefreshModuleList(process)) {
            CFixedStringT<128> errmsg;
            CSysOS::GetLastOSErrorMessage(errmsg);
            output += "Failed to refresh debug symbol modules: ";
            output += errmsg.Ascii();
            output += delim;
        }
        SYMBOL_INFO *info = (SYMBOL_INFO *)_alloca(sizeof(SYMBOL_INFO) + 256);
        info->MaxNameLen = 255;
        info->SizeOfStruct = sizeof(SYMBOL_INFO);
        void *stack[100] = {};
        const unsigned __int64 framestocapture = CMath::Min((unsigned __int64)100, maxframes);
        const unsigned __int64 capturedframes =
            RtlCaptureStackBackTrace(uint32_(start), uint32_(framestocapture), stack, NULL);
        CFixedStringT<1024> str;
        for (unsigned __int64 i = 0; i < capturedframes; ++i) {
            const unsigned __int64 stackaddr = (unsigned __int64)stack[i];
            if (!SymFromAddr(process, stackaddr, NULL, info)) {
                CFixedStringT<128> errmsg;
                CSysOS::GetLastOSErrorMessage(errmsg);
                str.SPrintF("Failed to get symbol for address 0x%p : %s%s", stackaddr, errmsg.data, delim);
                output += str.Ascii();
            } else {
                str.SPrintF("%d: %s - 0x%p%s", (int)i, info->Name, info->Address, delim);
                output += str.Ascii();
            }
        }
    }
}

void CSysOS::SysExit(int errorcode) {
    exit(errorcode);
}

void CSysOS::HardExit(int errorcode) {
    CFixedStringT<2048> callstack;
    CurrentCallstack(callstack, 0, (unsigned __int64)-1, "\n");
    fflush(stdout);
    fprintf(stderr, "CSysOS::HardExit");
    fprintf(stderr, callstack.data);
    _exit(errorcode);
}

}
namespace NRadEngine {
static int WritePipe(const char *str, void *pipe) {
    return CSysFile::Write((__int64)pipe, str, CSysString::Length(str));
}
}
namespace NRadEngine {
void CSysOS::Init() {
    CSysTime::Init();
    CFixedStringT<512> dir;
    CSysInfo::GetExecutableDirectory(dir);
    CSysInfo::SetProjectDirFrom(dir);
    SetErrorMode(GetErrorMode() | SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    gWinMainThread = GetCurrentThreadId();
    CFixedStringT<512> tempenv;
    CSysInfo::GetEnvironment("TEMP", tempenv);
    GetLongPathNameA(tempenv.data, tempdir.data, 512);
}

void CSysOS::Shutdown() {
    CSysTime::Shutdown();
}
}
namespace NRadEngine {
void CSysOS::InitDbgSymbolLookups() {
    HANDLE process = GetCurrentProcess();
    SymSetOptions(SYMOPT_LOAD_LINES | SYMOPT_DEFERRED_LOADS);
    const char *projectdir = CSysInfo::GetProjectDir();
    CFixedStringT<512> path;
    path.SPrintF("cache*%s\\_temp\\symbols;srv*\\\\airship\\Symbols", projectdir);
    if (!SymInitialize(process, path.Ascii(), 1)) {
        CFixedStringT<128> errmsg;
        GetLastOSErrorMessage(errmsg);
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Failed to initialize symbol handler: %s", errmsg.Ascii()); } while (0);
    }
}
}

namespace NRadEngine {
void CSysOS::RefreshDbgSymbolModules() {
    HANDLE process = GetCurrentProcess();
    if (!SymRefreshModuleList(process)) {
        CFixedStringT<128> errmsg;
        GetLastOSErrorMessage(errmsg);
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Failed to refresh debug symbol modules: %s", errmsg.Ascii()); } while (0);
    }
}
}

namespace NRadEngine {

static int ReadPipe(void *pipe, CString &output, unsigned __int64 &offset) {
    unsigned __int64 size = 0;
    RAD_RETURN_ON_ERROR(CSysFile::Size((__int64)pipe, &size));
    if (size) {
        const char zero = 0;
        unsigned __int64 nread = 0;
        output.Grow(zero, size);
        RAD_RETURN_ON_ERROR(CSysFile::Read((__int64)pipe, &output[offset], size, &nread));
        RAD_ASSERT(nread == size);
        offset += nread;
    }
    return 0;
}

unsigned int CSysOS::Execute(const char *file, const char *cmdline, unsigned int newconsole) {
    PROCESS_INFORMATION processinfo;
    STARTUPINFOA startupinfo;
    return ExecuteEx(file, cmdline, startupinfo, processinfo, NULL, NULL, newconsole);
}

int CSysOS::ExecuteAndRedirect(const char *file, const char *cmdline, const char *input, CString &output, unsigned int &success,
                               unsigned int (*callback)(const CString &, float)) {
    success = 0;
    CTimer timer;
    SECURITY_ATTRIBUTES attributes;
    attributes.nLength = sizeof(attributes);
    attributes.bInheritHandle = TRUE;
    attributes.lpSecurityDescriptor = NULL;
    HANDLE stdinread = NULL;
    HANDLE stdinwrite = NULL;
    timer.RememberSecondsF();
    if (!CreatePipe(&stdinread, &stdinwrite, &attributes, 0))
        return GetLastOSError();
    if (!SetHandleInformation(stdinwrite, HANDLE_FLAG_INHERIT, 0))
        return GetLastOSError();
    HANDLE stdoutread = NULL;
    HANDLE stdoutwrite = NULL;
    if (!CreatePipe(&stdoutread, &stdoutwrite, &attributes, 0))
        return GetLastOSError();
    if (!SetHandleInformation(stdoutread, HANDLE_FLAG_INHERIT, 0))
        return GetLastOSError();
    PROCESS_INFORMATION processinfo;
    STARTUPINFOA startupinfo;
    unsigned int timedout = 0;
    unsigned __int64 offset = 0;
    output.Reset();
    if (ExecuteEx(file, cmdline, startupinfo, processinfo, stdoutwrite, stdinread, 0)) {
        if (input) {
            RAD_RETURN_ON_ERROR(WritePipe(input, stdinwrite));
            RAD_RETURN_ON_ERROR(WritePipe("\n", stdinwrite));
        }
        while (true) {
            RAD_RETURN_ON_ERROR(ReadPipe(stdoutread, output, offset));
            const DWORD wait = WaitForSingleObject(processinfo.hProcess, 0);
            if (wait == WAIT_FAILED)
                return GetLastOSError();
            else if (wait == WAIT_OBJECT_0 || wait == WAIT_ABANDONED)
                break;
            const float elapsed = timer.DeltaSecondsF();
            if (callback && callback(output, elapsed)) {
                timedout = 1;
                break;
            }
            CSysThread::Sleep(30);
        }
    } else {
        return GetLastOSError();
    }
    if (timedout)
        ::TerminateProcess(processinfo.hProcess, 10);
    RAD_RETURN_ON_ERROR(ReadPipe(stdoutread, output, offset));
    output.Append((char)0);
    DWORD exitcode;
    if (!GetExitCodeProcess(processinfo.hProcess, &exitcode))
        return GetLastOSError();
    success = exitcode == 0;
    if (!CloseHandle(processinfo.hProcess))
        return GetLastOSError();
    if (!CloseHandle(processinfo.hThread))
        return GetLastOSError();
    if (!CloseHandle(stdoutread))
        return GetLastOSError();
    if (!CloseHandle(stdoutwrite))
        return GetLastOSError();
    if (!CloseHandle(stdinread))
        return GetLastOSError();
    if (!CloseHandle(stdinwrite))
        return GetLastOSError();
    if (timedout)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/os/csysos_win_xb1.cpp", 401, RAD_SYM("ExecuteAndRedirect"), "timeout function returned true");
    return 0;
}

unsigned int CSysOS::ExecuteAndWait(const char *file, const char *cmdline, unsigned int checkreturncode) {
    PROCESS_INFORMATION processinfo;
    STARTUPINFOA startupinfo;
    if (ExecuteEx(file, cmdline, startupinfo, processinfo, NULL, NULL, 0)) {
        WaitForSingleObject(processinfo.hProcess, INFINITE);
        unsigned int result = 1;
        if (checkreturncode) {
            DWORD returncode;
            if (!GetExitCodeProcess(processinfo.hProcess, &returncode) || returncode != 0)
                result = 0;
        }
        CloseHandle(processinfo.hProcess);
        CloseHandle(processinfo.hThread);
        return result;
    }
    return 0;
}

unsigned int CSysOS::OpenFile(const char *filename) {
    CFixedStringT<512> cmdline("cmd.exe /c start ");
    cmdline += filename;
    CFixedStringT<512> file;
    GetSystemDirectoryA(file.Ascii(), 511);
    file += "\\";
    file += "cmd.exe";
    return Execute(file.Ascii(), cmdline.Ascii(), 0);
}

unsigned int CSysOS::OpenFolder(const char *filename) {
    CFixedStringT<512> cmdline("cmd.exe /c start explorer /select, ");
    cmdline += filename;
    CFixedStringT<512> file;
    GetSystemDirectoryA(file.Ascii(), 511);
    file += "\\";
    file += "cmd.exe";
    return Execute(file.Ascii(), cmdline.Ascii(), 0);
}
}

namespace NRadEngine {
#if RAD_SYSOS_EXECUTE_OPENFILE

#endif
int CSysOS::ResolveFilePath(const char *filename, CFixedStringT<512> &path) {
    path = "";
    if (!filename)
        return AddErrorImpl(CBasicErr(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/os/csysos_win_xb1.cpp", 457, RAD_SYM("OS: Win32 Error")));
    char buffer[512];
    const unsigned __int64 buffersize = sizeof(buffer);
    const unsigned int length = SearchPathA(NULL, filename, NULL, (DWORD)buffersize, buffer, NULL);
    if (length > buffersize) {
        return AddErrorImpl(CBasicErr(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/os/csysos_win_xb1.cpp", 467, RAD_SYM("OS: Win32 Error")));
    } else if (length == 0) {
        NWriteLog::WriteLog(NWriteLog::eError, 0, "Couldn't find %s in PATH.", filename);
        CString envpath;
        CSysInfo::GetEnvironment("PATH", envpath);
        NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Path appears to be...");
        NWriteLog::WriteLog(NWriteLog::eWarning, 0, "%s", envpath.Ascii());
        return AddErrorImpl(CBasicErr(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/os/csysos_win_xb1.cpp", 478, RAD_SYM("OS: Win32 Error")));
    }
    path = buffer;
    return 0;
}

int CSysOS::ResolveFilePath(const char *filename, CString &path) {
    CFixedStringT<512> fixedpath;
    RAD_RETURN_ON_ERROR(ResolveFilePath(filename, fixedpath));
    path = fixedpath.Ascii();
    return 0;
}

int CSysOS::System(const char *commandline) {
    CFixedStringT<512> filepath;
    TempFileDirectory(filepath);
    filepath += "\\tempfile.bat";
    __int64 file;
    RAD_RETURN_ON_ERROR(CSysFile::Open(filepath.data, 6, &file));
    RAD_RETURN_ON_ERROR(CSysFile::Write(file, commandline, CSysString::Length(commandline)));
    RAD_RETURN_ON_ERROR(CSysFile::Close(file));
    if (!ExecuteAndWait(filepath.data, "", 1))
        return AddErrorImpl(CBasicErr(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/os/csysos_win_xb1.cpp", RAD_BUILD_LINE(511, 519), RAD_SYM("OS: Command line operation returned an error")));
    RAD_RETURN_ON_ERROR(CSysFile::Delete(filepath));
    return 0;
}
}
namespace NRadEngine {
void CSysOS::GetOSErrorMessage(CFixedStringT<128> &buffer, int winerrcode) {
    FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, NULL, winerrcode,
                   MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), buffer.data, 128, NULL);
    buffer.RemoveAll("\r", 1);
    buffer.StripWhitespace();
}
}
namespace NRadEngine {

void CSysOS::GetLastOSErrorMessage(CFixedStringT<128> &buffer) {
    const unsigned RAD_LONG err = GetLastError();
    GetOSErrorMessage(buffer, err);
}

int CSysOS::GetLastOSError() {
    const unsigned RAD_LONG err = GetLastError();
    CFixedStringT<128> buffer;
    GetOSErrorMessage(buffer, err);
    return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/os/csysos_win_xb1.cpp", 554, RAD_SYM("OS: Win32 Error"), "(%d): '%s'", err, buffer.Ascii());
}

void CSysOS::CurrentCallstack(CFixedStringT<2048> &output, unsigned __int64 start, unsigned __int64 maxframes,
                              const char *delim) {
    LookupCallstack(output, start, maxframes, delim);
}

void CSysOS::CurrentCallstack(CFixedStringT<1024> &output, unsigned __int64 start, unsigned __int64 maxframes,
                              const char *delim) {
    LookupCallstack(output, start, maxframes, delim);
}

void CSysOS::CurrentCallstack(CFixedStringT<512> &output, unsigned __int64 start, unsigned __int64 maxframes,
                              const char *delim) {
    LookupCallstack(output, start, maxframes, delim);
}

void CSysOS::CurrentCallstack(CFixedStringT<128> &output, unsigned __int64 start, unsigned __int64 maxframes,
                              const char *delim) {
    LookupCallstack(output, start, maxframes, delim);
}

void CSysOS::CurrentCallstack(CString &output, unsigned __int64 start, unsigned __int64 maxframes,
                              const char *delim) {
    LookupCallstack(output, start, maxframes, delim);
}

}
namespace NRadEngine {
void CSysOS::TempFileDirectory(CFixedStringT<512> &tempfiledir) {
    if (!tempdir.Length()) {
        CFixedStringT<512> tempenv;
        CSysInfo::GetEnvironment("TEMP", tempenv);
        GetLongPathNameA(tempenv.data, tempdir.data, 512);
    }
    tempfiledir = tempdir;
}
}
namespace NRadEngine {

}

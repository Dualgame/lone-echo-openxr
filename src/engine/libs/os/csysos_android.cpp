// Android twin of csysos_win_xb1.cpp
#include "containers/cfixedstring.h"
#include "containers/cstring.h"
#include "essentials/csymbol64.h"
#include "error/cerrordb.h"
#include "error/errormacros.h"
#include "os/csysinfo.h"
#include "os/csysos.h"
#include "os/csystime.h"
#include "leq_platform.h"
#include <cxxabi.h>
#include <dlfcn.h>
#include <errno.h>
#include <stdlib.h>
#include <unistd.h>
#include <unwind.h>

namespace NRadEngine {
unsigned int gWinMainThread;

struct SUnwind {
    void *frames[64];
    int count;
};
static _Unwind_Reason_Code UnwindFrame(_Unwind_Context *context, void *data) {
    SUnwind &u = *(SUnwind *)data;
    if (u.count == 64)
        return _URC_END_OF_STACK;
    if (const uintptr_t pc = _Unwind_GetIP(context))
        u.frames[u.count++] = (void *)pc;
    return _URC_NO_REASON;
}
template <class T> static void LookupCallstack(T &output, unsigned __int64 start, unsigned __int64 maxframes, const char *delim) {
    SUnwind u = {};
    _Unwind_Backtrace(UnwindFrame, &u);
    for (unsigned __int64 i = start + 1; i < (unsigned __int64)u.count && i - start <= maxframes; ++i) {
        Dl_info info = {};
        ::dladdr(u.frames[i], &info);
        int status = -1;
        char *name = info.dli_sname ? abi::__cxa_demangle(info.dli_sname, 0, 0, &status) : 0;
        CFixedStringT<1024> str;
        str.SPrintF("%d: %.400s - 0x%llx%s", (int)(i - start - 1), name ? name : info.dli_sname ? info.dli_sname : "?",
                    (unsigned long long)((char *)u.frames[i] - (char *)info.dli_fbase), delim);  // offset in the library: llvm-symbolizer
        ::free(name);
        output += str.Ascii();
    }
}
void CSysOS::HardExit(int errorcode) {
    CFixedStringT<2048> callstack;
    CurrentCallstack(callstack, 0, (unsigned __int64)-1, "\n");
    NLeq::Log("CSysOS::HardExit(%d)\n%s", errorcode, callstack.data);
    ::_exit(errorcode);
}
void CSysOS::Init() {
    CSysTime::Init();
    CSysInfo::SetProjectDirFrom(CFixedStringT<512>());
    gWinMainThread = (unsigned int)::gettid();
}
void CSysOS::Shutdown() { CSysTime::Shutdown(); }
void CSysOS::InitDbgSymbolLookups() {}
unsigned int CSysOS::ExecuteAndWait(const char *, const char *, unsigned int) { return 0; }
int CSysOS::System(const char *) { return 0; }
int CSysOS::ResolveFilePath(const char *filename, CFixedStringT<512> &path) {
    path = filename ? filename : "";
    return 0;
}
int CSysOS::ResolveFilePath(const char *filename, CString &path) {
    path = filename ? filename : "";
    return 0;
}
void CSysOS::GetOSErrorMessage(CFixedStringT<128> &buffer, int err) { buffer = ::strerror(err); }
void CSysOS::GetLastOSErrorMessage(CFixedStringT<128> &buffer) { GetOSErrorMessage(buffer, errno); }
void CSysOS::CurrentCallstack(CFixedStringT<2048> &output, unsigned __int64 start, unsigned __int64 maxframes, const char *delim) { LookupCallstack(output, start, maxframes, delim); }
void CSysOS::TempFileDirectory(CFixedStringT<512> &tempfiledir) {
    tempfiledir = NLeq::DataRoot();
    tempfiledir.ReplaceAll('/', '\\');
    tempfiledir.Append("\\temp");
}
}  // namespace NRadEngine

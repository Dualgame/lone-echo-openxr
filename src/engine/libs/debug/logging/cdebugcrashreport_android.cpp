// Android twin of cdebugcrashreport_win_xb1.cpp. Crashes are signals here: port/src/leq_main.cpp writes them to the log.
#include "debug/logging/cdebugcrashreport.h"
namespace NRadEngine {
void *CDebugCrashReport::exceptioninfo;
unsigned int gCmdLineEnableBugSplat = 0;
unsigned int CDebugCrashReport::ExceptionHandler(const char *, const char *, void *) { return 0; }
void CDebugCrashReport::SetReportCrashes(unsigned int enable) { gCmdLineEnableBugSplat = enable; }
}

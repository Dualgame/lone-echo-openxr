// Android twin of writelog_win.cpp: logcat and <data root>/leq.log
#include "engine/libs/logging/writelog.h"
#include "leq_platform.h"

namespace NRadEngine { namespace NWriteLog {
void DefaultLogTarget(ELogLevel loglevel, unsigned __int64, const char *str) {
    NLeq::Log("%s%s", loglevel == eError ? "[ERROR] " : loglevel == eWarning ? "[WARNING] " : loglevel == eDebug ? "[DEBUG] " : "", str);
}
}}

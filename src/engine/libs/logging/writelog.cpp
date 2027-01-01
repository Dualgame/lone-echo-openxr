#include "engine/libs/logging/writelog.h"
#include "engine/libs/logging/cloggingdata.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/os/csysstring.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/environment/cenvironment.h"
#include "engine/libs/environment/cenvdata.h"
namespace NRadEngine { namespace NWriteLog {
void WriteLogV(ELogLevel level, unsigned __int64 category, const char *format, va_list args) {
    const char *message = 0;
    CFixedStringT<2048> buffer;
    if (!CSysString::Compare(format, "%s", 1, (unsigned __int64)-1))
        message = va_arg(args, const char *);
    else if (CSysString::IndexOf(format, '%', 1, 0) == (unsigned __int64)-1)
        message = format;
    else {
        buffer.VSPrintF(format, args);
        message = buffer.Ascii();
    }
    CLoggingData *data = 0;
    if (CGlobal<CEnvironment>::Valid())
        data = CEnvData<CLoggingData, 0>::Instance();
    if (!data) {
        DefaultLogTarget(level, category, message);
    } else if (!data->AllLoggingDisabled()) {
        if (!data->NumCallbacks()) {
            data->AddToHistory(message, level);
            DefaultLogTarget(level, category, message);
        } else {
            data->ExecuteAllCallbacks(message, category, level);
        }
    }
}
}}

#include <stdarg.h>
namespace NRadEngine {
namespace NWriteLog {
void WriteLog(ELogLevel loglevel, const char *format, ...) {
    va_list args;
    va_start(args, format);
    WriteLogV(loglevel, 0, format, args);
    va_end(args);
}

void WriteLog(ELogLevel loglevel, unsigned __int64 channel, const char *format, ...) {
    va_list args;
    va_start(args, format);
    WriteLogV(loglevel, channel, format, args);
    va_end(args);
}
}
}

namespace NRadEngine {
unsigned int gLoggingInitialized = 0;
}

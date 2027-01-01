#include <stdarg.h>
#include "error/cerrmsg.h"
#include "error/errormacros.h"
#include "essentials/cmemorycontext.h"
#include "io/serialize.h"
#include "engine/libs/logging/writelog.h"

namespace NRadEngine {
void CErrMsg::DeserializeErrorObject(CSerializer *serializer, CErrorDb *errordb, int &errid) {
    CErrMsg *err = RAD_NEW(CErrMsg);
    do {
        CSuppressErrorBreakSelect sbs_(1);
        int erval = SerializeItem(*serializer, *err, RAD_SYM("deserializeerror"));
        if (erval != 0)
            do { ProxyHandleError(erval); } while (0);
    } while (0);
    errid = errordb->AddError(*err);
    RAD_DELETE(err);
}
}

namespace NRadEngine {
CErrMsg::CErrMsg(const char *file_, unsigned int line_, CSymbol64 errcode, const char *msg, ...) : CBasicErr(file_, line_, errcode) {
    if (msg) {
        va_list args;
        va_start(args, msg);
        SetMessageV(msg, args);
        va_end(args);
    }
}
}

namespace NRadEngine {
CErrMsg::CErrMsg(const char *file_, unsigned int line_, CSymbol64 errcode, const char *msg, va_list args) : CBasicErr(file_, line_, errcode) {
    if (msg)
        SetMessageV(msg, args);
}
}

namespace NRadEngine {
int CErrMsg::Serialize(CSerializer &serializer) {
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, desc, RAD_SYM("message")));
    return CBasicErr::Serialize(serializer);
}
}

namespace NRadEngine {
void CErrMsg::SetMessageV(const char *msg, va_list args) { if (msg) desc.VSPrintF(msg, args); }
}

namespace NRadEngine {
void CErrMsg::WriteError() const { do { NWriteLog::WriteLog(NWriteLog::eError, 0, "%#016llx:\n    %s\n    ...in %s at line %d", (__int64)ErrorCode(), desc.Ascii(), File(), Line()); } while (0); }

void CErrMsg::UploadError() const {
    CFixedStringT<1024> errinfo;
    errinfo.SPrintF("File: %s\nLine: %d", File(), Line());
}
}

namespace NRadEngine {
int CErrMsg::CreateAndAddError(const char *file, unsigned int line, CSymbol64 errcode, const char *desc, ...) {
    va_list args;
    va_start(args, desc);
    int retval = AddErrorImpl(CErrMsg(file, line, errcode, desc, args));
    va_end(args);
    return retval;
}
}

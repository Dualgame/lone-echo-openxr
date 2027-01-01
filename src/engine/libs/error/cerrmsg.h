#pragma once
#include "error/cerrordb.h"

namespace NRadEngine {

class CErrMsg : public CBasicErr {
public:
    CFixedStringT<2048> desc;
    virtual CSymbol64 TypeName() const;
    static CSymbol64 StaticType();
    static void DeserializeErrorObject(CSerializer *, CErrorDb *, int &);
    virtual const char *Msg() const;
    CErrMsg();
    CErrMsg(const char *file_, unsigned int line_, CSymbol64 errcode, const char *msg, ...);
    CErrMsg(const char *file_, unsigned int line_, CSymbol64 errcode, const char *msg, va_list args);
    CErrMsg(const char *, unsigned int, int, CSymbol64, const char *, ...);
    CErrMsg(const char *, unsigned int, int, CSymbol64, const char *, char *);
    virtual int Serialize(CSerializer &);
    CFixedStringT<2048> &Message();
    const CFixedStringT<2048> &Message() const;
    void SetMessage(const char *, ...);
    void SetMessageV(const char *msg, va_list args);
    virtual void WriteError() const;
    virtual void UploadError() const;
    static int CreateAndAddError(const char *file, unsigned int line, CSymbol64 errcode, const char *desc, ...);
    static int CreateAndAddError(const char *, unsigned int, int, CSymbol64, const char *, ...);
};
static_assert(sizeof(::NRadEngine::CErrMsg) == 3616, "sizeof NRadEngine::CErrMsg");

}

#include "engine/libs/containers/cfixedstring.h"
namespace NRadEngine { unsigned int ExtractErrorMessage(int, unsigned int, unsigned int, CFixedStringT<2048> &); }

namespace NRadEngine {
inline const char *CErrMsg::Msg() const { return desc.Ascii(); }
}

namespace NRadEngine {
inline CSymbol64 CErrMsg::TypeName() const { return RAD_SYM("CErrMsg"); }
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CErrMsg::CErrMsg() {}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CErrMsg::StaticType() { return RAD_SYM("CErrMsg"); }

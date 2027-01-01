#pragma once
#include "engine/libs/properties/cpropertylist.h"

#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SInputActionData; }
namespace NRadEngine {
struct SInputBindingData {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CSymbol64 devicetype;
    ::NRadEngine::CSymbol64 input;
    SInputBindingData(::NRadEngine::CSymbol64 = kEmptySymbol, ::NRadEngine::CSymbol64 = kEmptySymbol);
    template <class T0> int Inspect(T0 &);
};
}
static_assert(sizeof(::NRadEngine::SInputBindingData) == 16, "sizeof NRadEngine::SInputBindingData");
static_assert(offsetof(::NRadEngine::SInputBindingData, devicetype) == 0, "offsetof NRadEngine::SInputBindingData::devicetype");
static_assert(offsetof(::NRadEngine::SInputBindingData, input) == 8, "offsetof NRadEngine::SInputBindingData::input");
namespace NRadEngine {
struct SInputActionData {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CFixedTable<::NRadEngine::SInputBindingData,32> bindings;
    ::NRadEngine::CSymbol64 action;
    unsigned __int64 holdtime;
    ::NRadEngine::CRange valuerange;
    unsigned int userange;
    ::NRadEngine::SPad<4> pad;
    SInputActionData() : valuerange(0.0f), pad(0)
    {
        action = kEmptySymbol;
        holdtime = 0;
        userange = 0;
    }
    static __int64 Compare(const ::NRadEngine::SInputActionData &, const ::NRadEngine::SInputActionData &);
    static __int64 Compare(const ::NRadEngine::SInputActionData &, const ::NRadEngine::CSymbol64 &);
    template <class I> int Inspect(I &inspector) {
        RAD_INSPECT_TABLE(bindings, "bindings");
        RAD_INSPECT(action);
        RAD_RETURN_ON_ERROR(::NRadEngine::InspectTime<::NRadEngine::eMicroseconds>(inspector, holdtime, RAD_INSPECT_NAME("holdtime")));
        RAD_INSPECT(valuerange);
        RAD_INSPECT(userange);
        RAD_INSPECT(pad);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::SInputActionData) == 552, "sizeof NRadEngine::SInputActionData");
static_assert(offsetof(::NRadEngine::SInputActionData, bindings) == 0, "offsetof NRadEngine::SInputActionData::bindings");
static_assert(offsetof(::NRadEngine::SInputActionData, action) == 520, "offsetof NRadEngine::SInputActionData::action");
static_assert(offsetof(::NRadEngine::SInputActionData, holdtime) == 528, "offsetof NRadEngine::SInputActionData::holdtime");
static_assert(offsetof(::NRadEngine::SInputActionData, valuerange) == 536, "offsetof NRadEngine::SInputActionData::valuerange");
static_assert(offsetof(::NRadEngine::SInputActionData, userange) == 544, "offsetof NRadEngine::SInputActionData::userange");
static_assert(offsetof(::NRadEngine::SInputActionData, pad) == 548, "offsetof NRadEngine::SInputActionData::pad");
namespace NRadEngine {
}

namespace NRadEngine {
inline SInputBindingData::SInputBindingData(CSymbol64 d, CSymbol64 i) : devicetype(d), input(i) {}
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SInputBindingData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(devicetype);
    RAD_INSPECT(input);
    return 0;
}
}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}

namespace NRadEngine {
inline __int64 SInputActionData::Compare(const SInputActionData &a, const CSymbol64 &b) { return CSymbol64::Compare(a.action, b); }
inline __int64 SInputActionData::Compare(const SInputActionData &a, const SInputActionData &b) { return CSymbol64::Compare(a.action, b.action); }
}

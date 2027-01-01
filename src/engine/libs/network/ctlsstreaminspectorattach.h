#pragma once

#include "engine/libs/network/ctlsstreaminspectorwrite.h"
namespace NRadEngine { class CStream; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine {
class CTlsStreamInspectorAttach : public ::NRadEngine::CBinaryStreamInspector<0> {
public:
    CTlsStreamInspectorAttach(::NRadEngine::CStream &);
    template <class T0, class T1, __int64 N2> int InspectTlsDynamicArray(T0, T1 &, unsigned int, ::NRadEngine::CSymbol64);
    template <class T0, class T1, __int64 N2> int InspectTlsDynamicArray(T0, ::NRadEngine::CTable<T1> &, unsigned int, ::NRadEngine::CSymbol64);
    template <class T0, __int64 N1 = 0> int InspectTlsFixedArray(T0 &, ::NRadEngine::CSymbol64);
    template <class T0, __int64 N1, typename std::enable_if<N1 != 0, int>::type = 0, int = 0> int InspectTlsFixedArray(::NRadEngine::CArrayView<T0, N1> &, ::NRadEngine::CSymbol64);
    int Inspect(::NRadEngine::uint24 &value, ::NRadEngine::CSymbol64) { return Read(value); }
    template <class T, typename std::enable_if<std::is_arithmetic<T>::value, int>::type N = 0> int Inspect(T &value, ::NRadEngine::CSymbol64) { return Read(value); }
    template <class T, typename std::enable_if<!std::is_arithmetic<T>::value, int>::type N = 0> int Inspect(T &value, ::NRadEngine::CSymbol64) { return value.Inspect(*this); }
};
}
static_assert(sizeof(::NRadEngine::CTlsStreamInspectorAttach) == 8, "sizeof NRadEngine::CTlsStreamInspectorAttach");

namespace NRadEngine {
inline CTlsStreamInspectorAttach::CTlsStreamInspectorAttach(CStream &s) : CBinaryStreamInspector<0>(s) {}
template <class T0, class T1, __int64 N2>
int CTlsStreamInspectorAttach::InspectTlsDynamicArray(T0 maxsize, T1 &container, unsigned int optional, CSymbol64 name) {
    if (optional && stream.GetPos() == stream.GetSize() - 1)
        return 0;
    T0 size;
    RAD_RETURN_ON_ERROR(Read(size));
    if (size > maxsize)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT_BS "\\rad14\\dev\\src\\engine\\libs\\network/ctlsstreaminspectorattach.h", 159,
                                          RAD_SYM("RAD:DATA ERROR"), "tls dynamic array size is out of range");
    if (stream.GetPos() + size > stream.GetSize())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT_BS "\\rad14\\dev\\src\\engine\\libs\\network/ctlsstreaminspectorattach.h", 161,
                                          RAD_SYM("RAD:DATA ERROR"), "tls dynamic array size is past the end of the stream");
    typedef typename std::remove_reference<decltype(container[0])>::type TEntry;
    const T0 count = (T0)(unsigned int)(size / sizeof(TEntry));
    TEntry *buffer;
    RAD_RETURN_ON_ERROR(Attach(count, buffer));
    container = T1(buffer, count);
    return 0;
}
}

namespace NRadEngine {
template <class T0, class T1, __int64 N2>
int CTlsStreamInspectorAttach::InspectTlsDynamicArray(T0 maxsize, CTable<T1> &container, unsigned int optional, CSymbol64 name) {
    if (optional && stream.GetPos() == stream.GetSize())
        return 0;
    T0 size;
    RAD_RETURN_ON_ERROR(Read(size));
    if (optional && size == 0)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT_BS "\\rad14\\dev\\src\\engine\\libs\\network/ctlsstreaminspectorattach.h", 195,
                                          RAD_SYM("RAD:DATA ERROR"), "tls dynamic array is optional but had zero length");
    if (size > maxsize)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT_BS "\\rad14\\dev\\src\\engine\\libs\\network/ctlsstreaminspectorattach.h", 197,
                                          RAD_SYM("RAD:DATA ERROR"), "tls dynamic array size is out of range");
    if (stream.GetPos() + size > stream.GetSize())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT_BS "\\rad14\\dev\\src\\engine\\libs\\network/ctlsstreaminspectorattach.h", 199,
                                          RAD_SYM("RAD:DATA ERROR"), "tls dynamic array size is past the end of the stream");
    const unsigned __int64 end = stream.GetPos() + size;
    while (stream.GetPos() < end) {
        container.Grow();
        RAD_RETURN_ON_ERROR(container.GetLast().Inspect(*this));
    }
    if (stream.GetPos() > end)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT_BS "\\rad14\\dev\\src\\engine\\libs\\network/ctlsstreaminspectorattach.h", 212,
                                          RAD_SYM("RAD:DATA ERROR"), "tls dynamic array overflow");
    return 0;
}
}

namespace NRadEngine {
template <class T0, __int64 N1> int CTlsStreamInspectorAttach::InspectTlsFixedArray(T0 &container, CSymbol64 name) {
    unsigned char *buffer;
    RAD_RETURN_ON_ERROR(Attach(container.Used(), buffer));
    container = T0(buffer, container.Used());
    return 0;
}
}

namespace NRadEngine {
template <class T0, __int64 N1, typename std::enable_if<N1 != 0, int>::type, int> int CTlsStreamInspectorAttach::InspectTlsFixedArray(CArrayView<T0, N1> &container, CSymbol64 name) {
    T0 *buffer;
    RAD_RETURN_ON_ERROR(Attach(container.Used(), buffer));
    container = CArrayView<T0, N1>(buffer);
    return 0;
}
}

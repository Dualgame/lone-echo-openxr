#pragma once

#include <type_traits>
#include "engine/libs/io/cbinarystreaminspectorattach.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/inspect.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/error/errormacros.h"
namespace NRadEngine {
template <__int64 N> class CBinaryStreamInspectorWrite;
template <> class CBinaryStreamInspectorWrite<1> : public CBinaryStreamInspector<1> {
public:
    class CFirstPassInspector;
    class CSecondPassInspector;
    CBinaryStreamInspectorWrite(CStream &s) : CBinaryStreamInspector<1>(s) {}
    template <class T> int Inspect(CFlagsT<T, 1> &value, CSymbol64 name) { return Inspect(value.Flags(0), name); }
    template <class T> int Inspect(T &item, CSymbol64 name, void * = 0);
    template <class T> int Inspect(const T &item, CSymbol64 name) { return Inspect(const_cast<T &>(item), name); }
    int Inspect(unsigned int &value, CSymbol64) { return Write(sizeof(value), (const char *)&value); }
    int Inspect(unsigned __int64 &value, CSymbol64) { return Write(sizeof(value), (const char *)&value); }
    int Inspect(CSymbol64 &value, CSymbol64) { return Write(sizeof(value), (const char *)&value); }
    template <unsigned __int64 N> int Inspect(SPad<N> &value, CSymbol64) { return Write(N, (const char *)&value); }
};
class CBinaryStreamInspectorWrite<1>::CFirstPassInspector {
public:
    CBinaryStreamInspectorWrite<1> &parent;
    CFirstPassInspector(CBinaryStreamInspectorWrite<1> &p) : parent(p) {}
    template <class T> int Inspect(T &value, CSymbol64 name, void * = 0);
    template <class T> int Inspect(CFlagsT<T, 1> &value, CSymbol64 name) { return parent.Inspect(value, name); }
    template <unsigned __int64 N> int Inspect(SPad<N> &value, CSymbol64 name) { return parent.Inspect(value, name); }
    template <int N, class T> int Inspect(T *const &value, CSymbol64 name, void * = 0) {
        if (N == 1)
            return parent.Write(sizeof(value), (const char *)&value);
        SPad<8> pad(0);
        return parent.Inspect(pad, name);
    }
    int Inspect(unsigned int &value, CSymbol64 name) { return parent.Inspect(value, name); }
    int Inspect(unsigned __int64 &value, CSymbol64 name) { return parent.Inspect(value, name); }
    int Inspect(CSymbol64 &value, CSymbol64 name) { return parent.Inspect(value, name); }
};
class CBinaryStreamInspectorWrite<1>::CSecondPassInspector {
public:
    class CArrayWriter {
    public:
        CBinaryStreamInspectorWrite<1> &inspector;
        CArrayWriter(CBinaryStreamInspectorWrite<1> &i) : inspector(i) {}
        int Write(unsigned __int64 count, unsigned int *items) { return inspector.Write(count * sizeof(*items), (const char *)items); }
        int Write(unsigned __int64 count, CSymbol64 *items) { return inspector.Write(count * sizeof(*items), (const char *)items); }
        template <class T> int Write(unsigned __int64 count, T *items, typename std::enable_if<!std::is_trivially_copyable<T>::value>::type * = 0) {
            CFirstPassInspector firstpass(inspector);
            for (unsigned __int64 i = 0; i < count; ++i)
                RAD_RETURN_ON_ERROR(NRadEngine::Inspect(firstpass, items[i], RAD_SYM("items[i]")));
            CSecondPassInspector secondpass(inspector);
            for (unsigned __int64 i = 0; i < count; ++i)
                RAD_RETURN_ON_ERROR(NRadEngine::Inspect(secondpass, items[i], RAD_SYM("items[i]")));
            return 0;
        }
        template <class T> int Write(unsigned __int64 count, T *items, typename std::enable_if<std::is_trivially_copyable<T>::value>::type * = 0) {
            RAD_RETURN_ON_ERROR(inspector.Write(count * sizeof(T), (const char *)items));
            CSecondPassInspector secondpass(inspector);
            for (unsigned __int64 i = 0; i < count; ++i)
                RAD_RETURN_ON_ERROR(NRadEngine::Inspect(secondpass, items[i], RAD_SYM("items[i]")));
            return 0;
        }
    };
    CBinaryStreamInspectorWrite<1> &parent;
    CSecondPassInspector(CBinaryStreamInspectorWrite<1> &p) : parent(p) {}
    template <class T> int Inspect(CFlagsT<T, 1> &, CSymbol64) { return 0; }
    template <unsigned __int64 N> int Inspect(SPad<N> &, CSymbol64) { return 0; }
    template <int N, class T> int Inspect(T *const &, CSymbol64, void * = 0) { return 0; }
    template <class T> int Inspect(CTable<T> &table, CSymbol64) { return InspectTable(table); }
    template <class T> int Inspect(CSet<T, CTable> &table, CSymbol64) { return InspectTable(table); }
    int Inspect(unsigned int &, CSymbol64) { return 0; }
    template <class T> int Inspect(CTableXT<T> &table, CSymbol64) { return InspectTable(table); }
    int Inspect(unsigned __int64 &, CSymbol64) { return 0; }
    template <class K, class V> int Inspect(CMap<K, V> &table, CSymbol64) { return InspectTable(table); }
    int Inspect(CSymbol64 &, CSymbol64) { return 0; }
    template <class T> int Inspect(T &item, CSymbol64, void * = 0) { return item.Inspect(*this); }
    template <class T> int InspectTable(T &table) {
        RAD_RETURN_ON_ERROR(table.Inspect(*this));
        if (table.Used() == 0)
            return 0;
        CArrayWriter writer(parent);
        return writer.Write(table.Used(), table.GetEntry(0));
    }
};
template <class T> int CBinaryStreamInspectorWrite<1>::Inspect(T &item, CSymbol64, void *) {
    CFirstPassInspector firstpass(*this);
    RAD_RETURN_ON_ERROR(NRadEngine::Inspect(firstpass, item, RAD_SYM("item")));
    CSecondPassInspector secondpass(*this);
    return NRadEngine::Inspect(secondpass, item, RAD_SYM("item"));
}
}

#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
template <class T> int CBinaryStreamInspectorWrite<1>::CFirstPassInspector::Inspect(T &value, CSymbol64 name, void *) {
    const unsigned __int64 startpos = parent.stream.GetPos();
    RAD_RETURN_ON_ERROR(value.Inspect(*this));
    const unsigned __int64 expectedsize = sizeof(T);
    const unsigned __int64 inspectedsize = parent.stream.GetPos() - startpos;
    if (inspectedsize != expectedsize) {
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT_BS "\\rad14\\dev\\src\\engine\\libs\\io/cbinarystreaminspectorwrite.h", 75, RAD_SYM("RAD:CODE ERROR"),
                                          "Expected size of '%s' (%llu) doesn't match inspected size (%llu)", name.String(), expectedsize, inspectedsize);
    }
    return 0;
}
}

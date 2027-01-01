#pragma once

#include <type_traits>
#include "engine/libs/io/cbinarystreaminspectorattach.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/inspect.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/error/errormacros.h"
namespace NRadEngine {
template <__int64 N> class CBinaryStreamInspectorRead;
template <> class CBinaryStreamInspectorRead<1> : public CBinaryStreamInspector<1> {
public:
    class CFirstPassInspector;
    class CSecondPassInspector;
    CBinaryStreamInspectorRead(CStream &s) : CBinaryStreamInspector<1>(s) {}
    template <class T> int Inspect(CFlagsT<T, 1> &value, CSymbol64 name) { return Inspect(value.Flags(0), name); }
    template <class T> int Inspect(T &item, CSymbol64 name, void * = 0);
    int Inspect(unsigned int &value, CSymbol64) { return Read(sizeof(value), (char *)&value); }
    int Inspect(unsigned __int64 &value, CSymbol64) { return Read(sizeof(value), (char *)&value); }
    int Inspect(CSymbol64 &value, CSymbol64) { return Read(sizeof(value), (char *)&value); }
    template <unsigned __int64 N> int Inspect(SPad<N> &value, CSymbol64) {
        value = SPad<N>(0);
        return stream.SetPos(CStream::eFromCurrent, N);
    }
};
class CBinaryStreamInspectorRead<1>::CFirstPassInspector {
public:
    CBinaryStreamInspectorRead<1> &parent;
    CFirstPassInspector(CBinaryStreamInspectorRead<1> &p) : parent(p) {}
    template <class T> int Inspect(CFlagsT<T, 1> &value, CSymbol64 name) { return parent.Inspect(value, name); }
    template <unsigned __int64 N> int Inspect(SPad<N> &value, CSymbol64 name) { return parent.Inspect(value, name); }
    template <class T> int Inspect(T &item, CSymbol64, void * = 0) { return item.Inspect(*this); }
    template <int N, class T> int Inspect(T *&value, CSymbol64 name, void * = 0) {
        if (N == 1)
            return parent.Read(sizeof(value), (char *)&value);
        SPad<8> pad(0);
        return parent.Inspect(pad, name);
    }
    int Inspect(unsigned int &value, CSymbol64 name) { return parent.Inspect(value, name); }
    int Inspect(unsigned __int64 &value, CSymbol64 name) { return parent.Inspect(value, name); }
    int Inspect(CSymbol64 &value, CSymbol64 name) { return parent.Inspect(value, name); }
};
class CBinaryStreamInspectorRead<1>::CSecondPassInspector {
public:
    class CArrayReader {
    public:
        CBinaryStreamInspectorRead<1> &inspector;
        CArrayReader(CBinaryStreamInspectorRead<1> &i) : inspector(i) {}
        int Read(unsigned __int64 count, unsigned int *items) { return inspector.Read(count * sizeof(*items), (char *)items); }
        int Read(unsigned __int64 count, CSymbol64 *items) { return inspector.Read(count * sizeof(*items), (char *)items); }
        template <class T> int Read(unsigned __int64 count, T *items, typename std::enable_if<!std::is_trivially_copyable<T>::value>::type * = 0) {
            CFirstPassInspector firstpass(inspector);
            for (unsigned __int64 i = 0; i < count; ++i)
                RAD_RETURN_ON_ERROR(NRadEngine::Inspect(firstpass, items[i], RAD_SYM("items[i]")));
            CSecondPassInspector secondpass(inspector);
            for (unsigned __int64 i = 0; i < count; ++i)
                RAD_RETURN_ON_ERROR(NRadEngine::Inspect(secondpass, items[i], RAD_SYM("items[i]")));
            return 0;
        }
        template <class T> int Read(unsigned __int64 count, T *items, typename std::enable_if<std::is_trivially_copyable<T>::value>::type * = 0) {
            RAD_RETURN_ON_ERROR(inspector.Read(count * sizeof(T), (char *)items));
            CSecondPassInspector secondpass(inspector);
            for (unsigned __int64 i = 0; i < count; ++i)
                RAD_RETURN_ON_ERROR(NRadEngine::Inspect(secondpass, items[i], RAD_SYM("items[i]")));
            return 0;
        }
    };
    CBinaryStreamInspectorRead<1> &parent;
    CSecondPassInspector(CBinaryStreamInspectorRead<1> &p) : parent(p) {}
    template <int N, class T> int Inspect(T *&, CSymbol64, void * = 0) { return 0; }
    template <class T> int Inspect(CFlagsT<T, 1> &, CSymbol64) { return 0; }
    template <unsigned __int64 N> int Inspect(SPad<N> &, CSymbol64) { return 0; }
    template <class T> int Inspect(CTable<T> &table, CSymbol64) { return InspectTable(table); }
    int Inspect(unsigned int &, CSymbol64) { return 0; }
    template <class T> int Inspect(CTableXT<T> &table, CSymbol64) { return InspectTable(table); }
    int Inspect(unsigned __int64 &, CSymbol64) { return 0; }
    template <class T> int Inspect(T &item, CSymbol64, void * = 0) { return item.Inspect(*this); }
    int Inspect(CSymbol64 &, CSymbol64) { return 0; }
    template <class K, class V> int Inspect(CMap<K, V> &table, CSymbol64) { return InspectTable(table); }
protected:
    template <class T> int InspectTable(T &table) {
        RAD_RETURN_ON_ERROR(table.Inspect(*this));
        const unsigned __int64 used = table.Used();
        table.Set_(0, used, used, table.Expansion(), 0, CMemoryContext::CurrentPtr());
        if (used == 0)
            return 0;
        table.CMemBlockA<0>::Resize(used * sizeof(*table.GetEntry(0)), 0);
        CArrayReader reader(parent);
        return reader.Read(table.Used(), table.GetEntry(0));
    }
};
template <class T> int CBinaryStreamInspectorRead<1>::Inspect(T &item, CSymbol64, void *) {
    CFirstPassInspector firstpass(*this);
    RAD_RETURN_ON_ERROR(NRadEngine::Inspect(firstpass, item, RAD_SYM("item")));
    CSecondPassInspector secondpass(*this);
    return NRadEngine::Inspect(secondpass, item, RAD_SYM("item"));
}
}

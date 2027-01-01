#pragma once
#include <utility>
#include "containers/cmemparms.h"
#include "containers/cmemblock.h"
#include "essentials/padding.h"
#include "essentials/utils.h"
#ifndef RAD_ERRORMACROS_TRACE_SCOPES
#define RAD_ERRORMACROS_TRACE_ONLY
#include "error/errormacros.h"
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
#undef RAD_ERRORMACROS_TRACE_ONLY
#endif

namespace NRadEngine {

class CSerializer;
class CStream;

template <class T, int A> class CTableA : public CMemBlockTA<T, A> {
public:
    unsigned __int64 expand;
    unsigned __int64 iallocated;
    unsigned __int64 iused;
    CFlagsT<unsigned int, 1> flags;
    SPad<4> padding;
    enum { eFixedMemory = 1, eReadOnly = 2 };
    CTableA(unsigned __int64 prealloc, unsigned __int64 expand_, CAllocator *a)
        : CMemBlockTA<T, A>(prealloc, a), expand(expand_), iallocated(prealloc), iused(0), flags(0), padding(0) {}
    CTableA(const CMemParmsT<unsigned __int64> &p = CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()))
        : CMemBlockTA<T, A>(p.Prealloc(), p.Allocator()), expand(p.ExpandF()), iallocated(p.Prealloc()), iused(0), flags(0), padding(0) {}
    CTableA(void *newmem, unsigned __int64 count) : CMemBlockTA<T, A>(0, 0), flags(0), padding(0) { SetExternalFixed(newmem, count); }
    CTableA(const CTableA &rhs)
        : CMemBlockTA<T, A>(rhs), expand(rhs.expand), iallocated(rhs.iallocated), iused(rhs.iused), flags(0), padding(0) {}
    CTableA(CTableA &&rhs)
        : CMemBlockTA<T, A>(static_cast<CMemBlockTA<T, A> &&>(rhs)), expand(rhs.expand), iallocated(rhs.iallocated), iused(rhs.iused), flags(rhs.flags), padding(0) {
        rhs.expand = 0;
        rhs.iallocated = 0;
        rhs.iused = 0;
        rhs.flags = 0;
    }
    ~CTableA() {
        if (flags.True(eReadOnly) || flags.True(eFixedMemory))
            CMemBlockA<A>::Detach();
    }
    unsigned int Full() const { return iused == iallocated; }
    CTableA &operator=(const CTableA &rhs) {
        if (this != &rhs) {
            CMemBlockTA<T, A>::operator=(rhs);
            expand = rhs.expand;
            iallocated = rhs.iallocated;
            iused = rhs.iused;
        }
        return *this;
    }
    CTableA &operator=(CTableA &&rhs) {
        CMemBlockTA<T, A>::operator=(std::move(rhs));
        expand = rhs.expand;
        iallocated = rhs.iallocated;
        iused = rhs.iused;
        flags = rhs.flags;
        rhs.expand = 0;
        rhs.iallocated = 0;
        rhs.iused = 0;
        rhs.flags = 0;
        return *this;
    }
protected:
    T *Item_(unsigned __int64 i) const { return (T *)this->mem + i; }
public:
    unsigned __int64 Expansion() const { return expand; }
    void SetExpansion(unsigned __int64 e) { expand = e; }
    unsigned __int64 Used() const { return iused; }
    void Set_(void *newmem, unsigned __int64 used, unsigned __int64 allocated, unsigned __int64 expansion, unsigned int newflags, CAllocator *_allocator) {
        const unsigned __int64 bytes = newmem ? allocated * sizeof(T) : 0;
        CMemBlockA<A>::Set_(newmem, bytes, _allocator);
        iused = used;
        iallocated = allocated;
        expand = expansion;
        const CFlagsT<unsigned int, 1> fl(newflags);
        flags = fl;
    }
    unsigned __int64 Count() const { return iused; }
    unsigned __int64 EntrySize() const { return sizeof(T); }
    unsigned __int64 UsedSize() const { return iused * sizeof(T); }
    unsigned __int64 Allocated() const { return iallocated; }
    unsigned __int64 Last() const { RAD_ASSERT(iused > 0); return iused - 1; }
    T &operator[](unsigned __int64 i) const { RAD_ASSERT(i < iused); RAD_ASSERT(Item_(i)); return *Item_(i); }
    T *GetEntry(unsigned __int64 i) const { RAD_ASSERT(i < iused); return Item_(i); }
    T *begin() { if (iused == 0) return 0; return Item_(0); }
    T *end() { if (iused == 0) return 0; return Item_(iused); }
    const T *begin() const { if (iused == 0) return 0; return Item_(0); }
    const T *end() const { if (iused == 0) return 0; return Item_(iused); }
    void CopyEntry(unsigned __int64 i, T &entry) const { entry = *Item_(i); }
    T &GetLast() const { RAD_ASSERT(iused > 0); return *Item_(iused - 1); }
    void SetEntry(unsigned __int64 index, const T *entry) const { RAD_ASSERT(entry); RAD_ASSERT(index < iused); RAD_ASSERT(flags.False(eReadOnly)); *Item_(index) = *entry; }
    void SetEntry(unsigned __int64 index, const T *entries, unsigned __int64 count) const;
    void SetEntry(unsigned __int64 i, const T &entry, unsigned __int64 count) const { SetEntry(i, &entry, count); }
    void SetAllEntries(const T &entry) const { SetEntry(0, &entry, iused); }
    void Grow() {
        RAD_ASSERT(flags.False(eReadOnly));
        if (iused >= iallocated) {
            RAD_ASSERT(expand > 0);
            RAD_ASSERT(iused == iallocated);
            RAD_ASSERT(flags.False(eFixedMemory));
            unsigned __int64 toexpand = CMath::Max(expand, iallocated);
            CMemBlockA<A>::Resize((iallocated + toexpand) * sizeof(T), 1);
            iallocated += toexpand;
        }
        ++iused;
    }
    void Grow(const T *entry);
    void Grow(const T &entry) { Grow(&entry); }
    unsigned __int64 GrowBy(unsigned __int64 count) {
        if (iused + count > iallocated) {
            unsigned __int64 toexpand = CMath::Max(iallocated, CMath::Max(expand, count));
            CMemBlockA<A>::Resize((iallocated + toexpand) * sizeof(T), 0);
            iallocated += toexpand;
        }
        unsigned __int64 at = iused;
        iused = at + count;
        return at;
    }
    void Grow(const T &entry, unsigned __int64 count) {
        Grow(&entry, count);
    }
    void Grow(const T *entries, unsigned __int64 count);
    unsigned __int64 Unused() const { return iallocated - iused; }
    void GrowAll(const T *entries = 0) { Grow(entries, Unused()); }
    void GrowAll(const T &entry) { Grow(&entry, Unused()); }
    void Insert(unsigned __int64 at, const T *entries, unsigned __int64 count = 1);
    void Insert(unsigned __int64 at, const T &entry, unsigned __int64 count = 1) { Insert(at, &entry, count); }
    void Remove(unsigned __int64 at, unsigned __int64 count = 1);
    void RemoveLast() {
        RAD_ASSERT(flags.False(eReadOnly));
        if (iused > 0)
            --iused;
    }
    void RemoveAll() { RAD_ASSERT(flags.False(eReadOnly)); iused = 0; }
    void SetUsed(unsigned __int64 used, unsigned int zero = 0) {
        RAD_ASSERT(used <= iallocated);
        iused = used;
        if (zero)
            ZeroAllUsed();
    }
    void ZeroAllUsed() { RAD_ASSERT(flags.False(eReadOnly)); if (iused > 0) CMemory::Fill(GetEntry(0), 0, iused * sizeof(T)); }
    void Reset() {
        if (flags.True(eReadOnly) || flags.True(eFixedMemory)) {
            CMemBlockA<A>::Detach();
            iallocated = 0;
            iused = 0;
            flags.Clear(3);
        } else {
            RemoveAll();
            Optimize();
        }
    }
    void Setup(const CMemParmsT<unsigned __int64> &p) {
        if (flags.True(eReadOnly) || flags.True(eFixedMemory)) {
            CMemBlockA<A>::Detach();
            flags.Clear(3);
        } else {
            CMemBlockA<A>::Destructor_();
        }
        CMemBlockA<A>::SetAllocator(*p.Allocator());
        CMemBlockA<A>::Constructor_(p.Prealloc() * sizeof(T));
        iallocated = p.Prealloc();
        iused = 0;
        SetExpansion(p.ExpandF());
    }
    void Reset(unsigned __int64 preused, unsigned __int64 prealloc) {
        prealloc = CMath::Max(preused, prealloc);
        if (flags.True(eReadOnly) || flags.True(eFixedMemory)) {
            RAD_ASSERT(prealloc == 0);
            CMemBlockA<A>::Detach();
            iallocated = 0;
            iused = 0;
            flags.Clear(3);
        } else {
            RemoveAll();
            if (prealloc) {
                const unsigned __int64 pexpand = expand;
                expand = 1;
                Grow((const T *)0, prealloc);
                expand = pexpand;
                iused = prealloc;
                Optimize();
                iused = preused;
            } else {
                Optimize();
            }
        }
    }
    void Transfer(CTableA &rhs) {
        expand = rhs.expand;
        iallocated = rhs.iallocated;
        iused = rhs.iused;
        flags.SetFlags(rhs.flags.Flags());
        CMemBlockA<A>::Transfer(rhs);
        rhs.Detach();
    }
    void Detach() {
        flags.Clear(3);
        iused = 0;
        iallocated = 0;
        CMemBlockA<A>::Detach();
    }
    void Reserve(unsigned __int64 n);
    int Serialize(CSerializer &serializer);
    template <class C> void Append(const C &other);
    unsigned int ExternalFixed() const { return flags.True(eFixedMemory); }
    unsigned int Empty() const { return iused == 0; }
    void Swap(CTableA &o) {
        CMemBlockA<A>::Swap(o);
        const unsigned __int64 e = o.expand;
        const unsigned __int64 a = o.iallocated;
        const unsigned __int64 u = o.iused;
        const unsigned int f = o.flags.Flags();
        o.expand = this->expand;
        o.iallocated = iallocated;
        o.iused = iused;
        o.flags.SetFlags(flags.Flags());
        this->expand = e;
        iallocated = a;
        iused = u;
        flags.SetFlags(f);
    }
    void SwapEntries(unsigned __int64 a, unsigned __int64 b) const;
    void SetExternalReadOnly(const void *newmem, unsigned __int64 count) {
        Reset();
        CMemBlockA<A>::Attach((void *)newmem, count * sizeof(T));
        iallocated = count;
        iused = count;
        flags.Set(eReadOnly);
    }
    void SetExternalFixed(void *newmem, unsigned __int64 count) {
        Reset();
        CMemBlockA<A>::Attach(newmem, count * sizeof(T));
        iallocated = count;
        SetExpansion(0);
        flags.Set(eFixedMemory);
    }
    unsigned __int64 Optimize();
    template <class C = T> void Sort() {
        RAD_ASSERT(flags.False(eReadOnly));
        if (!iused)
            return;
        NRadEngine::Sort<C, T, T *>(Item_(0), iused);
    }
    int AttachToStream(CStream &s);
    int ReadFromStream(CStream &stream);
    int WriteToStream(CStream &stream) const;
    template <class F> void Sort(const F &comparefn) {
        RAD_ASSERT(flags.False(eReadOnly));
        if (iused)
            NRadEngine::Sort<F, T, T *>((T *)this->mem, iused, comparefn);
    }
    template <class K> unsigned __int64 BinarySearch(const K &key) const;
    template <class T2, class K> unsigned __int64 BinarySearch(const K &key) const;
    template <class T2, class K> unsigned int BinarySearch(const K &key, unsigned __int64 &index) const;
    template <class K> unsigned int BinarySearch(const K &key, unsigned __int64 &index) const;
    template <class F, class K> unsigned int BinarySearch(const K &key, unsigned __int64 &index, const F &comparefn) const;
};

template <class T, int A> void CTableA<T, A>::SetEntry(unsigned __int64 index, const T *entries, unsigned __int64 count) const {
    RAD_ASSERT(entries);
    RAD_ASSERT(flags.False(eReadOnly));
    unsigned __int64 end = CMath::Min(index + count, iused);
    for (; index < end; ++index)
        *Item_(index) = *entries;
}
template <class T, int A> void CTableA<T, A>::SwapEntries(unsigned __int64 a, unsigned __int64 b) const {
    RAD_ASSERT(flags.False(eReadOnly));
    T *t0 = GetEntry(a);
    T *t1 = GetEntry(b);
    T t = *t0;
    *t0 = *t1;
    *t1 = t;
}
template <class T, int A> void CTableA<T, A>::Grow(const T *entry) {
    Grow();
    if (entry)
        SetEntry(Last(), entry);
}
template <class T, int A> void CTableA<T, A>::Grow(const T *entries, unsigned __int64 count) {
    if (count) {
        RAD_ASSERT(flags.False(eReadOnly));
        if (iused + count > iallocated) {
            RAD_ASSERT(expand > 0);
            RAD_ASSERT(flags.False(eFixedMemory));
            unsigned __int64 toexpand = CMath::Max(iallocated, expand, count);
            CMemBlockA<A>::Resize((iallocated + toexpand) * sizeof(T), 1);
            iallocated += toexpand;
        }
        unsigned __int64 index = iused;
        iused += count;
        if (entries)
            SetEntry(index, entries, count);
    }
}
template <class T, int A> void CTableA<T, A>::Insert(unsigned __int64 at, const T *entries, unsigned __int64 count) {
    RAD_ASSERT(flags.False(eReadOnly));
    if (at >= iused) {
        Grow(entries, count);
        return;
    }
    unsigned __int64 moventries = iused - at;
    Grow((const T *)0, count);
    if (moventries > 0)
        CMemory::Move(GetEntry(at + count), GetEntry(at), moventries * sizeof(T));
    if (entries)
        SetEntry(at, entries, count);
}
template <class T, int A> void CTableA<T, A>::Remove(unsigned __int64 at, unsigned __int64 count) {
    RAD_ASSERT(flags.False(eReadOnly));
    if (at >= iused)
        return;
    if (at + count > iused)
        count = iused - at;
    unsigned __int64 moventries = iused - (at + count);
    if (moventries > 0)
        CMemory::Move(GetEntry(at), GetEntry(at + count), moventries * sizeof(T));
    iused -= count;
}
template <class T, int A> void CTableA<T, A>::Reserve(unsigned __int64 n) {
    unsigned __int64 used = iused;
    Grow((const T *)0, n);
    iused = used;
}
template <class T, int A> template <class C> void CTableA<T, A>::Append(const C &other) {
    Reserve(other.Used());
    const unsigned __int64 used = other.Used();
    for (unsigned __int64 i = 0; i < used; ++i)
        Grow(other[i]);
}
template <class T, int A> unsigned __int64 CTableA<T, A>::Optimize() {
    RAD_ASSERT(iused <= iallocated);
    RAD_ASSERT(flags.False(eFixedMemory));
    if (flags.False(eReadOnly)) {
        unsigned __int64 oldsize = this->Size();
        unsigned __int64 newsize = iused * sizeof(T);
        if (newsize < oldsize) {
            CMemBlockA<A>::Resize(newsize, 1);
            iallocated = iused;
            RAD_ASSERT(this->Size() <= oldsize);
            return oldsize - this->Size();
        }
    }
    return 0;
}
template <class T, int A> template <class K> unsigned __int64 CTableA<T, A>::BinarySearch(const K &key) const {
    if (!iused)
        return (unsigned __int64)-1;
    return NRadEngine::BinarySearch<CompareSimpleTypes<T, K>, T *, K>(this->GetEntry(0), iused, key);
}
template <class T, int A> template <class T2, class K> unsigned __int64 CTableA<T, A>::BinarySearch(const K &key) const {
    if (!iused)
        return (unsigned __int64)-1;
    return NRadEngine::BinarySearch<T2, T *, K>(this->GetEntry(0), iused, key);
}
template <class T, int A> template <class T2, class K> unsigned int CTableA<T, A>::BinarySearch(const K &key, unsigned __int64 &index) const {
    if (!iused) {
        index = 0;
        return 0;
    }
    return NRadEngine::BinarySearch<T2, T *, K>(this->GetEntry(0), iused, key, index);
}
template <class T, int A> template <class K> unsigned int CTableA<T, A>::BinarySearch(const K &key, unsigned __int64 &index) const {
    if (!iused) {
        index = 0;
        return 0;
    }
    return NRadEngine::BinarySearch(this->GetEntry(0), iused, key, index);
}
template <class T, int A> template <class F, class K> unsigned int CTableA<T, A>::BinarySearch(const K &key, unsigned __int64 &index, const F &comparefn) const {
    if (!iused) {
        index = 0;
        return 0;
    }
    return NRadEngine::BinarySearch(this->GetEntry(0), iused, key, index, comparefn);
}

template <class T, int A> inline int CTableA<T, A>::AttachToStream(CStream &s) {
    unsigned int tused;
    RAD_RETURN_ON_ERROR(s.Read(sizeof(tused), (char *)&tused, 1));
    const unsigned __int64 padding = DeterminePadding<A>(sizeof(tused));
    if (padding)
        RAD_RETURN_ON_ERROR(s.SetPos(CStream::eFromCurrent, padding));
    if (!tused)
        return 0;
    char *memory = 0;
    RAD_RETURN_ON_ERROR(s.Attach(memory, tused * sizeof(T)));
    RAD_ASSERT(A == 0 || isaligned<unsigned __int64>((unsigned __int64)memory, A));
    SetExternalReadOnly(memory, tused);
    return 0;
}

template <class T> class CTable : public CTableA<T, 0> {
public:
    CTable(const CMemParmsT<unsigned __int64> &p = CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr())) : CTableA<T, 0>(p) {}
    CTable(void *newmem, unsigned __int64 count) : CTableA<T, 0>(newmem, count) {}
    CTable(CTable &&rhs) : CTableA<T, 0>(std::move(rhs)) {}
    CTable(const CTable &rhs) : CTableA<T, 0>(rhs) {}
    CTable &operator=(const CTable &rhs) { CTableA<T, 0>::operator=(rhs); return *this; }
    CTable &operator=(CTable &&rhs) { CTableA<T, 0>::operator=(std::move(rhs)); return *this; }
    template <class I> int Inspect(I &inspector);
    void Swap(CTable &rhs) { CTableA<T, 0>::Swap(rhs); }
    void Transfer(CTable &rhs) { CTableA<T, 0>::Transfer(rhs); }
};

}

#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class T> template <class I> int CTable<T>::Inspect(I &inspector) {
    RAD_INSPECT_REPORT_AS(this->mem, "mem");
    RAD_INSPECT_REPORT_AS(this->size, "size");
    RAD_INSPECT_REPORT_AS(this->allocator, "allocator");
    RAD_INSPECT_REPORT_AS(this->expand, "expand");
    RAD_INSPECT_REPORT_AS(this->iallocated, "iallocated");
    RAD_INSPECT_REPORT_AS(this->iused, "iused");
    RAD_INSPECT_REPORT_AS(this->flags, "flags");
    RAD_INSPECT_REPORT_AS(this->padding, "padding");
    return 0;
}
}

#include "essentials/cstream.h"
#include "io/serialize.h"
#include "essentials/safecast.h"
namespace NRadEngine {
template <class T, int A> int CTableA<T, A>::Serialize(CSerializer &serializer) {
    unsigned int tused = uint32_(Used());
    RAD_RETURN_ON_ERROR(SerializeArraySize(serializer, tused));
    if (tused == 0) {
        if (serializer.SerializeMode() == CSerializer::eRead || serializer.SerializeMode() == CSerializer::eAttach)
            Reset();
        return 0;
    }
    if (serializer.SerializeMode() == CSerializer::eRead) {
        RemoveAll();
        unsigned __int64 oldexp = expand;
        expand = 1;
        Grow((const T *)0, tused);
        expand = oldexp;
    }
    if (serializer.SerializeMode() == CSerializer::eAttach) {
        if (serializer.BulkSerialize()) {
            T *ptr = 0;
            RAD_RETURN_ON_ERROR(SerializeArray(serializer, tused, ptr));
            SetExternalReadOnly(ptr, tused);
            return 0;
        }
        RemoveAll();
        unsigned __int64 oldexp = expand;
        expand = 1;
        Grow((const T *)0, tused);
        expand = oldexp;
    }
    T *ptr = GetEntry(0);
    return SerializeArray(serializer, tused, ptr);
}
template <class T, int A> int CTableA<T, A>::WriteToStream(CStream &stream) const {
    unsigned int tused = (unsigned int)iused;
    RAD_RETURN_ON_ERROR(stream.Write(sizeof(tused), (const char *)&tused));
    if (tused == 0)
        return 0;
    return stream.Write(Used() * sizeof(T), this->GetString());
}
template <class T, int A> int CTableA<T, A>::ReadFromStream(CStream &stream) {
    unsigned int tused;
    RAD_RETURN_ON_ERROR(stream.Read(sizeof(tused), (char *)&tused, 1));
    unsigned __int64 expand = Expansion();
    if (expand) {
        SetExpansion(1);
        RemoveAll();
        Grow((const T *)0, tused);
        Optimize();
        SetExpansion(expand);
    } else {
        SetUsed(tused, 0);
    }
    if (tused == 0)
        return 0;
    return stream.Read(tused * sizeof(T), (char *)this->mem, 1);
}
}
#include "engine/libs/essentials/cstream.h"
#include "engine/libs/error/errormacros.h"
namespace NRadEngine {
inline void SwapBytes_(unsigned int &x) { BFlip_XU(x); }
inline void SwapBytes_(char &) {}
template <class T, int A> int SerializeToStream(const CTableA<T, A> &table, CStream &stream, unsigned int flags);  // clang binds at the definition
template <class T> int SerializeToStream(const CTable<T> &table, CStream &stream, unsigned int flags);
template <class T, int A> int SerializeFromStream(CTableA<T, A> &table, CStream &stream, unsigned int flags);
template <class T> int SerializeFromStream(CTable<T> &table, CStream &stream, unsigned int flags);
template <class T> int SerializeToStream(const T &t, CStream &stream, unsigned int flags)
{
    if (flags) {
        T flipped = t;
        SwapBytes_(flipped);
        RAD_RETURN_ON_ERROR(stream.Write(sizeof(T), (const char *)&flipped));
    } else {
        RAD_RETURN_ON_ERROR(stream.Write(sizeof(T), (const char *)&t));
    }
    return 0;
}
template <class T, int A> int SerializeToStream(const CTableA<T, A> &table, CStream &stream, unsigned int flags)
{
    RAD_RETURN_ON_ERROR(SerializeToStream((unsigned int)table.Used(), stream, flags));
    const unsigned __int64 padding = DeterminePadding<A>(sizeof(unsigned int));
    if (padding > 0)
        RAD_RETURN_ON_ERROR(stream.SetPos(CStream::eFromCurrent, padding));
    if (flags && sizeof(T) != 1) {
        for (unsigned __int64 i = 0; i < table.Used(); ++i)
            RAD_RETURN_ON_ERROR(SerializeToStream(table[i], stream, flags));
        return 0;
    }
    return stream.Write(table.Used() * sizeof(T), table.GetString());
}
template <class T> int SerializeToStream(const CTable<T> &table, CStream &stream, unsigned int flags)
{
    return SerializeToStream(static_cast<const CTableA<T, 0> &>(table), stream, flags);
}
}
namespace NRadEngine {
template <class T> int SerializeFromStream(T &t, CStream &stream, unsigned int flags)
{
    RAD_CHECK(stream.Read(sizeof(T), (char *)&t, 1));
    if (flags)
        BFlip_XU(t);
    return 0;
}
template <class T, int A> int SerializeFromStream(CTableA<T, A> &table, CStream &stream, unsigned int flags)
{
    unsigned int tused;
    RAD_CHECK(SerializeFromStream(tused, stream, flags));
    const unsigned __int64 nused = tused;
    table.RemoveAll();
    table.Reset(nused, 0);
    return stream.Read(tused * sizeof(T), (char *)table.Get(), 1);
}
template <class T> int SerializeFromStream(CTable<T> &table, CStream &stream, unsigned int flags)
{
    return SerializeFromStream(static_cast<CTableA<T, 0> &>(table), stream, flags);
}
}

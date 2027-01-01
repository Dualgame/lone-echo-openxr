#pragma once

#include "containers/cflags.h"
#include "containers/cpair.h"
#include "error/errormacros.h"
#include "essentials/cmemory.h"
#include "io/cnullserializer.h"
#include "io/cserializer.h"
namespace NRadEngine {
class C3Vector;
class C4Vector;
class COBB;
class CRange;
class CSphere;
class CTransfQ;
class CTransfQS;
class C2Vector;
class C3iVector;
class C33Matrix;
class C34Matrix;
class C44Matrix;
class CQuaternion;
class CiRange;
class CBox;
class CHalf;
class C2HVector;
class C3HVector;
class C4HVector;
class CSoundSymbol;
int Serialize(CSerializer &, C3Vector &);
int Serialize(CSerializer &, C4Vector &);
int Serialize(CSerializer &, COBB &);
int Serialize(CSerializer &, CRange &);
int Serialize(CSerializer &, CTransfQ &);
int Serialize(CSerializer &, CSphere &);
int Serialize(CSerializer &, C2Vector &);
int Serialize(CSerializer &, C3iVector &);
int Serialize(CSerializer &, C33Matrix &);
int Serialize(CSerializer &, C34Matrix &);
int Serialize(CSerializer &, C44Matrix &);
int Serialize(CSerializer &, CQuaternion &);
int Serialize(CSerializer &, CTransfQS &);
int Serialize(CSerializer &, CiRange &);
int Serialize(CSerializer &, CBox &);
int Serialize(CSerializer &, CHalf &);
int Serialize(CSerializer &, C2HVector &);
int Serialize(CSerializer &, C3HVector &);
int Serialize(CSerializer &, C4HVector &);
inline int Serialize(CSerializer &s, float &f) { return s.Serialize(f); }
inline int Serialize(CSerializer &s, int &v) { return s.Serialize(v); }
inline int Serialize(CSerializer &s, unsigned int &v) { return s.Serialize(v); }
inline int Serialize(CSerializer &s, unsigned __int64 &v) { return s.Serialize(v); }
inline int Serialize(CSerializer &s, __int64 &v) { return s.Serialize(v); }
inline int Serialize(CSerializer &s, unsigned short &v) { return s.Serialize(v); }
inline int Serialize(CSerializer &s, unsigned char &v) { return s.Serialize(v); }
inline int Serialize(CSerializer &s, CSoundSymbol &v) { return s.Serialize(v); }
inline int Serialize(CSerializer &s, CSymbol64 &v) { return s.Serialize(v); }
template <class T> int Serialize(CSerializer &s, T &item) { return item.Serialize(s); }
inline int SerializeArraySize(CSerializer &s, unsigned int &size) { return s.SerializeArraySize(size); }
inline int SerializeArray(CSerializer &s, unsigned __int64 size, char *&data) { return s.Serialize(size, data); }
template <class T> int SerializeItem(CSerializer &s, T &item, CSymbol64 name) {
    CSerializerContext context(&s, name);
    return Serialize(s, item);
}

template <class T> int SerializePad(CSerializer &serializer, T &padding, const char *name, const char *file, int line) {
    RAD_RETURN_ON_ERROR(serializer.SerializePad(sizeof(T)));
    const unsigned int iswriting = serializer.SerializeMode() == CSerializer::eWrite;
    RAD_ASSERT(!iswriting || padding == T(0));
    if (!iswriting)
        padding = T(0);
    return 0;
}

template <class T, unsigned __int64 N> int SerializeItemArray(CSerializer &serializer, unsigned __int64 num, T (&items)[N], CSymbol64 name) {
    CSerializerContext context(&serializer, name);
    RAD_ASSERT(num <= N);
    RAD_ASSERT(serializer.SerializeMode() != CSerializer::eAttach);
    T *ptr = items;
    return SerializeArray(serializer, num, ptr);
}

inline int SerializePadSize(CSerializer &serializer, unsigned __int64 size, void *paddingaddr, const char *, int) {
    if (size == 0)
        return 0;
    RAD_RETURN_ON_ERROR(serializer.SerializePad(size));
    if (serializer.SerializeMode() != CSerializer::eWrite)
        CMemory::Fill(paddingaddr, 0, size);
    return 0;
}

template <class A, class B> int Serialize(CSerializer &serializer, CPair<A, B> &pair) {
    char *second = (char *)&pair.second;
    char *first = (char *)&pair.first;
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, pair.first, RAD_SYM("first")));
    unsigned __int64 midsize = second - first - sizeof(A);
    void *mid = first + sizeof(A);
    CMemory::Fill(mid, 0, midsize);
    RAD_RETURN_ON_ERROR(SerializePadSize(serializer, midsize, mid, __FILE__, __LINE__));
    RAD_RETURN_ON_ERROR(SerializeItem(serializer, pair.second, RAD_SYM("second")));
    unsigned __int64 endsize = sizeof(pair) - (second - first + sizeof(B));
    void *end = first + (second - first) + sizeof(B);
    CMemory::Fill(end, 0, endsize);
    RAD_RETURN_ON_ERROR(SerializePadSize(serializer, endsize, end, __FILE__, __LINE__));
    return 0;
}

template <class T> int SerializeArray(CSerializer &serializer, unsigned __int64 count, T *&array) {
    if (serializer.BulkSerialize()) {
        if (serializer.SerializeMode() == CSerializer::eWrite && count > 0) {
            CNullSerializerWrite null;
            RAD_RETURN_ON_ERROR(Serialize(null, array[0]));
        }
        return SerializeArray(serializer, count * sizeof(T), (char *&)array);
    }
    CSerializerArrayIter iter(&serializer);
    for (unsigned __int64 i = 0; i < count; ++i) {
        RAD_RETURN_ON_ERROR(Serialize(serializer, array[i]));
        iter.Advance();
    }
    return 0;
}

template <class T, __int64 N> int Serialize(CSerializer &serializer, CFlagsT<T, N> &flags) {
    if (serializer.BulkSerialize() && serializer.SerializeMode() == CSerializer::eAttach) {
        T *ptr = 0;
        RAD_RETURN_ON_ERROR(SerializeArray(serializer, N, ptr));
        CMemory::Copy(&flags.flags[0], ptr, N * sizeof(T));
        return 0;
    }
    T *ptr = &flags.flags[0];
    return SerializeArray(serializer, N, ptr);
}
template <class T> int SerializeChildItem(CSerializer &serializer, T &item, CSymbol64 parent, CSymbol64 name) {
    CSerializerContext context(&serializer, parent);
    return SerializeItem(serializer, item, name);
}
}

#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
#include "engine/libs/essentials/csymbol64.h"
#include <stdarg.h>
#include "os/csysstring.h"
#include "essentials/cmemory.h"

namespace NRadEngine {

class CSerializer;
#define RAD_CFIXEDSTRING_USED UsedSize
template <unsigned __int64 N> class CFixedStringT {
public:
    char data[N];
protected:
    void InternalCopy(char *__restrict dst, const char *src, unsigned __int64 ssize, unsigned __int64 dsize) {
        RAD_ASSERT(dst != 0);
        RAD_ASSERT(src != 0);
        if (dsize < ssize)
            ssize = dsize;
        CMemory::Move(dst, src, ssize);
        if (dsize > ssize)
            dst[ssize] = 0;
        data[N - 1] = 0;
    }
    void InternalInsert(const char *s, unsigned __int64 strlen, unsigned __int64 index) {
        RAD_ASSERT(s != 0);
        const unsigned __int64 length = RAD_CFIXEDSTRING_USED();
        if (length + strlen < N) {
            const unsigned __int64 numcopy = length - index + 1;
            InternalCopy(data + index + strlen, data + index, numcopy, N - index - strlen);
            InternalCopy(data + index, s, strlen, strlen);
        } else
            RAD_ASSERT(index <= length && Size() > length + strlen);
    }
    void FillPaddingWithZeros() { FillPaddingWithZeros(CSysString::Size(data, N)); }
    void FillPaddingWithZeros(unsigned __int64 length) {
        unsigned __int64 onepastnull = length + 1;
        for (unsigned __int64 i = onepastnull; i < N; ++i)
            data[i] = 0;
    }
public:
    static unsigned __int64 Size() { return N; }
    CFixedStringT() { FillWithZeros(); }
    CFixedStringT(const char *s);
    CFixedStringT(const char *begin, const char *end) { Assign(begin, end); }
    template <unsigned __int64 M> CFixedStringT(const CFixedStringT<M> &s) {
        InternalCopy(data, s.data, s.Length(), N);
        FillPaddingWithZeros();
    }
    void Assign(const char *begin, const char *end) {
        const __int64 numchars = end - begin;
        RAD_ASSERT(numchars >= 0);
        RAD_ASSERT(numchars < N);
        InternalCopy(data, begin, numchars, N);
        FillPaddingWithZeros();
    }
    CSymbol64 ToSymbol(unsigned int record, unsigned int upload) const {
        return CSymbol64(CSymbol64::CalculateSymbolValue(Ascii(), kEmptySymbol, record, ~0ull, upload));
    }
    unsigned __int64 SPrintF(const char *format, ...) {
        RAD_ASSERT(format != 0);
        va_list args;
        va_start(args, format);
        const unsigned __int64 res = CSysString::VSNPrintF(data, N, format, args);
        FillPaddingWithZeros();
        va_end(args);
        return res;
    }
    void Remove(unsigned __int64 index) {
        const unsigned __int64 length = RAD_CFIXEDSTRING_USED();
        if (length && index < length) {
            const unsigned __int64 lencount = length - index;
            if (lencount)
                CMemory::Move(data + index, data + index + 1, lencount);
            FillPaddingWithZeros(length - 1);
        }
    }
    int Serialize(CSerializer &);
    char operator[](unsigned __int64 i) const { RAD_ASSERT(i < N); return data[i]; }
    char &operator[](unsigned __int64 i) { RAD_ASSERT(i < N); return data[i]; }
    CFixedStringT &Append(const char *s, unsigned __int64 n = (unsigned __int64)-1);
    template <unsigned __int64 M> CFixedStringT &Append(const CFixedStringT<M> &s) {
        const unsigned __int64 slen = s.RAD_CFIXEDSTRING_USED();
        const unsigned __int64 len = RAD_CFIXEDSTRING_USED();
        InternalCopy(data + len, s.data, slen, N - len);
        FillPaddingWithZeros();
        return *this;
    }
    CFixedStringT &Append(char val);
    CFixedStringT &operator+=(const char *s) {
        RAD_ASSERT(s != 0);
        return CSysString::RAD_CSYSSTRING_SIZE(s) ? Append(s) : *this;
    }
    CFixedStringT &operator+=(const CFixedStringT &s) {
        return s.Length() ? Append(s.Ascii()) : *this;
    }
    CFixedStringT &operator=(const char *rhs);
    template <unsigned __int64 M> CFixedStringT &operator=(const CFixedStringT<M> &rhs) {
        if (data != rhs.data) {
            InternalCopy(data, rhs.data, M, N);
            FillPaddingWithZeros(M);
        }
        return *this;
    }
    template <unsigned __int64 M> CFixedStringT &operator+=(const CFixedStringT<M> &s) { return s.Length() ? Append(s.Ascii()) : *this; }
    template <unsigned __int64 M> CFixedStringT<N + M> operator+(const CFixedStringT<M> &rhs) const {
        const unsigned __int64 rhslen = rhs.Length();
        CFixedStringT<N + M + 1> newstr(*this);
        return rhslen > 0 ? newstr.Append(rhs.Ascii()) : newstr;
    }
    void Truncate(__int64 pos) {
        const unsigned __int64 length = Length();
        if (pos < 0)
            pos += length;
        if ((unsigned __int64)pos < length) {
            data[pos] = 0;
            FillPaddingWithZeros(pos);
        }
    }
    unsigned __int64 LastIndexOf(char c, unsigned int matchcase = 1, unsigned __int64 start = (unsigned __int64)-1) const {
        return CSysString::LastIndexOf(data, c, matchcase, start);
    }
    unsigned __int64 IndexOf(char c, unsigned int matchcase, unsigned __int64 start) const {
        return CSysString::IndexOf(Ascii(), c, matchcase, start);
    }
    unsigned __int64 IndexOf(const char *str, unsigned int matchcase, unsigned __int64 start) const {
        return CSysString::IndexOf(Ascii(), str, matchcase, start);
    }
    void StripTrailingSpaces();
    void StripLeadingSpaces() {
        unsigned __int64 i;
        for (i = 0; i < N && data[i]; ++i) {
            const char c = data[i];
            if (!(c == ' ' || c == '\t' || c == '\n'))
                break;
        }
        if (i)
            InternalCopy(data, data + i, N - i, N);
    }
    void StripWhitespace() {
        StripLeadingSpaces();
        StripTrailingSpaces();
    }
    void RemoveAll(const char *str, unsigned int matchcase) {
        CSysString::Remove(data, str, matchcase);
        FillPaddingWithZeros();
    }
    CFixedStringT &Insert(const char *s, unsigned __int64 index) {
        RAD_ASSERT(s != 0);
        const unsigned __int64 strlen = CSysString::RAD_CSYSSTRING_SIZE(s);
        InternalInsert(s, strlen, index);
        FillPaddingWithZeros();
        return *this;
    }
    CFixedStringT &Prepend(const char *s) { return Insert(s, 0); }
    void ReplaceAll(char from, char to, unsigned __int64 start = 0, unsigned __int64 count = (unsigned __int64)-1) {
        for (unsigned __int64 i = start; i < N && data[i] && count; ++i)
            if (data[i] == from)
                data[i] = to;
    }
    CFixedStringT &ToLower() {
        CSysString::ToLower(data, N);
        return *this;
    }
    unsigned int IsUInt64(unsigned __int64 base) const { return CSysString::IsUInt64(Ascii(), base); }
    unsigned __int64 ToUInt64(unsigned __int64 base) const { return CSysString::ToUInt64(Ascii(), base); }
    unsigned int StartsWith(const char *s, unsigned int matchcase = 1, unsigned __int64 fromidx = 0) const {
        return CSysString::StartsWith(data, s, matchcase, fromidx);
    }
    unsigned int EndsWith(char c, unsigned int matchcase = 1) const { return CSysString::EndsWith(data, c, matchcase); }
    unsigned int EndsWith(const char *s, unsigned int matchcase = 1) const {
        return CSysString::EndsWith(data, s, matchcase);
    }
    __int64 Compare(const char *s, unsigned int matchcase = 1) const {
        RAD_ASSERT(s != 0);
        return CSysString::Compare(data, s, matchcase, N);
    }
    unsigned int Equal(const char *s, unsigned int matchcase = 1) const { return Compare(s, matchcase) == 0; }
    CFixedStringT SubString(unsigned __int64 start, unsigned __int64 count) const {
        CFixedStringT result;
        CSysString::SubString(Ascii(), Length(), start, count, result.Ascii());
        return result;
    }
    CFixedStringT SubStringUTF8(unsigned __int64 start, unsigned __int64 end) const {
        CFixedStringT result;
        unsigned __int64 n = end - start;
        unsigned int copiedcharacters = 0;
        unsigned int copiedindexoffset = 0;
        unsigned int unicodelength = 0;
        unsigned char *scan = (unsigned char *)Ascii();
        unsigned int index = 0;
        while (*scan) {
            unsigned int advance;
            if (CSysString::IsUTF8ThreeByte(scan)) {
                const unsigned short unicode = CSysString::UTF8ThreeByteDecimal((unsigned char *)data, index);
                RAD_ASSERT(CSysString::IsUTF8ThreeByte(unicode));
                advance = 3;
            } else if (CSysString::IsUTF8TwoByte(scan)) {
                const unsigned short unicode = CSysString::UTF8TwoByteDecimal((unsigned char *)data, index);
                RAD_ASSERT(CSysString::IsUTF8TwoByte(unicode));
                advance = 2;
            } else {
                advance = 1;
            }
            if (unicodelength >= start && copiedcharacters < n) {
                for (unsigned int i = 0; i < advance; ++i)
                    result.data[copiedindexoffset + i] = data[index + i];
                result.data[copiedindexoffset + advance] = 0;
                copiedindexoffset += advance;
                ++copiedcharacters;
            }
            index += advance;
            scan += advance;
            ++unicodelength;
        }
        return result;
    }
    unsigned __int64 VSPrintF(const char *format, va_list args);
    template <class I> int Inspect(I &inspector);
    const char *Ascii() const { return data; }
    char *Ascii() { return data; }
    unsigned __int64 Length() const {
        unsigned __int64 length = CSysString::Length(data, N);
        RAD_ASSERT(length < N);
        return length;
    }
    unsigned __int64 UsedSize() const { return CSysString::Size(data, N); }
    char &Last() {
        const unsigned __int64 len = RAD_CFIXEDSTRING_USED();
        RAD_ASSERT(len >= 1);
        return data[len - 1];
    }
    void Reset() { FillWithZeros(); }
    void FillWithZeros() { CMemory::Fill(data, 0, N); }
};

template <unsigned __int64 N> CFixedStringT<N>::CFixedStringT(const char *s) {
    if (s) {
        InternalCopy(data, s, CSysString::RAD_CSYSSTRING_SIZE(s), N);
        FillPaddingWithZeros();
    } else
        FillWithZeros();
}
template <unsigned __int64 N> CFixedStringT<N> &CFixedStringT<N>::Append(const char *s, unsigned __int64 n) {
    RAD_ASSERT(s != 0);
    const unsigned __int64 strlen = CSysString::RAD_CSYSSTRING_SIZE(s, n);
    const unsigned __int64 mybytesize = CSysString::Size(data, N);
    InternalCopy(data + mybytesize, s, strlen, N - mybytesize);
    FillPaddingWithZeros();
    return *this;
}
template <unsigned __int64 N> CFixedStringT<N> &CFixedStringT<N>::Append(char val) {
    const unsigned __int64 len = RAD_CFIXEDSTRING_USED();
    InternalCopy(data + len, &val, 1, N - len);
    FillPaddingWithZeros(len + 1);
    return *this;
}
template <unsigned __int64 N> CFixedStringT<N> &CFixedStringT<N>::operator=(const char *rhs) {
    if (!rhs)
        FillWithZeros();
    else if ((const char *)this != rhs) {
        const unsigned __int64 len = CSysString::RAD_CSYSSTRING_SIZE(rhs);
        InternalCopy(data, rhs, len, N);
        FillPaddingWithZeros(len);
    }
    return *this;
}
template <unsigned __int64 N> void CFixedStringT<N>::StripTrailingSpaces() {
    unsigned __int64 firstspace = 0;
    unsigned __int64 inspace = 0;
    for (unsigned __int64 i = 0; i < N; ++i) {
        const char c = data[i];
        if (!c)
            break;
        if (c == ' ' || c == '\t' || c == '\n') {
            if (!inspace) {
                inspace = 1;
                firstspace = i;
            }
        } else
            inspace = 0;
    }
    if (inspace)
        Truncate(firstspace);
}

template <unsigned __int64 N> CFixedStringT<N> operator+(const CFixedStringT<N> &lhs, const char *rhs) {
    RAD_ASSERT(rhs != 0);
    const unsigned __int64 rhslen = CSysString::Length(rhs);
    CFixedStringT<N> newstr(lhs);
    if (rhslen > 0)
        newstr.Append(rhs);
    return CFixedStringT<N>(newstr);
}
template <unsigned __int64 N> unsigned __int64 CFixedStringT<N>::VSPrintF(const char *format, va_list args) {
    RAD_ASSERT(format != 0);
    unsigned __int64 res = CSysString::VSNPrintF(data, N, format, args);
    FillPaddingWithZeros();
    return res;
}
template <unsigned __int64 N> inline unsigned int operator==(const CFixedStringT<N> &lhs, const char *rhs) {
    return lhs.Compare(rhs) == 0;
}
template <unsigned __int64 N> inline unsigned int operator!=(const CFixedStringT<N> &a, const CFixedStringT<N> &b) { return a.Compare(b.Ascii(), 1) != 0; }
template <unsigned __int64 N> inline unsigned int operator!=(const CFixedStringT<N> &a, const char *b) {
    return a.Compare(b) != 0;
}

template <int N> struct STempString {
    char s[N];
    operator const char *() const { return s; }
    const char *Ascii() const { return s; }
};
template <int N> STempString<N> MakeTStrPrintF(const char *fmt, ...);

}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <unsigned __int64 N> template <class I> int CFixedStringT<N>::Inspect(I &inspector) {
    RAD_INSPECT(data);
    return 0;
}
}
#include "engine/libs/io/cserializer.h"
namespace NRadEngine {
template <unsigned __int64 N> int CFixedStringT<N>::Serialize(CSerializer &serializer)
{
    char *buffer = data;
    if (serializer.SerializeMode() == CSerializer::eWrite)
        Length();
    RAD_RETURN_ON_ERROR(serializer.Serialize(N, buffer));
    if (serializer.SerializeMode() == CSerializer::eRead)
        FillPaddingWithZeros();
    return 0;
}
}

#include <stdarg.h>
#include "numerics/cmath.h"
#include "os/csysstring.h"
#include "containers/cmemparms.h"
#include "essentials/cmemory.h"
#include "containers/cstring.h"
#include "essentials/csymbol64.h"
#include "containers/ctable.h"
namespace NRadEngine {

}
#include "engine/libs/containers/cstring.h"
namespace NRadEngine {
CString::CString(const char *begin, const char *end, unsigned int external, const CMemParmsT<unsigned __int64> &parms) : CTable<char>(parms) {
    RAD_ASSERT(begin <= end);
    RAD_ASSERT(begin != 0 && end != 0);
    const unsigned __int64 len = (end - begin) + 1;
    if (external) {
        SetExternalReadOnly(begin, len);
    } else {
        Grow((const char *)0, len);
        CMemory::Copy(mem, begin, len);
        GetLast() = 0;
    }
}
}
namespace NRadEngine {

CString::CString(const char *s, unsigned int external, const CMemParmsT<unsigned __int64> &p) : CTable<char>(p) {
    if (s) {
        unsigned __int64 n = CSysString::Length(s) + 1;
        if (external) {
            SetExternalReadOnly(s, n);
        } else {
            Grow((const char *)0, n);
            CMemory::Copy(mem, s, n);
        }
    }
}

CString &CString::Append(char c) {
    if (Used() == 0) Grow(c); else GetLast() = c;
    if (c) Grow('\0');
    return *this;
}

}
#include "engine/libs/containers/cstring.h"
namespace NRadEngine {
CString &CString::Append(const char *src, unsigned __int64 maxlen) {
    RAD_ASSERT(src != 0);
    RAD_ASSERT(flags.False(eReadOnly));
    const unsigned __int64 srclen = CSysString::Length(src, maxlen);
    if (srclen > 0) {
        if (Used() == 0) {
            Grow((const char *)0, srclen + 1);
            CMemory::Move(Get(), src, srclen);
        } else {
            const unsigned __int64 used = Used();
            Grow((const char *)0, srclen);
            CMemory::Move(Get() + used - 1, src, srclen);
        }
        GetLast() = 0;
    }
    return *this;
}
}

namespace NRadEngine {
void CString::DetachStr()
{
    RAD_ASSERT(flags.True(eReadOnly));
    Reset(0, 0);
}

void CString::SetAsSubString(const CString &str, unsigned __int64 start, __int64 end)
{
    if (end < 0) end += str.Length();
    RAD_ASSERT(end >= 0);
    if (start < str.Length()) {
        RAD_ASSERT((unsigned __int64)end >= start);
        if ((unsigned __int64)end > str.Length()) end = str.Length();
        *this = CString(str.Ascii() + start, str.Ascii() + end + 1, 0, CMemParmsT<unsigned __int64>());
    } else
        Reset();
}

CString CString::SubString(unsigned __int64 start, unsigned __int64 count) const
{
    CString result(Ascii(), 0, CMemParmsT<unsigned __int64>());
    CSysString::SubString(Ascii(), Length(), start, count, result.AsciiPriv());
    result.SetUsed(CSysString::Length(result.Ascii()) + 1, 0);
    return result;
}
}

namespace NRadEngine {

CString &CString::Append(const wchar_t *src, unsigned __int64 maxlen) {
    RAD_ASSERT(src != 0);
    RAD_ASSERT(flags.False(eReadOnly));
    const unsigned __int64 srclen = CSysString::Length(src, maxlen);
    if (srclen > 0) {
        if (Used() == 0) {
            Grow((const char *)0, srclen + 1);
            CSysString::FromWideChar(Get(), src, srclen + 1);
        } else {
            const unsigned __int64 used = Used();
            Grow((const char *)0, srclen);
            CSysString::FromWideChar(Get() + used - 1, src, srclen + 1);
        }
    }
    return *this;
}

CString &CString::Append(const CString &rhs) {
    RAD_ASSERT(flags.False(eReadOnly));
    const unsigned __int64 len = rhs.Length();
    if (len > 0) {
        if (Used() == 0) {
            Grow((const char *)0, len + 1);
            CMemory::Move(Get(), rhs.Ascii(), len);
        } else {
            const unsigned __int64 used = Used();
            Grow((const char *)0, len);
            CMemory::Move(Get() + used - 1, rhs.Ascii(), len);
        }
        GetLast() = 0;
    }
    return *this;
}

CString &CString::Insert(const CString &str, unsigned __int64 index, unsigned int skiplast)
{
    if (str.Length() == 0) return *this;
    if (Length() == 0) return *this = str;
    if (index == Length()) {
        Append(str);
        return *this;
    }
    const unsigned __int64 count = skiplast ? str.Length() - 1 : str.Length();
    CTable<char>::Insert(index, '\0', count);
    CMemory::Copy(&(*this)[index], &str[0], str.Length());
    return *this;
}

unsigned __int64 CString::ToUInt64(unsigned __int64 def) const { return CSysString::ToUInt64(Ascii(), def); }

}

namespace NRadEngine {
CSymbol64 CString::ToSymbol(unsigned int a, unsigned int b) const { return CSysString::ToSymbol(Ascii(), a, b); }
}

namespace NRadEngine {
unsigned __int64 CString::IndexOf(const CString &str, unsigned int matchcase) const { return CSysString::IndexOf(Ascii(), Length(), str.Ascii(), str.Length(), matchcase, 0); }
}
namespace NRadEngine {

unsigned __int64 CString::IndexOf(char c, unsigned int casesensitive) const { return CSysString::IndexOf(Ascii(), c, casesensitive, 0); }
}
namespace NRadEngine {

unsigned __int64 CString::IndexOf(char c, unsigned int casesensitive, unsigned __int64 start) const {
    if (start < Length()) {
        unsigned __int64 idx = CSysString::IndexOf(Ascii() + start, c, casesensitive, 0);
        if (idx != (unsigned __int64)-1)
            return idx + start;
        else
            return (unsigned __int64)-1;
    }
    return (unsigned __int64)-1;
}
}
namespace NRadEngine {

unsigned __int64 CString::IndexOf(const CString &str, unsigned int casesensitive, unsigned __int64 start) const {
    if (start < Length()) {
        unsigned __int64 idx = CSysString::IndexOf(Ascii() + start, Length() - start, str.Ascii(), str.Length(), casesensitive, 0);
        if (idx != (unsigned __int64)-1)
            return idx + start;
        else
            return (unsigned __int64)-1;
    }
    return (unsigned __int64)-1;
}
}

namespace NRadEngine {
unsigned __int64 CString::LastIndexOf(const CString &o, unsigned int cs, unsigned __int64 start) const {
    unsigned __int64 i = CMath::Min(start, Length());
    return CSysString::LastIndexOf(Ascii(), i, o.Ascii(), o.Length(), cs);
}
}

namespace NRadEngine {
void CString::ReplaceAll(const CString &from, const CString &to, unsigned int matchcase) {
    RAD_ASSERT(flags.False(eReadOnly));
    const unsigned __int64 fromlen = from.Length();
    const unsigned __int64 tolen = to.Length();
    unsigned __int64 start = 0;
    unsigned __int64 idx = IndexOf(from, matchcase, start);
    start = idx + tolen;
    while (idx != (unsigned __int64)-1) {
        Remove(idx, fromlen);
        Insert(to, idx, 0);
        idx = IndexOf(from, matchcase, start);
        start = idx + tolen;
    }
}
}

namespace NRadEngine {
__int64 CString::Compare(const char *s, unsigned int cs) const {
    return CSysString::Compare(Ascii(), s, cs, (unsigned __int64)-1);
}
}

namespace NRadEngine {
void CString::Truncate(__int64 n) {
    if (n < 0) n += Length();
    if (Length() > (unsigned __int64)n) {
        iused = n + 1;
        if (iused) GetLast() = 0;
    }
}
}

namespace NRadEngine {
CString &CString::StripWhitespace() {
    StripLeadingCharacters(" \t\n\r");
    StripTrailingCharacters(" \t\n\r");
    return *this;
}
}

namespace NRadEngine {
CString &CString::StripTrailingCharacters(const char *set) {
    unsigned __int64 i = Length();
    while (i > 0 && CSysString::IndexOf(set, Get()[i - 1], 1, 0) != (unsigned __int64)-1) --i;
    Remove(i, Length() - i);
    return *this;
}

CString CString::operator+(const char *rhs) const {
    RAD_ASSERT(rhs != 0);
    const unsigned __int64 len = CSysString::Length(rhs, (unsigned __int64)-1);
    CString str(CMemParmsT<unsigned __int64>(Length() + len + 1, 32, CMemoryContext::CurrentPtr()), Ascii(), 0);
    return str.Append(rhs, len);
}

CString operator+(const char *lhs, const CString &rhs) {
    RAD_ASSERT(lhs != 0);
    const unsigned __int64 len = CSysString::Length(lhs, (unsigned __int64)-1);
    CString str(CMemParmsT<unsigned __int64>(len + rhs.Length() + 1, 32, CMemoryContext::CurrentPtr()), lhs, 0);
    return str.Append(rhs);
}

CString CString::operator+(const CString &rhs) const {
    CString str(CMemParmsT<unsigned __int64>(Length() + rhs.Length() + 1, 32, CMemoryContext::CurrentPtr()), Ascii(), 0);
    return str.Append(rhs);
}
}

namespace NRadEngine {
CString &CString::StripLeadingCharacters(const char *set) {
    if (Length()) {
        unsigned __int64 i = 0;
        while (CSysString::IndexOf(set, Get()[i], 1, 0) != (unsigned __int64)-1) ++i;
        Remove(0, i);
    }
    return *this;
}
}

namespace NRadEngine {
unsigned __int64 CString::SPrintF(const char *fmt, ...) {
    va_list a;
    va_start(a, fmt);
    return VSPrintF(fmt, a);
}
}

namespace NRadEngine {
unsigned __int64 CString::VSPrintF(const char *fmt, va_list args) {
    const unsigned __int64 required = CSysString::VSCPrintF(fmt, args) + 1;
    if (required > iused)
        Reserve(required - iused);
    SetUsed(required, 0);
    return CSysString::VSNPrintF(GetString(), required, fmt, args);
}
}

namespace NRadEngine {
char &CString::operator[](unsigned __int64 i) { return Get()[i]; }
}

namespace NRadEngine {
unsigned int CString::operator==(const char *s) const { return Compare(s, 1) == 0; }
}
namespace NRadEngine {

CString &CString::operator=(const CString &o) {
    CTableA<char, 0>::operator=(o);
    return *this;
}
}
namespace NRadEngine {

CString &CString::operator=(CString &&o) {
    CTableA<char, 0>::operator=(static_cast<CTableA<char, 0> &&>(o));
    return *this;
}
}
namespace NRadEngine {

CString &CString::operator=(const char *s) {
    iused = 0;
    return Append(s, (unsigned __int64)-1);
}
}
namespace NRadEngine {

CString &CString::operator=(const wchar_t *s) {
    iused = 0;
    return Append(s, (unsigned __int64)-1);
}
}

namespace NRadEngine {
CString &CString::operator+=(const char *s) { return Append(s, (unsigned __int64)-1); }
}

namespace NRadEngine {
void CString::ReplaceAll(char oldc, char newc, unsigned int casesensitive) {
    RAD_ASSERT(flags.False(eReadOnly));
    CSysString::Replace(AsciiPriv(), oldc, newc, casesensitive);
}

void CString::ReplaceAll(char oldc, const CString &news, unsigned int casesensitive) {
    RAD_ASSERT(flags.False(eReadOnly));
    unsigned __int64 idx = IndexOf(oldc, casesensitive);
    while (idx != (unsigned __int64)-1) {
        Insert(news, idx, 1);
        idx = IndexOf(oldc, casesensitive, idx + news.Length());
    }
}

#ifndef LEQ_ANDROID  // the PC linker dropped it: no user, and it calls functions that src/ does not have
void CString::ReplaceAll(const CString &olds, char newc, unsigned int casesensitive) {
    RAD_ASSERT(flags.False(eReadOnly));
    unsigned __int64 oldlen = olds.Length();
    unsigned __int64 start = 0;
    unsigned __int64 idx = IndexOf(olds, casesensitive, start);
    start = idx + 1;
    while (idx != (unsigned __int64)-1) {
        Remove(idx, oldlen);
        Insert(newc, idx, 0);
        idx = IndexOf(olds, casesensitive, start);
        start = idx + 1;
    }
}
#endif
}

namespace NRadEngine {
template CMemBlockA<0>::CMemBlockA(const CMemBlockA<0> &);
}

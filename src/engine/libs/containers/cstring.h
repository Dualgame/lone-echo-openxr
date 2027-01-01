#pragma once

#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/ctable.h"
namespace NRadEngine { class CString; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CStringTable; }
namespace NRadEngine { class CStream; }
namespace NRadEngine {
class CString : public ::NRadEngine::CTable<char> {
public:
protected:
    __int64 Compare(const ::NRadEngine::CString &, unsigned int, unsigned __int64, unsigned int) const;
public:
    __int64 Compare(const char *, unsigned int) const;
protected:
    char *AsciiPriv();
public:
    const char * Ascii() const {
        if (!Used())
            return "";
        return GetString();
    }
    unsigned __int64 Length() const { return Used() ? Used() - 1 : 0; }
    char Last() const;
    char & Last();
    void SetUsed(unsigned __int64, unsigned int);
    CString(const ::NRadEngine::CMemParmsT<unsigned __int64> & = ::NRadEngine::CMemParmsT<unsigned __int64>());
    CString(const ::NRadEngine::CMemParmsT<unsigned __int64> &, const char *, unsigned int);
    CString(const char *, const char *, unsigned int, const ::NRadEngine::CMemParmsT<unsigned __int64> &);
    CString(const char *, unsigned int, const ::NRadEngine::CMemParmsT<unsigned __int64> &);
    CString(const wchar_t *, const ::NRadEngine::CMemParmsT<unsigned __int64> &);
    CString(const ::NRadEngine::CString &);
    CString(::NRadEngine::CString &&);
    void AttachStr(const char *, const char *);
    void DetachStr();
    ::NRadEngine::CString & Append(char);
    ::NRadEngine::CString & Append(const char *, unsigned __int64);
    ::NRadEngine::CString & Append(const wchar_t *, unsigned __int64);
    ::NRadEngine::CString & Append(const ::NRadEngine::CString &);
    ::NRadEngine::CString & Insert(const ::NRadEngine::CString &, unsigned __int64, unsigned int);
    ::NRadEngine::CString & Insert(char, unsigned __int64, unsigned int);
    ::NRadEngine::CString & Prepend(const ::NRadEngine::CString &);
    ::NRadEngine::CString & Prepend(char);
    ::NRadEngine::CString & ToUpper();
    ::NRadEngine::CString & ToLower();
    ::NRadEngine::CString & ToTitle();
    int ToInt32(unsigned __int64) const;
    unsigned int ToUInt32(unsigned __int64) const;
    __int64 ToInt64(unsigned __int64) const;
    unsigned __int64 ToUInt64(unsigned __int64) const;
    float ToReal() const;
    unsigned int ToFlag() const;
    ::NRadEngine::CSymbol64 ToSymbol(unsigned int, unsigned int) const;
    unsigned int IsInt32(unsigned __int64) const;
    unsigned int IsUInt32(unsigned __int64) const;
    unsigned int IsInt64(unsigned __int64) const;
    unsigned int IsUInt64(unsigned __int64) const;
    unsigned int IsReal() const;
    unsigned int IsFlag() const;
    unsigned int IsSymbol() const;
    unsigned __int64 IndexOf(char, unsigned int) const;
    unsigned __int64 IndexOf(char, unsigned int, unsigned __int64) const;
    unsigned __int64 IndexOf(const ::NRadEngine::CString &, unsigned int) const;
    unsigned __int64 IndexOf(const ::NRadEngine::CString &, unsigned int, unsigned __int64) const;
    unsigned __int64 LastIndexOf(char, unsigned int, unsigned __int64) const;
    unsigned __int64 LastIndexOf(const ::NRadEngine::CString &, unsigned int, unsigned __int64) const;
    unsigned __int64 SPrintF(const char *, ...);
    unsigned __int64 VSPrintF(const char *, va_list);
    unsigned __int64 SAppendF(const char *, ...);
    unsigned __int64 VSAppendF(const char *, char *);
    unsigned int Equal(const char *, unsigned int) const;
    unsigned int StartsWith(const char *, unsigned int, unsigned __int64) const;
    unsigned int StartsWith(char, unsigned int, unsigned __int64) const;
    unsigned int EndsWith(const char *, unsigned int) const;
    unsigned int EndsWith(char, unsigned int) const;
    unsigned int Contains(char, unsigned int) const;
    unsigned int Contains(const ::NRadEngine::CString &, unsigned int) const;
    unsigned __int64 Count(char, unsigned int, unsigned __int64, unsigned __int64) const;
    void RemoveLast();
    void RemoveAll(char, unsigned int);
    void RemoveAll(const char *, unsigned int);
    void ReplaceAll(char, char, unsigned int);
    void ReplaceAll(char, const ::NRadEngine::CString &, unsigned int);
    void ReplaceAll(const ::NRadEngine::CString &, char, unsigned int);
    void ReplaceAll(const ::NRadEngine::CString &, const ::NRadEngine::CString &, unsigned int);
    void RemoveNonAlphaNumeric();
    void ToAlphaNumeric(char);
    void Truncate(__int64);
    void SetAsSubString(const ::NRadEngine::CString &, unsigned __int64, __int64);
    void Swap(::NRadEngine::CString &);
    ::NRadEngine::CString & StripWhitespace();
    ::NRadEngine::CString & StripTrailingSpaces();
    ::NRadEngine::CString & StripLeadingSpaces();
    ::NRadEngine::CString & StripTrailingCharacters(char);
    ::NRadEngine::CString & StripTrailingCharacters(const char *);
    ::NRadEngine::CString & StripLeadingCharacters(char);
    ::NRadEngine::CString & StripLeadingCharacters(const char *);
    void Split(char, ::NRadEngine::CStringTable &) const;
    ::NRadEngine::CString SubString(unsigned __int64, unsigned __int64) const;
    int AttachToStream(::NRadEngine::CStream &);
    const char & operator[](unsigned __int64) const;
    char & operator[](unsigned __int64);
    unsigned int operator<(const ::NRadEngine::CString &) const;
    unsigned int operator<(const char *) const;
    unsigned int operator>(const ::NRadEngine::CString &) const;
    unsigned int operator>(const char *) const;
    unsigned int operator<=(const ::NRadEngine::CString &) const;
    unsigned int operator<=(const char *) const;
    unsigned int operator>=(const ::NRadEngine::CString &) const;
    unsigned int operator>=(const char *) const;
    unsigned int operator==(const ::NRadEngine::CString &) const;
    unsigned int operator==(const char *) const;
    unsigned int operator!=(const ::NRadEngine::CString &) const;
    unsigned int operator!=(const char *) const;
    ::NRadEngine::CString & operator=(const ::NRadEngine::CString &);
    ::NRadEngine::CString & operator=(::NRadEngine::CString &&);
    ::NRadEngine::CString & operator=(const char *);
    ::NRadEngine::CString & operator=(const wchar_t *);
    ::NRadEngine::CString & operator+=(const ::NRadEngine::CString &);
    ::NRadEngine::CString & operator+=(const char *);
    ::NRadEngine::CString operator+(const ::NRadEngine::CString &) const;
    ::NRadEngine::CString operator+(const char *) const;
};
}
static_assert(sizeof(::NRadEngine::CString) == 56, "sizeof NRadEngine::CString");
namespace NRadEngine {
}
namespace NRadEngine {
}
inline NRadEngine::CString::CString(const ::NRadEngine::CMemParmsT<unsigned __int64> &p) : ::NRadEngine::CTable<char>(p) {}
inline unsigned int NRadEngine::CString::Equal(const char *s, unsigned int matchcase) const { return Compare(s, matchcase) == 0; }
inline void NRadEngine::CString::SetUsed(unsigned __int64 n, unsigned int z) {
    CTableA<char, 0>::SetUsed(n, z);
    if (Used() > 0) GetLast() = 0;
}

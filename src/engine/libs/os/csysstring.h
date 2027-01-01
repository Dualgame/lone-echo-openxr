#pragma once
#include "engine/libs/essentials/csymbol.h"

#define RAD_CSYSSTRING_SIZE Size
namespace NRadEngine {

class CSymbol64;

class CSysString {
public:
    static unsigned __int64 RAD_CSYSSTRING_SIZE(const char *, unsigned __int64 = (unsigned __int64)-1);
    static unsigned __int64 Length(const char *, unsigned __int64 = (unsigned __int64)-1);
    template <class F> static void Split(const char *, char, const F &);
    static unsigned __int64 Length(const wchar_t *, unsigned __int64 = (unsigned __int64)-1);
    static char ToUpper(char);
    static void ToUpper(char * __restrict, unsigned __int64);
    static char ToLower(char);
    static void ToLower(char * __restrict, unsigned __int64);
    static void ToTitle(char * __restrict, unsigned __int64);
    static unsigned int IsNumber(char, __int64);
    static unsigned int IsAlpha(char);
    static unsigned int IsAlphaNumeric(char);
    static unsigned int IsWhiteSpace(char);
    static int ToInt32(char);
    static int ToInt32(const char *, __int64);
    static unsigned int ToUInt32(const char *, __int64);
    static __int64 ToInt64(const char *, __int64);
    static unsigned __int64 ToUInt64(const char *, __int64);
    static float ToReal(const char *);
    static unsigned int ToFlag(const char *);
    static CSymbol64 ToSymbol(const char *, unsigned int, unsigned int);
    static unsigned int IsInt32(const char *, __int64);
    static unsigned int IsUInt32(const char *, __int64);
    static unsigned int IsInt64(const char *, __int64);
    static unsigned int IsUInt64(const char *, __int64);
    static unsigned int IsReal(const char *);
    static unsigned int IsFlag(const char *);
    static unsigned int IsSymbol(const char *);
    static unsigned int IsUpper(char);
    static unsigned int IsLower(char);
    static unsigned __int64 IndexOf(const char *, unsigned __int64, const char *, unsigned __int64, unsigned int, unsigned __int64);
    static unsigned __int64 IndexOf(const char *, unsigned __int64, char, unsigned int, unsigned __int64);
    static unsigned __int64 IndexOf(const char *, const char *, unsigned int, unsigned __int64);
    static unsigned __int64 IndexOf(const char *, char, unsigned int, unsigned __int64);
    static unsigned __int64 LastIndexOf(const char *, unsigned __int64, const char *, unsigned __int64, unsigned int);
    static unsigned __int64 LastIndexOf(const char *, unsigned __int64, char, unsigned int);
    static unsigned __int64 LastIndexOf(const char *, char, unsigned int, unsigned __int64);
    static unsigned __int64 LastIndexOf(const char *, char, unsigned int);
    static unsigned __int64 LastIndexOf(const char *, char);
    static unsigned __int64 SNPrintF(char *, unsigned __int64, const char *, ...);
    static unsigned __int64 SCPrintF(const char *, ...);
    static unsigned __int64 VSNPrintF(char *, unsigned __int64, const char *, va_list);
    static unsigned __int64 VSCPrintF(const char *, va_list);
    static unsigned __int64 SScanF(const char *, const char *, ...);
    static unsigned __int64 VSScanF(const char *, const char *, va_list);
    static char *Copy(char *, const char *, unsigned __int64);
    static wchar_t *WideCopy(wchar_t *, const wchar_t *, unsigned __int64);
    static char *Append(char *, const char *, unsigned __int64);
    static __int64 Compare(char, char, unsigned int);
    static __int64 Compare(const char * __restrict, const char * __restrict, unsigned int, unsigned __int64);
    static unsigned int Equal(const char * __restrict, const char * __restrict, unsigned int, unsigned __int64);
    static unsigned int StartsWith(const char *, const char *, unsigned int, unsigned __int64);
    static unsigned int StartsWith(const char *, char, unsigned int, unsigned __int64);
    static unsigned int EndsWith(const char *, const char *, unsigned int);
    static unsigned int EndsWith(const char *, char, unsigned int);
    static unsigned int Contains(const char *, char, unsigned int);
    static unsigned int Contains(const char *, const char *, unsigned int);
    static unsigned __int64 Count(const char *, char, unsigned int, unsigned __int64, unsigned __int64);
    static void Remove(char *, char, unsigned int);
    static void Remove(char *, const char *, unsigned int);
    static void Replace(char *, char, char, unsigned int);
    static void RemoveNonAlphaNumeric(char *);
    static void ToAlphaNumeric(char *, char);
    static char ToHex(char);
    static char FromHex(char);
    static unsigned __int64 HexToData(const char *, unsigned __int64, char *, unsigned __int64);
    static unsigned __int64 DataToHex(const char *, unsigned __int64, char *, unsigned __int64);
    static void SubString(const char *, unsigned __int64, unsigned __int64, unsigned __int64, char *);
    static void ToWideChar(wchar_t * __restrict, const char * __restrict, unsigned __int64);
    static void ToWideCharFast(wchar_t * __restrict, const char * __restrict, unsigned __int64);
    static void FromWideChar(char * __restrict, const wchar_t * __restrict, unsigned __int64);
    static void FromWideCharFast(char * __restrict, const wchar_t * __restrict, unsigned __int64);
    static bool IsUTF8TwoByte(const unsigned char *);
    static bool IsUTF8TwoByte(unsigned int);
    static bool IsUTF8ThreeByte(const unsigned char *);
    static bool IsUTF8ThreeByte(unsigned int);
    static unsigned short UTF8TwoByteDecimal(const unsigned char *, unsigned int);
    static unsigned short UTF8ThreeByteDecimal(const unsigned char *, unsigned int);
};
template <class F> void CSysString::Split(const char *str, char delim, const F &commitfn) {
    const char *start = str;
    for (const char *end = str; *end; start = end + 1) {
        unsigned __int64 length = IndexOf(start, delim, 1, 0);
        if (length != 0) {
            if (length == (unsigned __int64)-1)
                length = Length(start, (unsigned __int64)-1);
            end = start + length;
            while (start != end) {
                const char c = *start;
                if (c == ' ' || c == '\t' || c == '\n')
                    ++start;
                else
                    break;
            }
            if (start != end) {
                const char *strend = end - 1;
                while (strend != start) {
                    const char c = *strend;
                    if (c == ' ' || c == '\t' || c == '\n')
                        --strend;
                    else
                        break;
                }
                length = strend - start + 1;
            } else {
                length = 0;
            }
            if (length > 0)
                commitfn(start, length);
        } else {
            end = start;
        }
    }
}

template <unsigned int matchcase> struct CompareCPointers {
    static __int64 Compare(const char *a, const char *b) { return CSysString::Compare(a, b, matchcase, (unsigned __int64)-1); }
};

}
inline unsigned int NRadEngine::CSysString::IsAlphaNumeric(char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9'); }
inline char NRadEngine::CSysString::ToLower(char c) { return (c >= 'A' && c <= 'Z') ? c + ('a' - 'A') : c; }
inline unsigned int NRadEngine::CSysString::Equal(const char *__restrict str1, const char *__restrict str2, unsigned int matchcase, unsigned __int64 len) { return Compare(str1, str2, matchcase, len) == 0; }

inline char NRadEngine::CSysString::ToUpper(char c) {
    if (c >= 'a' && c <= 'z')
        c -= 'a' - 'A';
    return c;
}

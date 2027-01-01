#pragma once
#include "engine/libs/essentials/utils.h"

namespace NRadEngine {

class CSymbol64 {
    CSymbol64(int);
    CSymbol64(unsigned int);
public:
    CSymbol64(__int64 v = -1) : value(v) {}
    CSymbol64(unsigned __int64 v) : value((__int64)v) {}
#ifdef LEQ_ANDROID
    CSymbol64(unsigned long v) : value((__int64)v) {}  // 16-digit hexadecimal literals are unsigned long on LP64
    CSymbol64(long v) : value((__int64)v) {}
#endif
    __int64 value;
    static const __int64 *GetSymbolAddress(const char *s) {
        return (const __int64 *)(((unsigned __int64)s + 7) & ~7ull);
    }
    static __int64 *GetSymbolAddress(char *s) { return (__int64 *)(((unsigned __int64)s + 7) & ~7ull); }
    static __int64 GetSymbolValue(const char *s) { return *GetSymbolAddress(s); }
    unsigned int operator==(__int64 v) const { return value == v; }
    unsigned int operator==(unsigned __int64 v) const { return value == (__int64)v; }
    unsigned int operator==(CSymbol64 other) const { return value == other.value; }
    operator __int64() const { return value; }
    unsigned int Valid() const;
    static void Initialize();
    static CSymbol64 Append(CSymbol64, const char *, unsigned int);
    static __int64 CalculateSymbolValue(const char *, __int64, unsigned int, unsigned __int64, unsigned int);
    const char *String() const;
    unsigned int GetString(char *, unsigned __int64) const;
    void SwapBytes();
    static __int64 Compare(const CSymbol64 &, const CSymbol64 &);
};

}

#ifdef LEQ_ANDROID
#define RAD_SYM(s) ::NRadEngine::CSymbol64(LEQ_SYM64(s))
#else
#define RAD_SYM(s) ::NRadEngine::CSymbol64(::NRadEngine::CSymbol64::GetSymbolValue("\0\0\0\0\0\0\0\0" "OlPrEfIx" s))
#endif

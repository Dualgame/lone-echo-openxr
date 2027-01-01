#pragma once
#include <stddef.h>
namespace NRadEngine { class CSymbol32; class CSymbol64; }
namespace NRadEngine {
class CSoundSymbol {
public:
    unsigned int value;
private:
    CSoundSymbol(const ::NRadEngine::CSymbol32 &);
    CSoundSymbol(const ::NRadEngine::CSymbol64 &);
public:
    CSoundSymbol(unsigned int v = 0) : value(v) {}
    static const unsigned int * GetSymbolAddress(const char *);
    static unsigned int *GetSymbolAddress(char *);
    static unsigned int GetSymbolValue(const char *);
    unsigned int operator==(unsigned int) const;
    unsigned int operator==(::NRadEngine::CSoundSymbol) const;
    operator unsigned int() const;
    unsigned int Valid() const;
    static unsigned int CalculateSymbolValue(const char *);
    static int CalculateSymbolValueSafe(const char *, ::NRadEngine::CSoundSymbol &);
    const char * String() const;
    void SwapBytes();
    static __int64 Compare(const ::NRadEngine::CSoundSymbol &, const ::NRadEngine::CSoundSymbol &);
};
}
static_assert(sizeof(::NRadEngine::CSoundSymbol) == 4, "sizeof NRadEngine::CSoundSymbol");
static_assert(offsetof(::NRadEngine::CSoundSymbol, value) == 0, "offsetof NRadEngine::CSoundSymbol::value");
namespace NRadEngine {
inline unsigned int CSoundSymbol::operator==(unsigned int v) const {
    return value == v;
}
}
namespace NRadEngine {
inline const unsigned int *CSoundSymbol::GetSymbolAddress(const char *s) { return (const unsigned int *)(((unsigned __int64)s + 7) & ~7ull); }
inline unsigned int CSoundSymbol::GetSymbolValue(const char *s) { return *GetSymbolAddress(s); }
}
#ifdef LEQ_ANDROID
#define RAD_SOUND_SYM(s) ::NRadEngine::CSoundSymbol(LEQ_SOUND_SYM32(s))
#else
#define RAD_SOUND_SYM(s) ::NRadEngine::CSoundSymbol(::NRadEngine::CSoundSymbol::GetSymbolValue("\0\0\0\0" "NdSyMbLpReFx" s))
#endif

inline NRadEngine::CSoundSymbol::operator unsigned int() const { return value; }

inline unsigned int NRadEngine::CSoundSymbol::operator==(::NRadEngine::CSoundSymbol rhs) const { return value == rhs.value; }

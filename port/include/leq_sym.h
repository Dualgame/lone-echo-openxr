// Symbol hashes at compile time. On PC a tool wrote them into the literals after the link (RAD_SYM, RAD_SOUND_SYM); here constexpr does it.
#pragma once
#include <type_traits>
namespace leq {
constexpr unsigned long long Sym64Table(unsigned i) {  // CSymbol64 FillTable, csymbol64.cpp
    unsigned long long v = 0;
    for (int bit = 7; bit >= 0; --bit) { if (i & (1u << bit)) v ^= 0x95AC9329AC4BC9B5ull; v <<= 1; }
    return v;
}
constexpr unsigned long long Sym64(const char *s) {  // CSymbol64::CalculateSymbolValue with base -1
    unsigned long long r = ~0ull;
    for (; *s; ++s) {
        signed char c = *s >= 'A' && *s <= 'Z' ? (signed char)(*s + 32) : (signed char)*s;
        r = (r << 8) ^ Sym64Table((unsigned)(r >> 56)) ^ (unsigned long long)(long long)c;
    }
    return r;
}
constexpr unsigned int SoundSym32(const char *s) {  // Wwise GetIDFromString: FNV-1, 32 bits, lower case
    unsigned int h = 2166136261u;
    for (; *s; ++s) { h *= 16777619u; h ^= (unsigned char)(*s >= 'A' && *s <= 'Z' ? *s + 32 : *s); }
    return h;
}
}
#define LEQ_SYM64(s) ((long long)::std::integral_constant<unsigned long long, ::leq::Sym64(s)>::value)
#define LEQ_SOUND_SYM32(s) (::std::integral_constant<unsigned int, ::leq::SoundSym32(s)>::value)

#ifndef LEQ_ANDROID
#include <windows.h>
#endif
#include <ctype.h>
#include <stdarg.h>
#include <stdio.h>
#include "essentials/csymbol64.h"
#include "numerics/cmath.h"
#include "essentials/cmemory.h"
#include "os/csysstring.h"

namespace NRadEngine {

static const unsigned __int64 kInvalidIndex = (unsigned __int64)-1;

unsigned __int64 CSysString::RAD_CSYSSTRING_SIZE(const char *str, unsigned __int64 maxlen) {
    const char *end = str;
    while (maxlen-- && *end)
        ++end;
    return end - str;
}

unsigned __int64 CSysString::Length(const char *str, unsigned __int64 maxlen) {
    unsigned int len = 0;
    const unsigned char *scan = (const unsigned char *)str;
    while (len < maxlen && *scan) {
        unsigned int advance;
        if (IsUTF8ThreeByte(scan))
            advance = 3;
        else if (IsUTF8TwoByte(scan))
            advance = 2;
        else
            advance = 1;
        scan += advance;
        ++len;
    }
    return len;
}

unsigned __int64 CSysString::Length(const wchar_t *str, unsigned __int64 maxlen) {
    const wchar_t *end = str;
    while (maxlen-- && *end)
        ++end;
    return end - str;
}

void CSysString::ToUpper(char *__restrict str, unsigned __int64 maxlen) {
    RAD_ASSERT(str != 0);
    while (*str && maxlen--) {
        *str = ToUpper(*str);
        ++str;
    }
}

void CSysString::ToLower(char *__restrict str, unsigned __int64 maxlen) {
    while (*str && maxlen--) {
        *str = ToLower(*str);
        ++str;
    }
}

void CSysString::ToTitle(char *__restrict str, unsigned __int64 maxlen) {
    RAD_ASSERT(str != 0);
    unsigned int newword = 1;
    while (*str && maxlen--) {
        if (*str == ' ') {
            newword = 1;
        } else if (newword) {
            *str = ToUpper(*str);
            newword = 0;
        } else {
            *str = ToLower(*str);
        }
        ++str;
    }
}

unsigned int CSysString::IsNumber(char c, __int64 base) {
    if (c >= '0' && c <= '9') {
        const __int64 value = c - '0';
        if (value >= 0 && value < base)
            return 1;
    } else {
        c = ToLower(c);
        const __int64 value = c - 'a';
        if (value >= 0 && value < base - 10)
            return 1;
    }
    return 0;
}

unsigned int CSysString::IsAlpha(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

unsigned int CSysString::IsWhiteSpace(char c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\v' || c == '\f' || c == '\r';
}

__int64 CSysString::ToInt64(const char *str, __int64 base) {
    if (!str)
        return 0;
    __int64 value = 0;
    unsigned int negative = 0;
    while (*str == ' ' || *str == '\t')
        ++str;
    if (str[0] == '0' && (str[1] == 'x' || str[1] == 'X')) {
        base = 16;
        str += 2;
    } else {
        negative = *str == '-';
        if (*str == '+' || *str == '-')
            ++str;
    }
    while (*str == '0')
        ++str;
    while (*str) {
        char ch;
        if (*str >= '0' && *str <= '9')
            ch = *str - '0';
        else if (*str >= 'a' && *str <= 'z')
            ch = *str - 'a' + 10;
        else if (*str >= 'A' && *str <= 'Z')
            ch = *str - 'A' + 10;
        else
            break;
        if (ch < 0 || ch >= base)
            break;
        value = value * base + ch;
        ++str;
    }
    if (negative)
        value = -value;
    return value;
}
}

namespace NRadEngine {
unsigned int CSysString::ToUInt32(const char *str, __int64 base) { return (unsigned int)ToUInt64(str, base); }
}

namespace NRadEngine {
unsigned __int64 CSysString::ToUInt64(const char *str, __int64 base) {
    if (!str)
        return 0;
    while (*str == ' ' || *str == '\t')
        ++str;
    if (str[0] == '0' && (str[1] == 'x' || str[1] == 'X')) {
        base = 16;
        str += 2;
    } else if (*str == '+') {
        ++str;
    }
    while (*str == '0')
        ++str;
    unsigned __int64 value = 0;
    unsigned int neg = 0;
    while (*str) {
        char ch = -1;
        if (*str >= '0' && *str <= '9')
            ch = *str - '0';
        else if (*str >= 'a' && *str <= 'z')
            ch = *str - 'a' + 10;
        else if (*str >= 'A' && *str <= 'Z')
            ch = *str - 'A' + 10;
        if (*str == '-' && value == 0) {
            ch = 0;
            neg = 1;
        }
        if (ch < 0 || ch >= base)
            break;
        value = value * base + ch;
        ++str;
    }
    if (neg)
        value = 0 - value;
    return value;
}
}
namespace NRadEngine {

CSymbol64 CSysString::ToSymbol(const char *str, unsigned int record, unsigned int upload) {
    return CSymbol64(CSymbol64::CalculateSymbolValue(str, -1, record, kInvalidIndex, upload));
}
}

namespace NRadEngine {
unsigned int CSysString::ToFlag(const char *str) {
    if (!str)
        return 0;
    if (!Compare(str, "true", 0, (unsigned __int64)-1) || !Compare(str, "t", 0, (unsigned __int64)-1) ||
        !Compare(str, "yes", 0, (unsigned __int64)-1) || !Compare(str, "y", 0, (unsigned __int64)-1) ||
        !Compare(str, "1", 1, (unsigned __int64)-1))
        return 1;
    return 0;
}

unsigned int CSysString::IsInt32(const char *str, __int64 base) { return IsInt64(str, base); }

unsigned int CSysString::IsUInt32(const char *str, __int64 base) { return IsUInt64(str, base); }

unsigned int CSysString::IsInt64(const char *str, __int64 base) {
    if (!str)
        return 0;
    while (*str == ' ' || *str == '\t')
        ++str;
    if (str[0] == '0' && (str[1] == 'x' || str[1] == 'X')) {
        base = 16;
        str += 2;
    } else if (*str == '+' || *str == '-') {
        ++str;
    }
    unsigned __int64 digits = 0;
    while (*str) {
        char ch = -1;
        if (*str >= '0' && *str <= '9')
            ch = *str - '0';
        else if (*str >= 'a' && *str <= 'z')
            ch = *str - 'a' + 10;
        else if (*str >= 'A' && *str <= 'Z')
            ch = *str - 'A' + 10;
        if (ch < 0 || ch >= base)
            return 0;
        else
            ++digits;
        ++str;
    }
    return digits > 0;
}
}

namespace NRadEngine {
unsigned int CSysString::IsUInt64(const char *str, __int64 base) {
    if (!str)
        return 0;
    while (*str == ' ' || *str == '\t')
        ++str;
    if (str[0] == '0' && (str[1] == 'x' || str[1] == 'X')) {
        base = 16;
        str += 2;
    } else if (*str == '+') {
        ++str;
    }
    unsigned __int64 digits = 0;
    while (*str) {
        char ch;
        if (*str >= '0' && *str <= '9')
            ch = *str - '0';
        else if (*str >= 'a' && *str <= 'z')
            ch = *str - 'a' + 10;
        else if (*str >= 'A' && *str <= 'Z')
            ch = *str - 'A' + 10;
        else
            return 0;
        if (ch < 0 || ch >= base)
            return 0;
        ++str;
        ++digits;
    }
    return digits != 0;
}

unsigned int CSysString::IsFlag(const char *str) {
    if (!str)
        return 0;
    if (!Compare(str, "true", 0, (unsigned __int64)-1) || !Compare(str, "t", 0, (unsigned __int64)-1) ||
        !Compare(str, "yes", 0, (unsigned __int64)-1) || !Compare(str, "y", 0, (unsigned __int64)-1) ||
        !Compare(str, "1", 1, (unsigned __int64)-1) || !Compare(str, "false", 0, (unsigned __int64)-1) ||
        !Compare(str, "f", 0, (unsigned __int64)-1) || !Compare(str, "no", 0, (unsigned __int64)-1) ||
        !Compare(str, "n", 0, (unsigned __int64)-1) || !Compare(str, "0", 1, (unsigned __int64)-1))
        return 1;
    return 0;
}

unsigned int CSysString::IsSymbol(const char *str) { return str != 0; }

unsigned int CSysString::IsUpper(char c) { return isupper(c); }

unsigned int CSysString::IsLower(char c) { return islower(c); }
}
namespace NRadEngine {

unsigned __int64 CSysString::IndexOf(const char *str, char ch, unsigned int matchcase, unsigned __int64 fromidx) {
    if (fromidx && fromidx >= RAD_CSYSSTRING_SIZE(str, fromidx + 1))
        return kInvalidIndex;
    for (const char *scanptr = str + fromidx; *scanptr; ++scanptr) {
        if (Compare(*scanptr, ch, matchcase) == 0)
            return scanptr - str;
    }
    return kInvalidIndex;
}
}
namespace NRadEngine {

unsigned __int64 CSysString::IndexOf(const char *str, unsigned __int64 strlength, const char *substr,
                                     unsigned __int64 substrlength, unsigned int matchcase, unsigned __int64 fromidx) {
    const char *endscan = str + strlength - substrlength;
    for (const char *scan = str + fromidx; scan <= endscan; ++scan) {
        if (Compare(scan, substr, matchcase, substrlength) == 0)
            return scan - str;
    }
    return kInvalidIndex;
}
}
namespace NRadEngine {

unsigned __int64 CSysString::IndexOf(const char *str, unsigned __int64 strlength, char ch, unsigned int matchcase,
                                     unsigned __int64 fromidx) {
    const char *endscan = str + strlength;
    for (const char *scan = str + fromidx; scan < endscan; ++scan) {
        if (Compare(*scan, ch, matchcase) == 0)
            return scan - str;
    }
    return kInvalidIndex;
}
}
namespace NRadEngine {

unsigned __int64 CSysString::IndexOf(const char *str, const char *substr, unsigned int matchcase,
                                     unsigned __int64 fromidx) {
    return IndexOf(str, RAD_CSYSSTRING_SIZE(str), substr, RAD_CSYSSTRING_SIZE(substr), matchcase, fromidx);
}
}
namespace NRadEngine {

unsigned __int64 CSysString::LastIndexOf(const char *str, unsigned __int64 strlength, const char *substr,
                                         unsigned __int64 substrlength, unsigned int matchcase) {
    for (const char *scan = str + strlength - substrlength; scan >= str; --scan) {
        if (Compare(scan, substr, matchcase, substrlength) == 0)
            return scan - str;
    }
    return kInvalidIndex;
}
}
namespace NRadEngine {

unsigned __int64 CSysString::LastIndexOf(const char *str, char ch, unsigned int matchcase, unsigned __int64 fromidx) {
    char lc;
    if (matchcase) {
        lc = ToLower(ch);
        ch = ToUpper(ch);
    } else {
        lc = ch;
    }
    unsigned __int64 last = kInvalidIndex;
    const char *c = str;
    for (unsigned __int64 numremaining = fromidx; numremaining && *c; --numremaining, ++c) {
        if (*c == lc || *c == ch)
            last = c - str;
    }
    return last;
}
}

namespace NRadEngine {
unsigned __int64 CSysString::SNPrintF(char *buffer, unsigned __int64 len, const char *format, ...) {
    va_list args;
    va_start(args, format);
    const unsigned __int64 length = vsnprintf_s(buffer, len, _TRUNCATE, format, args);
    va_end(args);
    return length;
}
}

namespace NRadEngine {
unsigned __int64 CSysString::SCPrintF(const char *format, ...) {
    va_list args;
    va_start(args, format);
    const unsigned __int64 result = VSCPrintF(format, args);
    va_end(args);
    return result;
}
}

namespace NRadEngine {
unsigned __int64 CSysString::VSNPrintF(char *buffer, unsigned __int64 len, const char *format, va_list args) {
    return vsnprintf_s(buffer, len, _TRUNCATE, format, args);
}
}

namespace NRadEngine {
unsigned __int64 CSysString::VSCPrintF(const char *format, va_list args) { return _vscprintf(format, args); }
}
namespace NRadEngine {
unsigned __int64 CSysString::SScanF(const char *buffer, const char *format, ...) {
    va_list args;
    va_start(args, format);
    const unsigned __int64 length = VSScanF(buffer, format, args);
    va_end(args);
    return length;
}
}

namespace NRadEngine {
unsigned __int64 CSysString::VSScanF(const char *buffer, const char *format, va_list args) {
    return vsscanf(buffer, format, args);
}
}

namespace NRadEngine {

char *CSysString::Copy(char *dst, const char *src, unsigned __int64 dstsize) {
    if (!dstsize)
        return dst;
    char *ret = dst;
    while (--dstsize && *src)
        *dst++ = *src++;
    *dst = 0;
    return ret;
}

wchar_t *CSysString::WideCopy(wchar_t *dst, const wchar_t *src, unsigned __int64 dstsize) {
    if (!dstsize)
        return dst;
    wchar_t *ret = dst;
    while (--dstsize && *src)
        *dst++ = *src++;
    *dst = 0;
    return ret;
}

unsigned int CSysString::Contains(const char *str, const char *other, unsigned int matchcase) {
    return IndexOf(str, other, matchcase, 0) != kInvalidIndex;
}

unsigned int CSysString::Contains(const char *str, char val, unsigned int matchcase) {
    return IndexOf(str, val, matchcase, 0) != kInvalidIndex;
}

}

namespace NRadEngine {
char *CSysString::Append(char *dst, const char *src, unsigned __int64 dstsize) {
    char *ret = dst;
    while (dstsize > 0 && *dst != 0) {
        dst++;
        dstsize--;
    }
    if (dstsize == 0)
        return ret;
    while (--dstsize && (*dst++ = *src++) != 0) {
    }
    *dst = 0;
    return ret;
}
}
namespace NRadEngine {

__int64 CSysString::Compare(char ch0, char ch1, unsigned int matchcase) {
    if (!matchcase) {
        ch0 = ToLower(ch0);
        ch1 = ToLower(ch1);
    }
    return ch0 < ch1 ? -1 : ch0 > ch1;
}
}
namespace NRadEngine {

__int64 CSysString::Compare(const char *__restrict str1, const char *__restrict str2, unsigned int matchcase,
                            unsigned __int64 len) {
    while (len) {
        if (*str1 == 0 && *str2 == 0)
            break;
        const __int64 result = Compare(*str1++, *str2++, matchcase);
        if (result)
            return result;
        --len;
    }
    return 0;
}
}

namespace NRadEngine {
unsigned int CSysString::StartsWith(const char *str, const char *prefix, unsigned int matchcase,
                                    unsigned __int64 fromidx) {
    if (!str || !prefix)
        return 0;
    return Compare(str + fromidx, prefix, matchcase, Length(prefix)) == 0;
}
}
namespace NRadEngine {

unsigned int CSysString::EndsWith(const char *str, const char *suffix, unsigned int matchcase) {
    const unsigned __int64 len = Length(str);
    const unsigned __int64 suflen = Length(suffix);
    if (len < suflen)
        return 0;
    return Compare(str + len - suflen, suffix, matchcase, kInvalidIndex) == 0;
}
}
namespace NRadEngine {

unsigned int CSysString::EndsWith(const char *str, char suffix, unsigned int matchcase) {
    const unsigned __int64 len = RAD_CSYSSTRING_SIZE(str);
    if (!len)
        return 0;
    return Compare(str[len - 1], suffix, matchcase) == 0;
}
}
namespace NRadEngine {
unsigned __int64 CSysString::Count(const char *str, char val, unsigned int matchcase, unsigned __int64 fromidx,
                                   unsigned __int64 toidx) {
    unsigned __int64 count = 0;
    while (fromidx < toidx) {
        fromidx = IndexOf(str, val, matchcase, fromidx);
        if (fromidx >= toidx)
            break;
        ++count;
        ++fromidx;
    }
    return count;
}
}

namespace NRadEngine {

void CSysString::Remove(char *str, const char *substr, unsigned int matchcase) {
    unsigned __int64 len = RAD_CSYSSTRING_SIZE(str);
    if (!len)
        return;
    const unsigned __int64 substrlen = RAD_CSYSSTRING_SIZE(substr);
    if (!substrlen)
        return;
    unsigned __int64 idx;
    while ((idx = IndexOf(str, substr, matchcase, 0)) != kInvalidIndex) {
        const unsigned __int64 moveamt = len - idx - substrlen + 1;
        CMemory::Move(str + idx, str + idx + substrlen, moveamt);
        len -= substrlen;
        if (!len)
            break;
    }
}

void CSysString::ToWideCharFast(wchar_t *__restrict dst, const char *__restrict src, unsigned __int64 dstsize) {
    const unsigned __int64 len = CMath::Min(dstsize - 1, Length(src));
    unsigned __int64 i;
    for (i = 0; i < len; ++i)
        dst[i] = src[i];
    dst[len] = 0;
}

}

namespace NRadEngine {
void CSysString::Replace(char *str, char oldchar, char newchar, unsigned int matchcase) {
    if (!str)
        return;
    for (char *ptr = str; *ptr; ++ptr) {
        if (Compare(*ptr, oldchar, matchcase) == 0)
            *ptr = newchar;
    }
}
}

namespace NRadEngine {
void CSysString::RemoveNonAlphaNumeric(char *str) {
    if (!str)
        return;
    char *dst = str;
    for (char *src = str; *src; ++src) {
        if (IsAlphaNumeric(*src)) {
            if (dst != src)
                *dst = *src;
            ++dst;
        }
    }
    *dst = 0;
}
}

namespace NRadEngine {
void CSysString::ToAlphaNumeric(char *str, char replacechar) {
    if (!str)
        return;
    for (char *ptr = str; *ptr; ++ptr) {
        if (!IsAlphaNumeric(*ptr))
            *ptr = replacechar;
    }
}
}

namespace NRadEngine {

char CSysString::FromHex(char c) {
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c >= 'A' && c <= 'F')
        return c - 'A' + 10;
    if (c >= 'a' && c <= 'f')
        return c - 'a' + 10;
    return -1;
}

unsigned __int64 CSysString::HexToData(const char *str, unsigned __int64 strlen, char *data, unsigned __int64 datalen) {
    const char *hex = str;
    char *raw = data;
    while (datalen-- && strlen-- && strlen--) {
        const char high = FromHex(*hex++);
        const char low = FromHex(*hex++);
        if (high == -1 || low == -1)
            return 0;
        *raw++ = (high << 4) | low;
    }
    return raw - data;
}
char CSysString::ToHex(char c) { return c >= 0 && c < 16 ? (c < 10 ? c + '0' : c - 10 + 'A') : -1; }
}

namespace NRadEngine {
unsigned __int64 CSysString::DataToHex(const char *data, unsigned __int64 datalen, char *str, unsigned __int64 strlen) {
    const char *raw = data;
    const unsigned __int64 reqlen = datalen * 2 + 1;
    if (strlen < reqlen)
        datalen = (strlen - 1) / 2;
    char *hex = str;
    while (datalen-- && strlen-- && strlen--) {
        *hex++ = ToHex((*raw >> 4) & 0xf);
        *hex++ = ToHex(*raw++ & 0xf);
    }
    if (strlen != 0 && strlen != kInvalidIndex)
        *hex++ = 0;
    return hex - str;
}
}

namespace NRadEngine {
void CSysString::SubString(const char *str, unsigned __int64 size, unsigned __int64 start, unsigned __int64 end,
                           char *outstr) {
    end = CMath::Min(end, size + 1);
    start = CMath::Min(start, end);
    Copy(outstr, str + start, end - start + 1);
}
}

namespace NRadEngine {
void CSysString::ToWideChar(wchar_t *__restrict dst, const char *__restrict src, unsigned __int64 dstsize) {
#ifdef LEQ_ANDROID  // wchar_t holds a whole code point here
    unsigned __int64 n = 0;
    for (const unsigned char *s = (const unsigned char *)src; *s && n + 1 < dstsize;) {
        unsigned int c = *s++;
        for (int more = c >= 0xf0 ? 3 : c >= 0xe0 ? 2 : c >= 0xc0 ? 1 : 0, i = (c &= more ? 0x3f >> more : 0x7f, 0); i < more && (*s & 0xc0) == 0x80; ++i)
            c = c << 6 | (*s++ & 0x3f);
        dst[n++] = (wchar_t)c;
    }
    dst[n] = 0;
#else
    MultiByteToWideChar(CP_UTF8, 0, src, -1, dst, (int)dstsize);
#endif
}
}

namespace NRadEngine {
void CSysString::FromWideChar(char *__restrict dst, const wchar_t *__restrict src, unsigned __int64 dstsize) {
#ifdef LEQ_ANDROID
    FromWideCharFast(dst, src, dstsize);
#else
    WideCharToMultiByte(0, 0, src, -1, dst, (int)dstsize, nullptr, nullptr);
#endif
}
}

namespace NRadEngine {
void CSysString::FromWideCharFast(char *__restrict dst, const wchar_t *__restrict src, unsigned __int64 dstsize) {
    const unsigned __int64 len = CMath::Min(dstsize - 1, Length(src));
    unsigned __int64 i;
    for (i = 0; i < len; ++i)
        dst[i] = (char)src[i];
    dst[len] = 0;
}
}
namespace NRadEngine {

bool CSysString::IsUTF8TwoByte(const unsigned char *start) {
    return (start[0] & 0xe0) == 0xc0 && (start[1] & 0xc0) == 0x80;
}

bool CSysString::IsUTF8ThreeByte(const unsigned char *start) {
    return (start[0] & 0xf0) == 0xe0 && (start[1] & 0xc0) == 0x80 && (start[2] & 0xc0) == 0x80;
}

unsigned short CSysString::UTF8TwoByteDecimal(const unsigned char *str, unsigned int index) {
    const unsigned char first = str[index];
    if (first >= 0x80)
        return str[index + 1];
    return ((unsigned char)(first ^ 0xc0) << 6) + (unsigned char)(str[index + 1] ^ 0x80);
}

unsigned short CSysString::UTF8ThreeByteDecimal(const unsigned char *str, unsigned int index) {
    const unsigned char first = str[index] ^ 0xe0;
    const unsigned char second = str[index + 1] ^ 0x80;
    const unsigned char third = str[index + 2] ^ 0x80;
    return (((first << 6) + second) << 6) + third;
}
}

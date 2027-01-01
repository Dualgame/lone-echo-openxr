// Android twin of csystime_win_xb1.cpp. A tick is 100 ns, as on current Windows: tick * 1000000 stays inside 64 bits for weeks.
#include "containers/cfixedstring.h"
#include "os/csystime.h"
#include <time.h>

namespace NRadEngine {
unsigned __int64 CSysTime::GetTick() {
    timespec ts;
    ::clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 10000000ull + ts.tv_nsec / 100;
}
unsigned __int64 CSysTime::GetTicksPerSecond() { return 10000000; }
unsigned __int64 CSysTime::GetInstructionCounter() { return GetTick(); }
unsigned __int64 CSysTime::GetInstructionFrequency() { return GetTicksPerSecond(); }
void CSysTime::Init() { tick_min = tick_cur = GetTick(); }
void CSysTime::Shutdown() {}
__int64 CSysTime::GetTime() { return ::time(nullptr); }
int CSysTime::GetTime32() { return (int)::time(nullptr); }

static void FromTm(CSysTime::SSystemTime &out, const tm &in) {
    out.year = (unsigned short)(in.tm_year + 1900);
    out.month = (unsigned short)(in.tm_mon + 1);
    out.day = (unsigned short)in.tm_mday;
    out.hour = (unsigned short)in.tm_hour;
    out.minute = (unsigned short)in.tm_min;
    out.second = (unsigned short)in.tm_sec;
}
void CSysTime::UnixTimeToSystemTimeLtz(SSystemTime &systime, __int64 time) {
    const time_t t = time;
    tm info;
    FromTm(systime, *::localtime_r(&t, &info));
}
void CSysTime::UnixTimeToSystemTimeUtc(SSystemTime &systime, __int64 time) {
    const time_t t = time;
    tm info;
    FromTm(systime, *::gmtime_r(&t, &info));
}
__int64 CSysTime::UnixTimeFromSystemTimeUtc(const SSystemTime &in) {
    tm info = {};
    info.tm_year = in.year - 1900;
    info.tm_mon = in.month - 1;
    info.tm_mday = in.day;
    info.tm_hour = in.hour;
    info.tm_min = in.minute;
    info.tm_sec = in.second;
    return ::timegm(&info);
}
void CSysTime::GetFileTimeString(__int64 time, CFixedStringT<64> &str) {
    const time_t t = time / 10000000 - 11644473600ll;
    tm info;
    ::strftime(str.data, 64, "%m/%d/%Y %I:%M %p", ::localtime_r(&t, &info));
}
void CSysTime::GetSystemTimeLtz(SSystemTime &time) { UnixTimeToSystemTimeLtz(time, GetTime()); }
}  // namespace NRadEngine

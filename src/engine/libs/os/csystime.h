#pragma once

namespace NRadEngine {

template <unsigned __int64 N> class CFixedStringT;

class CSysTime {
public:
    struct SSystemTime {
        unsigned short year;
        unsigned short month;
        unsigned short day;
        unsigned short hour;
        unsigned short minute;
        unsigned short second;
    };
protected:
    static unsigned __int64 tick_cur;
    static unsigned __int64 tick_min;
    static unsigned __int64 frame_cur;
    static unsigned __int64 frame_acc;
    static unsigned __int64 frametime_cur;
    static unsigned __int64 frametime_min;
    static unsigned __int64 frametime_max;
    static unsigned __int64 frametime_acc;
    static float fps;
public:
    static void Init();
    static void Shutdown();
    static void StartFrame();
    static unsigned int GetFrameNumber();
    static float GetCurrentFPS();
    static void GetSystemTimeLtz(SSystemTime &);
    static void GetSystemTimeUtc(SSystemTime &);
    static void GetFileTimeString(__int64, ::NRadEngine::CFixedStringT<64> &);
    static __int64 GetTime();
    static RAD_LONG GetTime32();
    static __int64 GetTime64();
    static __int64 GetFileTime();
    static unsigned __int64 GetTick();
    static unsigned __int64 GetTicksPerSecond();
    static unsigned __int64 GetInstructionCounter();
    static unsigned __int64 GetInstructionFrequency();
    static unsigned __int64 GetTickMs() { return GetInstructionCounter() * 1000 / GetInstructionFrequency(); }
    static unsigned __int64 GetTickUs();
    static __int64 UtcOffset();
    static __int64 UnixTimeToFileTime(__int64);
    static __int64 FileTimeToUnixTime(__int64);
    static void UnixTimeToSystemTimeLtz(SSystemTime &, __int64);
    static __int64 UnixTimeFromSystemTimeLtz(const SSystemTime &);
    static void UnixTimeToSystemTimeUtc(SSystemTime &, __int64);
    static __int64 UnixTimeFromSystemTimeUtc(const SSystemTime &);
    static unsigned int SystemTimeFromString(SSystemTime &, const char *, const char *);
    static __int64 UnixTimeFromStringLtz(const char *, const char *);
    static __int64 UnixTimeFromStringUtc(const char *, const char *);
    static unsigned __int64 IcGetElapsedUs(unsigned __int64 start, unsigned __int64 current) {
        static unsigned __int64 tickfrequency = GetTicksPerSecond();
        unsigned __int64 delta = current - start;
        return delta * 1000000 / tickfrequency;
    }
    static unsigned __int64 IcGetElapsedUs(unsigned __int64 start) { return IcGetElapsedUs(start, GetInstructionCounter()); }
};
static_assert(sizeof(CSysTime::SSystemTime) == 12, "sizeof NRadEngine::CSysTime::SSystemTime");

}
namespace NRadEngine {
inline unsigned __int64 CSysTime::GetTickUs()
{
    unsigned __int64 ticks = GetTick() * 1000000;
    unsigned __int64 frequency = GetTicksPerSecond();
    return ticks / frequency;
}
}

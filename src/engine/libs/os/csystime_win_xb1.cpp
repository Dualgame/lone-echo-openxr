#include <windows.h>
#include <time.h>
#include "os/csysstring.h"
#include "resource/cresource.h"
#include "resource/cresourceinstance.h"
#include "runtime/cpassthroughresource.h"
#include "animation/cskeletonresource.h"
#include "gs/cgtexturestreamingresource.h"
#include "gs/cgstandaloneshader.h"
#include "gs/cgfseffectsresource.h"
#include "gs/cgmeshlistresource.h"
#include "gs/cgvisibilityresource.h"
#include "engine/libs/simd/intrin_x86.h"
#include "animation/canimsetresource.h"
#include "runtime/cquantizerresource.h"
#include "archive/carchiveresource.h"
#include "containers/cfixedstring.h"
#include "os/csystime.h"
extern "C" __declspec(dllimport) unsigned int __stdcall timeBeginPeriod(unsigned int);
extern "C" __declspec(dllimport) unsigned int __stdcall timeEndPeriod(unsigned int);

namespace NRadEngine {

void CSysTime::Init()
{
    QueryPerformanceCounter((LARGE_INTEGER *)&tick_cur);
    tick_min = tick_cur;
    timeBeginPeriod(1);
}

void CSysTime::Shutdown()
{
    timeEndPeriod(1);
}

void CSysTime::StartFrame()
{
    ++frame_cur;
    ++frame_acc;
    unsigned __int64 tick;
    QueryPerformanceCounter((LARGE_INTEGER *)&tick);
    frametime_cur = tick - tick_cur;
    tick_cur = tick;
    frametime_min = CMath::Min(frametime_cur, frametime_min);
    frametime_max = CMath::Max(frametime_cur, frametime_max);
    frametime_acc += frametime_cur;
    const unsigned __int64 freq = GetTicksPerSecond();
    if (frametime_acc > (freq >> 3)) {
        fps = (float)freq / ((float)frametime_acc / (float)frame_acc);
        frametime_acc = 0;
        frame_acc = 0;
    }
}

__int64 CSysTime::GetTime()
{
    return time(nullptr);
}

RAD_LONG CSysTime::GetTime32()
{
    return _time32(nullptr);
}

__int64 CSysTime::GetTime64()
{
    return _time64(nullptr);
}

__int64 CSysTime::GetFileTime()
{
    FILETIME filetime;
    GetSystemTimeAsFileTime(&filetime);
    ULARGE_INTEGER value;
    value.HighPart = filetime.dwHighDateTime;
    value.LowPart = filetime.dwLowDateTime;
    return value.QuadPart;
}

unsigned __int64 CSysTime::GetTick()
{
    LARGE_INTEGER time;
    time.QuadPart = 0;
    if (QueryPerformanceCounter(&time) == FALSE)
        return 0;
    return time.QuadPart;
}

unsigned __int64 CSysTime::GetTicksPerSecond()
{
    LARGE_INTEGER freq;
    freq.QuadPart = 0;
    if (QueryPerformanceFrequency(&freq) == FALSE)
        return 1;
    return freq.QuadPart;
}

unsigned __int64 CSysTime::GetInstructionCounter()
{
    return GetTick();
}

unsigned __int64 CSysTime::GetInstructionFrequency()
{
    return GetTicksPerSecond();
}

void CSysTime::UnixTimeToSystemTimeLtz(SSystemTime &systime, __int64 time)
{
    tm timeinfo;
    localtime_s(&timeinfo, &time);
    systime.year = (unsigned short)(timeinfo.tm_year + 1900);
    systime.month = (unsigned short)(timeinfo.tm_mon + 1);
    systime.day = (unsigned short)timeinfo.tm_mday;
    systime.hour = (unsigned short)timeinfo.tm_hour;
    systime.minute = (unsigned short)timeinfo.tm_min;
    systime.second = (unsigned short)timeinfo.tm_sec;
}

void CSysTime::UnixTimeToSystemTimeUtc(SSystemTime &systime, __int64 time)
{
    tm timeinfo;
    gmtime_s(&timeinfo, &time);
    systime.year = (unsigned short)(timeinfo.tm_year + 1900);
    systime.month = (unsigned short)(timeinfo.tm_mon + 1);
    systime.day = (unsigned short)timeinfo.tm_mday;
    systime.hour = (unsigned short)timeinfo.tm_hour;
    systime.minute = (unsigned short)timeinfo.tm_min;
    systime.second = (unsigned short)timeinfo.tm_sec;
}
}

namespace NRadEngine {
void CSysTime::GetSystemTimeLtz(SSystemTime &time) {
    _SYSTEMTIME systime;
    GetLocalTime(&systime);
    time.year = systime.wYear;
    time.month = systime.wMonth;
    time.day = systime.wDay;
    time.hour = systime.wHour;
    time.minute = systime.wMinute;
    time.second = systime.wSecond;
}
}
namespace NRadEngine {

__int64 CSysTime::UnixTimeFromSystemTimeUtc(const SSystemTime &intime)
{
    SYSTEMTIME systime;
    systime.wYear = intime.year;
    systime.wMonth = intime.month;
    systime.wDay = intime.day;
    systime.wHour = intime.hour;
    systime.wMinute = intime.minute;
    systime.wSecond = intime.second;

    FILETIME utcfiletime;
    SystemTimeToFileTime(&systime, &utcfiletime);

    LARGE_INTEGER filetime;
    filetime.LowPart = utcfiletime.dwLowDateTime;
    filetime.HighPart = utcfiletime.dwHighDateTime;
    return FileTimeToUnixTime(filetime.QuadPart);
}

}

namespace NRadEngine {
void CSysTime::GetFileTimeString(__int64 time, CFixedStringT<64> &str)
{
    ULARGE_INTEGER value;
    value.QuadPart = time;
    FILETIME filetime;
    filetime.dwHighDateTime = value.HighPart;
    filetime.dwLowDateTime = value.LowPart;
    FILETIME localtime;
    FileTimeToLocalFileTime(&filetime, &localtime);
    SYSTEMTIME systime;
    FileTimeToSystemTime(&localtime, &systime);
    CFixedStringT<64> timestr;
    CFixedStringT<64> date;
    GetTimeFormatA(LOCALE_SYSTEM_DEFAULT, TIME_NOSECONDS, &systime, 0, timestr.Ascii(), int(timestr.Size()));
    GetDateFormatA(LOCALE_SYSTEM_DEFAULT, 0, &systime, 0, date.Ascii(), int(date.Size()));
    str = date;
    str += " ";
    str += timestr;
}
}
namespace NRadEngine {
void CSysTime::GetSystemTimeUtc(SSystemTime &time) {
    _SYSTEMTIME systime;
    ::GetSystemTime(&systime);
    time.year = systime.wYear;
    time.month = systime.wMonth;
    time.day = systime.wDay;
    time.hour = systime.wHour;
    time.minute = systime.wMinute;
    time.second = systime.wSecond;
}
}

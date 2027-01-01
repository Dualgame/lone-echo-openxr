#pragma once
#include "engine/libs/os/csystime.h"
#ifndef LEQ_ANDROID
#include <windows.h>
#endif

namespace NRadEngine {

float d_(unsigned __int64);

class CTimer {
public:
    unsigned __int64 seconds;
    unsigned __int64 ticks;
    unsigned __int64 millisecs;
    unsigned __int64 microsecs;
protected:
    static unsigned __int64 TimerQuery();
public:
    CTimer() : seconds(0), ticks(0), millisecs(0), microsecs(0) {}
    unsigned __int64 SavedSeconds() const { return seconds; }
    unsigned __int64 SavedTicks() const;
    unsigned __int64 SavedMilliSeconds() const { return millisecs; }
    unsigned __int64 SavedMicroSeconds() const { return microsecs; }
    void SetSavedSeconds(unsigned __int64 v) { seconds = v; }
    void SetSavedTicks(unsigned __int64);
    void SetSavedMilliSeconds(unsigned __int64 v) { millisecs = v; }
    void SetSavedMicroSeconds(unsigned __int64 v) { microsecs = v; }
    static unsigned __int64 Seconds();
    static unsigned __int64 Ticks();
    static unsigned __int64 MilliSeconds();
    static unsigned __int64 MicroSeconds();
    static float SecondsF();
    void RememberSeconds();
    void RememberTicks();
    void RememberMilliSeconds() { SetSavedMilliSeconds(MilliSeconds()); }
    void RememberMicroSeconds() { microsecs = MicroSeconds(); }
    void SubtractSeconds(unsigned __int64);
    void SubtractTicks(unsigned __int64);
    void SubtractMilliSeconds(unsigned __int64);
    void SubtractMicroSeconds(unsigned __int64 v) { microsecs -= v; }
    void RememberSecondsF();
    unsigned __int64 DeltaSeconds() const;
    unsigned __int64 DeltaTicks() const;
    unsigned __int64 DeltaMilliSeconds() const;
    unsigned __int64 DeltaMicroSeconds() const;
    float DeltaSecondsF() const;
    void DelaySeconds(unsigned __int64);
    void DelayTicks(unsigned __int64);
    void DelayMilliSeconds(unsigned __int64);
    void DelayMicroSeconds(unsigned __int64);
    static unsigned int ForcedMode();
    static unsigned __int64 ForcedTime();
    static void SetForcedMode(unsigned int);
    static void AdvanceForcedTime();
};
static_assert(sizeof(::NRadEngine::CTimer) == 32, "sizeof NRadEngine::CTimer");

class CProfileTimer {
protected:
    static unsigned __int64 frequency;
public:
    unsigned __int64 counter;
    CProfileTimer();
    static unsigned __int64 Sample() { return CSysTime::GetInstructionCounter(); }
    static unsigned __int64 ToMic(unsigned __int64 t) { return t * 1000000 / frequency; }
    static unsigned __int64 ToMil(unsigned __int64 t) { return t * 1000 / frequency; }
    static unsigned __int64 ToSec(unsigned __int64);
    static float ToSecF(unsigned __int64 t) { return static_cast<float>(t) / static_cast<float>(frequency); }
    unsigned __int64 Saved() const { return counter; }
    void SetSaved(unsigned __int64 v) { counter = v; }
    void Save() { counter = Sample(); }
    unsigned __int64 Delta() const;
    unsigned __int64 DeltaAsMicroSeconds() const { return ToMic(Delta()); }
    unsigned __int64 DeltaAsMilliSeconds() const { return ToMil(Delta()); }
    unsigned __int64 DeltaAsSeconds() const;
    float DeltaAsSecondsF() const { return ToSecF(Delta()); }
};
static_assert(sizeof(::NRadEngine::CProfileTimer) == 8, "sizeof NRadEngine::CProfileTimer");

}

inline void NRadEngine::CTimer::RememberSecondsF() { RememberMilliSeconds(); }

inline void NRadEngine::CTimer::RememberSeconds() { SetSavedSeconds(Seconds()); }

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CProfileTimer::CProfileTimer() : counter(0) {}

inline unsigned __int64 NRadEngine::CTimer::SavedTicks() const { return ticks; }
inline void NRadEngine::CTimer::SetSavedTicks(unsigned __int64 a0) { ticks = a0; }
#include <stddef.h>
namespace NRadEngine {
class CMethodTimer : public ::NRadEngine::CProfileTimer {
public:
    const char * name;
    unsigned __int64 budgetms;
    CMethodTimer(const char *, unsigned __int64);
    ~CMethodTimer();
};
}
static_assert(sizeof(::NRadEngine::CMethodTimer) == 24, "sizeof NRadEngine::CMethodTimer");
static_assert(offsetof(::NRadEngine::CMethodTimer, name) == 8, "offsetof NRadEngine::CMethodTimer::name");
static_assert(offsetof(::NRadEngine::CMethodTimer, budgetms) == 16, "offsetof NRadEngine::CMethodTimer::budgetms");

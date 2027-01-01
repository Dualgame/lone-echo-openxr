#pragma once
#include "os/thread/csysthread_win_xb1.h"
#include <stddef.h>
#include "essentials/padding.h"
namespace NRadEngine {
class CMutex {
public:
    struct SLock;
    volatile RAD_LONG lock;
    ::NRadEngine::SPad<4> pad0;
    CMutex();
    unsigned int IsLocked() const;
    unsigned int Lock();
    void Unlock();
};
}
static_assert(sizeof(::NRadEngine::CMutex) == 8, "sizeof NRadEngine::CMutex");
static_assert(offsetof(::NRadEngine::CMutex, lock) == 0, "offsetof NRadEngine::CMutex::lock");
static_assert(offsetof(::NRadEngine::CMutex, pad0) == 4, "offsetof NRadEngine::CMutex::pad0");

namespace NRadEngine {

inline unsigned int CMutex::Lock() { return CSysThread::AtomicUpdateVariable32(&lock, 0, 1); }
inline void CMutex::Unlock() { lock = 0; }

}
namespace NRadEngine {
inline CMutex::CMutex() : lock(0) {}
}

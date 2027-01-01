#pragma once
#include "os/thread/csysthread.h"
#ifdef LEQ_ANDROID
#include "leq_spin.h"
#endif
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

namespace NRadEngine {

class __declspec(align(64)) CSpinLock {
public:
    volatile RAD_LONG data;
    char padding[60];
    CSpinLock() : data(0) {}
#ifdef LEQ_ANDROID
    void Lock() { ::NLeq::SpinLock(&data); }
    void Unlock() { ::NLeq::SpinUnlock(&data); }
#else
    void Lock() {
        while (1) {
            while (data) {
            }
            if (CSysThread::AtomicUpdateVariable32(&data, 0, 1))
                break;
        }
    }
    void Unlock() { RAD_ASSERT(data == 1); data = 0; }
#endif
    unsigned int AttemptLock() { return CSysThread::AtomicUpdateVariable32(&data, 0, 1); }
};

}

// Android twin of csysthread_win.cpp and csysthread_win_xb1.cpp
#include "os/thread/csysthread.h"
#include "engine/libs/essentials/inspect.h"
#include <errno.h>
#include <pthread.h>
#include <sched.h>
#include <sys/resource.h>
#include <sys/syscall.h>
#include <time.h>
#include <unistd.h>

namespace NRadEngine {
extern const unsigned __int64 kThreadStackSize;
static_assert(sizeof(pthread_mutex_t) <= sizeof(CSysThreadMutex), "CSysThreadMutex");

static unsigned __int64 Now() {
    timespec ts;
    ::clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1000000000ull + ts.tv_nsec;
}
static timespec Deadline(unsigned __int64 msec) {
    const unsigned __int64 t = Now() + (msec > 0xffffffffull ? 0xffffffffull : msec) * 1000000ull;
    timespec ts = {(time_t)(t / 1000000000ull), (long)(t % 1000000000ull)};
    return ts;
}
static void CreateCond(pthread_cond_t *cond) {
    pthread_condattr_t attr;
    ::pthread_condattr_init(&attr);
    ::pthread_condattr_setclock(&attr, CLOCK_MONOTONIC);
    ::pthread_cond_init(cond, &attr);
    ::pthread_condattr_destroy(&attr);
}

// One object behind every waitable handle: event, thread end, semaphore, named mutex
struct SWaitable {
    pthread_mutex_t mutex;
    pthread_cond_t cond;
    unsigned int count;
    unsigned int manualreset;
    // threads only
    pthread_t thread;
    pid_t tid;
    int references;
    __int64 (*callback)(void *);
    void *data;
    char name[16];

    SWaitable(unsigned int count_, unsigned int manual) : count(count_), manualreset(manual), thread(), tid(0), references(1), callback(0), data(0), name() {
        ::pthread_mutex_init(&mutex, 0);
        CreateCond(&cond);
    }
    ~SWaitable() {
        ::pthread_cond_destroy(&cond);
        ::pthread_mutex_destroy(&mutex);
    }
    void Signal(bool add) {
        ::pthread_mutex_lock(&mutex);
        count = add ? count + 1 : 1;
        if (manualreset)
            ::pthread_cond_broadcast(&cond);
        else
            ::pthread_cond_signal(&cond);
        ::pthread_mutex_unlock(&mutex);
    }
    unsigned int Wait(unsigned __int64 msec) {
        ::pthread_mutex_lock(&mutex);
        const bool forever = msec == (unsigned __int64)-1 || (unsigned int)msec == 0xffffffffu;
        const timespec end = forever || !msec ? timespec() : Deadline(msec);
        while (!count && msec)
            if (forever)
                ::pthread_cond_wait(&cond, &mutex);
            else if (::pthread_cond_timedwait(&cond, &mutex, &end) == ETIMEDOUT)
                break;
        const unsigned int ok = count != 0;
        if (ok && !manualreset)
            --count;
        ::pthread_mutex_unlock(&mutex);
        return ok;
    }
    void Release() {
        if (__atomic_sub_fetch(&references, 1, __ATOMIC_ACQ_REL) == 0)
            delete this;
    }
};

void CSysThread::PrecisionSleep(unsigned __int64 usec) {
    if (usec == 0) {
        YieldThread();
        return;
    }
    LEQ_ZONE("wait: sleep");
    const unsigned __int64 start = Now();
    if (usec >= 2000) {
        const unsigned __int64 coarse = (usec - 1000) * 1000;
        timespec ts = {(time_t)(coarse / 1000000000ull), (long)(coarse % 1000000000ull)};
        ::nanosleep(&ts, 0);
    }
    SpinSleep(start, 1000000000ull, usec * 1000);
}
void CSysThread::SpinSleep(unsigned __int64 usec) { SpinSleep(Now(), 1000000000ull, usec * 1000); }
void CSysThread::SpinSleep(unsigned __int64 start, unsigned __int64 freq, unsigned __int64 waitticks) {
    const unsigned __int64 kMinYieldTicks = freq * 100 / 1000000;
    unsigned __int64 elapsedticks;
    do {
        elapsedticks = Now() - start;
        if (elapsedticks + kMinYieldTicks < waitticks)
            YieldThread();
    } while (elapsedticks < waitticks);
}
void CSysThread::Sleep(unsigned __int64 msec) {
    if (!msec) {
        ::sched_yield();
        return;
    }
    LEQ_ZONE("wait: sleep");
    timespec ts = {(time_t)(msec / 1000), (long)(msec % 1000 * 1000000)};
    ::nanosleep(&ts, 0);
}
void CSysThread::YieldThread() { ::sched_yield(); }

static void *ThreadStart(void *arg) {
    SWaitable *self = (SWaitable *)arg;
    ::pthread_setname_np(::pthread_self(), self->name);
    ::pthread_mutex_lock(&self->mutex);
    self->tid = ::gettid();
    ::pthread_cond_broadcast(&self->cond);
    ::pthread_mutex_unlock(&self->mutex);
    self->callback(self->data);
    self->Signal(false);
    self->Release();
    return 0;
}
void CSysThread::GenerateThread(unsigned __int64 &thread, unsigned __int64 &id, __int64 (*callback)(void *), void *data, const char *name, unsigned __int64 stacksize) {
    SWaitable *self = new SWaitable(0, 1);
    self->references = 2;
    self->callback = callback;
    self->data = data;
    if (name) {
        ::strncpy(self->name, name, sizeof(self->name) - 1);
        self->name[sizeof(self->name) - 1] = 0;
    }
    if (!stacksize)
        stacksize = kThreadStackSize;
    pthread_attr_t attr;
    ::pthread_attr_init(&attr);
    ::pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    ::pthread_attr_setstacksize(&attr, (stacksize < 0x40000 ? 0x40000 : stacksize + 0xffff) & ~0xffffull);
    const int err = ::pthread_create(&self->thread, &attr, ThreadStart, self);
    ::pthread_attr_destroy(&attr);
    if (err) {
        delete self;
        thread = id = 0;
        return;
    }
    ::pthread_mutex_lock(&self->mutex);
    while (!self->tid)
        ::pthread_cond_wait(&self->cond, &self->mutex);
    id = (unsigned __int64)self->tid;
    ::pthread_mutex_unlock(&self->mutex);
    thread = (unsigned __int64)self;
}
__int64 CSysThread::WaitForThreadToEnd(const unsigned __int64 &thread) {
    if (thread)
        ((SWaitable *)thread)->Wait((unsigned __int64)-1);
    return 0;
}
void CSysThread::CloseThread(const unsigned __int64 &thread) {
    WaitForThreadToEnd(thread);
    if (thread)
        ((SWaitable *)thread)->Release();
}
void CSysThread::SetLowPriority(const unsigned __int64 &thread) {
    if (thread)
        ::setpriority(PRIO_PROCESS, ((SWaitable *)thread)->tid, 10);
}
void CSysThread::SetAffinityMask(const unsigned __int64 &, unsigned __int64) {}  // PC core numbers: the scheduler of the headset knows its cores better
void CSysThread::GetCurThreadId(unsigned __int64 &threadid) { threadid = (unsigned __int64)::gettid(); }

void CSysThread::CreateMutex(CSysThreadMutex &mutex) {
    pthread_mutexattr_t attr;
    ::pthread_mutexattr_init(&attr);
    ::pthread_mutexattr_settype(&attr, PTHREAD_MUTEX_RECURSIVE);  // as a CRITICAL_SECTION
    ::pthread_mutex_init((pthread_mutex_t *)&mutex, &attr);
    ::pthread_mutexattr_destroy(&attr);
}
void CSysThread::DestroyMutex(CSysThreadMutex &mutex) { ::pthread_mutex_destroy((pthread_mutex_t *)&mutex); }
void CSysThread::LockMutex(CSysThreadMutex &mutex) {
    if (NLeq::Prof()) {
        if (::pthread_mutex_trylock((pthread_mutex_t *)&mutex) == 0)
            return;
        LEQ_ZONE("wait for a mutex");
        ::pthread_mutex_lock((pthread_mutex_t *)&mutex);
        return;
    }
    ::pthread_mutex_lock((pthread_mutex_t *)&mutex);
}
unsigned int CSysThread::TryLockMutex(CSysThreadMutex &mutex) { return ::pthread_mutex_trylock((pthread_mutex_t *)&mutex) == 0; }
void CSysThread::UnlockMutex(CSysThreadMutex &mutex) { ::pthread_mutex_unlock((pthread_mutex_t *)&mutex); }

// One process per app: a named mutex is always free
unsigned int CSysThread::CreateNamedMutex(unsigned __int64 &mutex, const char *, unsigned int) {
    mutex = 1;
    return 1;
}
void CSysThread::CloseNamedMutex(unsigned __int64 &) {}
void CSysThread::UnlockNamedMutex(unsigned __int64 &) {}

// CONDITION_VARIABLE has 8 bytes, pthread_cond_t 48
void CSysThread::CreateCondition(unsigned __int64 &condvar) {
    pthread_cond_t *cond = new pthread_cond_t;
    CreateCond(cond);
    condvar = (unsigned __int64)cond;
}
void CSysThread::DestroyCondition(unsigned __int64 &condvar) {
    pthread_cond_t *cond = (pthread_cond_t *)condvar;
    if (cond) {
        ::pthread_cond_destroy(cond);
        delete cond;
    }
    condvar = 0;
}
unsigned int CSysThread::WaitCondition(unsigned __int64 &condvar, CSysThreadMutex &mutex, unsigned __int64 msec) {
    pthread_cond_t *cond = (pthread_cond_t *)condvar;
    if (msec == (unsigned __int64)-1)
        return ::pthread_cond_wait(cond, (pthread_mutex_t *)&mutex) == 0;
    const timespec end = Deadline(msec);
    return ::pthread_cond_timedwait(cond, (pthread_mutex_t *)&mutex, &end) == 0;
}
void CSysThread::SignalConditionAll(unsigned __int64 &condvar) { ::pthread_cond_broadcast((pthread_cond_t *)condvar); }

void CSysThread::CreateWaitEvent(unsigned __int64 &handle, unsigned int startsignaled, unsigned int manualreset) { handle = (unsigned __int64)new SWaitable(startsignaled ? 1 : 0, manualreset); }
void CSysThread::DestroyWaitEvent(unsigned __int64 handle) { delete (SWaitable *)handle; }
unsigned int CSysThread::WaitOnEvent(unsigned __int64 handle, unsigned __int64 timeoutms) { return ((SWaitable *)handle)->Wait(timeoutms); }
void CSysThread::SignalWaitEvent(unsigned __int64 handle) { ((SWaitable *)handle)->Signal(false); }

int CSysThread::CreateTLS() {
    pthread_key_t key;
    return ::pthread_key_create(&key, 0) == 0 ? (int)(key & 0x7fffffff) : -1;  // bionic sets the top bit of a valid key
}
void CSysThread::DestroyTLS(int handle) { ::pthread_key_delete((pthread_key_t)(handle | 0x80000000)); }
void CSysThread::SetTLS(int handle, void *data) { ::pthread_setspecific((pthread_key_t)(handle | 0x80000000), data); }
void *CSysThread::GetTLS(int handle) { return ::pthread_getspecific((pthread_key_t)(handle | 0x80000000)); }
}  // namespace NRadEngine

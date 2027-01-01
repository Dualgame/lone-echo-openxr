#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
#include <intrin.h>
#include "essentials/csymbol64.h"
#include "essentials/cmemory.h"
#include "containers/ctable.h"
#include "containers/cringbuffer.h"
#include "os/thread/csysthread_win_xb1.h"
#include "threading/cthread.h"
#include "threading/cthreaddata.h"
#include "threading/cwaitevent.h"
#include "threading/clockfreequeue.h"

namespace NRadEngine {

class CTaskScheduler;
class CTaskKernel;

enum ETaskGroupSyncOption : int { eTaskGroupSyncGroupOnly = 0, eTaskGroupSyncAny = 1, eTaskGroupSyncSpinWait = 2 };
enum ETaskPriority : int { eTaskPriorityHigh = 0, eTaskPriorityNormal = 1, eTaskPriorityLow = 2, eTaskPriorityBackground = 3, eMaxTaskPriorities = 4 };

struct TTaskGroup {
    __int64 value;
    TTaskGroup() : value(0) {}
    TTaskGroup(__int64 v) : value(v) {}
};
static_assert(sizeof(::NRadEngine::TTaskGroup) == 8, "sizeof NRadEngine::TTaskGroup");
struct TTaskGroupPadded : public TTaskGroup {
    unsigned char pad[56];
    TTaskGroupPadded() {}
    TTaskGroupPadded(__int64 v) : TTaskGroup(v) {}
};
static_assert(sizeof(::NRadEngine::TTaskGroupPadded) == 64, "sizeof NRadEngine::TTaskGroupPadded");

struct STask {
    void (*callback)(CTaskKernel &, const STask &);
    void *mem;
    unsigned __int64 size;
    unsigned int mask;
    unsigned int pcolor;
    const char *pname;
    volatile TTaskGroup *sync;
    volatile TTaskGroup *group;
};
static_assert(sizeof(::NRadEngine::STask) == 56, "sizeof NRadEngine::STask");

struct STaskInterface {
    volatile RAD_LONG refcount;
    volatile RAD_LONG state;
    void *task;
    static STaskInterface *AllocInterface(CTaskScheduler *);
    static void FreeInterface(CTaskScheduler *, STaskInterface *);
};
static_assert(sizeof(::NRadEngine::STaskInterface) == 16, "sizeof NRadEngine::STaskInterface");

template <class T> struct STaskParams {
    T task;
    STaskInterface *taskinterface;
    volatile RAD_LONG *barrier;
};
enum : unsigned __int64 { kTaskParamsAlign = 64 };
template <class T> struct STaskParamsSize {
    enum : unsigned __int64 { value = (sizeof(STaskParams<T>) + kTaskParamsAlign - 1) & ~(unsigned __int64)(kTaskParamsAlign - 1) };
};

template <class T> class CTaskTarget {
public:
    CTaskScheduler *s;
    STaskInterface *p;
    CTaskTarget() : s(0), p(0) {}
    CTaskTarget(const CTaskTarget &o) : s(o.s), p(o.p) {
        if (p)
            CSysThread::AtomicIncrementVariable32(&p->refcount);
    }
    CTaskTarget(CTaskScheduler *s_, STaskInterface *p_) : s(s_), p(p_) {
        RAD_ASSERT(s != 0);
        if (p_)
            CSysThread::AtomicIncrementVariable32(&p_->refcount);
    }
    ~CTaskTarget() { Reset(); }
    CTaskTarget &operator=(const CTaskTarget &);
    void Reset() {
        if (Valid() && CSysThread::AtomicDecrementVariable32(&p->refcount) == 1)
            STaskInterface::FreeInterface(s, p);
        s = 0;
        p = 0;
    }
    unsigned int Sync();
    unsigned int Cancel();
    unsigned int Valid() const { return p != 0; }
    unsigned int Running() const;
};

class CTaskKernelSleep {
public:
    CSysThreadMutex mutex;
    unsigned __int64 condvar;
    unsigned int wakeuprequest = 0;
    unsigned int wakeup = 1;
    void Initialize();
    void Shutdown();
    void GoToSleep();
    void WakeUp();
};
static_assert(sizeof(::NRadEngine::CTaskKernelSleep) == 56, "sizeof NRadEngine::CTaskKernelSleep");

class CTaskKernel {
public:
    CTaskScheduler *sched;
    CLockFreeQueue<STask> queue;
    CLockFreeQueue<STask> *reject;
    CTable<CLockFreeQueue<STask> *> queues;
    unsigned int coreid;
    unsigned int flags;
    CWaitEvent wevent;

protected:
    static void WaitEventTask(CTaskKernel &, const STask &);
    void ReEnqueue(CLockFreeQueue<STask> &, const STask &);

public:
    CTaskKernel();
    ~CTaskKernel();
    static CSymbol64 ID();
    CTaskScheduler &Scheduler() { return *sched; }
    const CLockFreeQueue<STask> &LocalTaskQueue() const { return queue; }
    CLockFreeQueue<STask> &LocalTaskQueue() { return queue; }
    unsigned int CoreID() const;
    unsigned int CoreMask() const;
    unsigned int MainCore() const { return flags & 1; }
    unsigned int PendingTask() const;
    void Initialize(CTaskScheduler *, unsigned __int64, unsigned __int64, CLockFreeQueue<STask> *);
    void Shutdown();
    void SetRejectionQueue(CLockFreeQueue<STask> &);
    void AddExternalQueue(CLockFreeQueue<STask> &);
    unsigned int AddTask(void (*)(CTaskKernel &, const STask &), void *, unsigned __int64, TTaskGroup *, TTaskGroup *, unsigned int,
                         unsigned int, ETaskPriority, const char *, unsigned int);
    unsigned int ExecuteTask(const volatile TTaskGroup *);
    unsigned int IsGroupFinished(const volatile TTaskGroup *);
    void SyncOnGroup(const volatile TTaskGroup *, ETaskGroupSyncOption, const char *);
    unsigned int Sleep(unsigned __int64);
    unsigned int Wait();
    void SignalResume();
    bool HasAnyTasks() const;
    template <class T> static void Entry(CTaskKernel &, const STask &);
    template <class T>
    CTaskTarget<T> WriteTask(const T &, TTaskGroup *, TTaskGroup *, unsigned int, unsigned int, ETaskPriority, const char *, unsigned int);
};
static_assert(sizeof(::NRadEngine::CTaskKernel) == 432, "sizeof NRadEngine::CTaskKernel");

class CTaskKernelThread : public CThread {
public:
    CTaskKernel kernel;
    CTaskKernelSleep *autosleep;
    CTaskKernelThread();
    virtual void Main();
    CTaskKernel &Kernel() { return kernel; }
    const CTaskKernel &Kernel() const { return kernel; }
    virtual const char *ThreadName() const;
    void EnableAutoSleep(CTaskKernelSleep &s) { autosleep = &s; }
};
static_assert(sizeof(::NRadEngine::CTaskKernelThread) == 480, "sizeof NRadEngine::CTaskKernelThread");

template <class T> void CTaskKernel::Entry(CTaskKernel &kernel, const STask &stask) {
    STaskParams<T> *params = (STaskParams<T> *)stask.mem;
    STaskInterface *ti = params->taskinterface;
    while (1) {
        if (CSysThread::AtomicUpdateVariable32(&ti->state, 0, 1)) {
            T task = params->task;
            _ReadWriteBarrier();
            CSysThread::AtomicDecrementVariable32(params->barrier);
            CSysThread::AtomicUpdateVariable32(&ti->state, 1, 2);
            task.Main();
            CSysThread::AtomicUpdateVariable32(&ti->state, 2, 3);
            break;
        }
        if (ti->state == 3 || ti->state == 4) {
            CSysThread::AtomicDecrementVariable32(params->barrier);
            break;
        }
        kernel.ExecuteTask(0);
    }
    if (CSysThread::AtomicDecrementVariable32(&ti->refcount) == 1)
        STaskInterface::FreeInterface(kernel.sched, ti);
}

template <class T>
CTaskTarget<T> CTaskKernel::WriteTask(const T &task, TTaskGroup *group, TTaskGroup *parent, unsigned int coremask, unsigned int affinity,
                                      ETaskPriority priority, const char *name, unsigned int flags) {
    CThreadData<CRingBuffer, 0> ringbuffer;
    volatile RAD_LONG *barrier = ringbuffer->AttemptBarrier(0);
    if (!barrier)
        return CTaskTarget<T>();
    STaskParams<T> *params = ringbuffer->AttemptAlloc<STaskParams<T> >(STaskParamsSize<T>::value, kTaskParamsAlign, 0);
    if (!params) {
        CSysThread::AtomicDecrementVariable32(barrier);
        return CTaskTarget<T>();
    }
    params->task = task;
    params->barrier = barrier;
    params->taskinterface = STaskInterface::AllocInterface(sched);
    if (!params->taskinterface) {
        CSysThread::AtomicDecrementVariable32(barrier);
        return CTaskTarget<T>();
    }
    params->taskinterface->task = params;
    CTaskTarget<T> target(sched, params->taskinterface);
    if (AddTask(&Entry<T>, params, STaskParamsSize<T>::value, group, parent, coremask, affinity, priority, name, flags)) {
        return target;
    } else {
        STaskInterface::FreeInterface(sched, params->taskinterface);
        CSysThread::AtomicDecrementVariable32(barrier);
        return CTaskTarget<T>();
    }
}

inline unsigned int CTaskKernel::CoreID() const { return coreid; }

static_assert(sizeof(TTaskGroup) == 8 && sizeof(TTaskGroupPadded) == 64, "TTaskGroup");
static_assert(sizeof(STask) == 56 && offsetof(STask, group) == 0x30, "STask");
static_assert(sizeof(STaskInterface) == 16, "STaskInterface");
static_assert(sizeof(CLockFreeQueue<STask>) == 344 && offsetof(CLockFreeQueue<STask>, data) == 0x148, "CLockFreeQueue<STask>");
static_assert(sizeof(CLockFreeQueue<STask>::SHeader) == 256 && sizeof(CLockFreeQueue<STask>::SNode) == 64, "CLockFreeQueue<STask> nested");
static_assert(sizeof(CTaskKernelSleep) == 56, "CTaskKernelSleep");
static_assert(sizeof(CTaskKernel) == 432 && offsetof(CTaskKernel, reject) == 0x160 && offsetof(CTaskKernel, queues) == 0x168 &&
              offsetof(CTaskKernel, coreid) == 0x1a0 && offsetof(CTaskKernel, wevent) == 0x1a8, "CTaskKernel (TPI)");
static_assert(sizeof(CTaskKernelThread) == 480 && offsetof(CTaskKernelThread, kernel) == 0x28 && offsetof(CTaskKernelThread, autosleep) == 0x1d8,
              "CTaskKernelThread");

}

inline unsigned int NRadEngine::CTaskKernel::CoreMask() const { return 1 << coreid; }

namespace NRadEngine {
inline const char *CTaskKernelThread::ThreadName() const { return "Task Kernel"; }
}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CTaskKernelThread::CTaskKernelThread() : autosleep(nullptr) {}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CTaskKernel::ID() { return RAD_SYM("CTaskKernel"); }
inline void NRadEngine::CTaskKernel::SignalResume() { wevent.SignalEvent(); }

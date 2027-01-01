#pragma once
#include "multicore/ctaskkernel.h"
#include "threading/clockfreepool.h"
#include "containers/cflags.h"
#include <utility>
namespace NRadEngine {

template <class T> struct SProcessArrayTask {
    T task;
    volatile RAD_LONG *index;
    RAD_LONG span;
    RAD_LONG count;
    void Main();
};

class CTaskScheduler {
public:
    CFlagsT<unsigned int, 1> flags;
    volatile RAD_LONG roundrobin;
    CLockFreeQueue<STask> queues[4];
    CLockFreeQueue<STask> reject;
    CTaskKernelSleep autosleep;
    CTable<CTaskKernelThread *> threads;
    CTable<CTaskKernel *> kernels;
    CLockFreePool<TTaskGroupPadded> groups;
    CLockFreePool<STaskInterface> taskinterfaces;
    CTaskScheduler();
    ~CTaskScheduler();
    void Initialize(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);
    void Finish();
    void Shutdown();
    unsigned int Initialized() const;
    unsigned int UsedKernels() const;
    CLockFreeQueue<STask> &PriorityQueue(ETaskPriority priority) { return queues[priority]; }
    CLockFreeQueue<STask> &KernelQueue(unsigned __int64);
    unsigned int Sleep(unsigned __int64);
    unsigned int Wait();
    void SignalResume();
    unsigned int RoundRobin() const;
    void SetRoundRobin(unsigned int);
    void SetHighPriority();
    void SetNormalPriority();
    void UpdateProfiler();
    void ForceWakeAutoSleepKernels();
    unsigned int AddTask(void (*)(CTaskKernel &, const STask &), void *, unsigned __int64, TTaskGroup *, TTaskGroup *, unsigned int,
                         unsigned int, ETaskPriority, const char *, unsigned int);
    TTaskGroup *AddGroup();
    void RemoveGroup(TTaskGroup *);
    STaskInterface *AllocInterface();
    void FreeInterface(STaskInterface *);
    unsigned int MainThreadCoreMask();
    unsigned int NoMainThreadCoreMask();
    unsigned int IsGroupFinished(volatile TTaskGroup *);
    unsigned int ThreadCoreID(unsigned __int64);
    unsigned int CurrentThreadCoreID();
    template <class T> void Map(const T &, unsigned int, unsigned int, const char *, unsigned int);
    template <class T>
    CTaskTarget<T> WriteTask(const T &, TTaskGroup *, TTaskGroup *, unsigned int, unsigned int, ETaskPriority, const char *, unsigned int);
    template <class T> void MapAsync(const T &, TTaskGroup *, volatile RAD_LONG *, unsigned int, unsigned int, const char *, unsigned int);
};
static_assert(sizeof(::NRadEngine::CTaskScheduler) == 1960, "sizeof NRadEngine::CTaskScheduler");
static_assert(sizeof(CTaskScheduler) == 1960 && offsetof(CTaskScheduler, reject) == 0x568 && offsetof(CTaskScheduler, autosleep) == 0x6c0 &&
              offsetof(CTaskScheduler, kernels) == 0x730 && offsetof(CTaskScheduler, taskinterfaces) == 0x788, "CTaskScheduler (TPI)");
static_assert(sizeof(CLockFreePool<STaskInterface>) == 32 && sizeof(CLockFreePool<STaskInterface>::SNode) == 32, "CLockFreePool<STaskInterface>");

template <class T>
CTaskTarget<T> CTaskScheduler::WriteTask(const T &task, TTaskGroup *group, TTaskGroup *parent, unsigned int coremask, unsigned int affinity,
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
    CMemory::Construct<T>(&params->task, task);
    params->barrier = barrier;
    params->taskinterface = AllocInterface();
    if (!params->taskinterface) {
        CSysThread::AtomicDecrementVariable32(barrier);
        return CTaskTarget<T>();
    }
    params->taskinterface->task = params;
    CTaskTarget<T> target(this, params->taskinterface);
    if (AddTask(&CTaskKernel::Entry<T>, params, STaskParamsSize<T>::value, group, parent, coremask, affinity, priority, name, flags)) {
        return target;
    } else {
        FreeInterface(params->taskinterface);
        CSysThread::AtomicDecrementVariable32(barrier);
        return CTaskTarget<T>();
    }
}
}
namespace NRadEngine {
template <class T>
void SProcessArrayTask<T>::Main() {
    if (this->span < 2) {
        for (RAD_LONG i = CSysThread::AtomicIncrementVariable32(this->index); i < this->count; i = CSysThread::AtomicIncrementVariable32(this->index))
            this->task.Main(i);
    } else {
        for (RAD_LONG i = CSysThread::AtomicAddVariable32(this->index, this->span); i < this->count; i = CSysThread::AtomicAddVariable32(this->index, this->span)) {
            RAD_LONG end = i + this->span;
            if (end > this->count) {
                do {
                    this->task.Main(i);
                } while (++i < this->count);
                return;
            }
            do {
                this->task.Main(i);
            } while (++i < end);
        }
    }
}
}
namespace NRadEngine {

}

namespace NRadEngine {
inline unsigned int CTaskScheduler::UsedKernels() const { return (unsigned int)kernels.Used(); }
}

#include "threading/cthreaddata.h"
namespace NRadEngine {
template <class T>
void CTaskScheduler::Map(const T &task, unsigned int count, unsigned int span, const char *pname, unsigned int pcolor) {
    if (!count)
        return;
    TTaskGroup group(0);
    volatile RAD_LONG index = 0;
    SProcessArrayTask<T> arrtask = { task, &index, (RAD_LONG)span, (RAD_LONG)count };
    unsigned __int64 taskcount = UsedKernels();
    unsigned __int64 maxtasks = taskcount;
    if (maxtasks > (count + span - 1) / span)
        maxtasks = (count + span - 1) / span;
    for (unsigned __int64 i = 1; i < maxtasks; ++i)
        WriteTask(arrtask, &group, nullptr, ~0u, ~0u, eTaskPriorityLow, pname, pcolor);
    arrtask.Main();
    CThreadData<CTaskKernel, 0> kernel;
    kernel->SyncOnGroup(&group, eTaskGroupSyncGroupOnly, "<sync>");
}
}
namespace NRadEngine {
template <class T>
void CTaskScheduler::MapAsync(const T &task, TTaskGroup *group, volatile RAD_LONG *index, unsigned int count, unsigned int span, const char *pname, unsigned int pcolor) {
    if (!count)
        return;
    *index = 0;
    SProcessArrayTask<T> arrtask = { task, index, (RAD_LONG)span, (RAD_LONG)count };
    unsigned __int64 taskcount = UsedKernels();
    unsigned __int64 maxtasks = taskcount;
    if (maxtasks > (count + span - 1) / span)
        maxtasks = (count + span - 1) / span;
    for (unsigned __int64 i = 0; i < maxtasks; ++i)
        WriteTask(arrtask, group, nullptr, ~0u, ~0u, eTaskPriorityLow, pname, pcolor);
}
}
inline NRadEngine::CLockFreeQueue<NRadEngine::STask> &NRadEngine::CTaskScheduler::KernelQueue(unsigned __int64 core) { return kernels[core]->LocalTaskQueue(); }

inline void NRadEngine::CTaskScheduler::SetRoundRobin(unsigned int) { flags.Set(2); }

inline void NRadEngine::CTaskScheduler::ForceWakeAutoSleepKernels()
{
    if (flags.True(4))
        autosleep.WakeUp();
}

inline unsigned int NRadEngine::CTaskScheduler::Initialized() const { return flags.True(1); }
inline unsigned int NRadEngine::CTaskScheduler::RoundRobin() const { return flags.True(2); }

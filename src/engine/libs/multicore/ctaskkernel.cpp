#include "engine/libs/multicore/ctaskkernel.h"
#ifdef LEQ_ANDROID
#include "leq_platform.h"
#endif
#include "essentials/cmemorycontext.h"
#include "threading/cthreaddata.h"

#include "engine/libs/multicore/ctaskscheduler.h"
#include "essentials/cglobal.h"
#include "os/thread/csysthread.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/debug/logging/cdebugcrashreport.h"
#include "engine/libs/os/csysos.h"
#ifndef LEQ_ANDROID
#include <excpt.h>
#endif
namespace NRadEngine {
STaskInterface *STaskInterface::AllocInterface(CTaskScheduler *sched) { return sched->AllocInterface(); }
void STaskInterface::FreeInterface(CTaskScheduler *sched, STaskInterface *i) { sched->FreeInterface(i); }
}

namespace NRadEngine {
void CTaskKernel::ReEnqueue(CLockFreeQueue<STask> &q, const STask &task)
{
    while (!q.Enqueue(task)) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "PANIC: Rejection queue is full"); } while (0);
        CSysThread::Sleep(1000);
    }
#ifdef LEQ_ANDROID
    ::NLeq::WorkAdded();
#endif
    if (sched)
        sched->ForceWakeAutoSleepKernels();
}
}

namespace NRadEngine {
CTaskKernel::CTaskKernel() { reject = &queue; }
}

namespace NRadEngine {
CTaskKernel::~CTaskKernel() { Shutdown(); }
}

namespace NRadEngine {
void CTaskKernel::Initialize(CTaskScheduler *scheduler, unsigned __int64 queuesize, unsigned __int64 core, CLockFreeQueue<STask> *external)
{
    flags = 0;
    wevent.Initialize(0, 0);
    if (CThreadData<CTaskKernel, 0>::Instance() == this)
        flags |= 1;
    sched = scheduler;
    coreid = (unsigned int)core;
    queue.Initialize(queuesize);
    if (external)
        queues.Grow(&external);
    CLockFreeQueue<STask> *local = &queue;
    queues.Grow(&local);
}
}

namespace NRadEngine {
void CTaskKernel::Shutdown() {
    queue.Shutdown();
    queues.RemoveAll();
    wevent.Shutdown();
}
}

void NRadEngine::CTaskKernel::SetRejectionQueue(CLockFreeQueue<STask> &a0) { reject = &a0; }

namespace NRadEngine {
void CTaskKernel::AddExternalQueue(CLockFreeQueue<STask> &q) { queues.Grow(&q); }
}

namespace NRadEngine {
unsigned int CTaskKernel::AddTask(void (*callback)(CTaskKernel &, const STask &), void *mem, unsigned __int64 size, TTaskGroup *group,
                                  TTaskGroup *parent, unsigned int core, unsigned int mask, ETaskPriority priority, const char *name,
                                  unsigned int pcolor)
{
    STask task;
    task.callback = callback;
    task.mem = mem;
    task.size = size;
    task.mask = mask;
    task.sync = parent;
    task.group = group;
    task.pname = name;
    task.pcolor = pcolor;
    if (group)
        CSysThread::AtomicIncrementVariable64(&group->value);
    unsigned int result;
    if (core != 0xffffffff)
        result = CGlobal<CTaskScheduler>(nullptr)->KernelQueue(core).Enqueue(task);
    else if (priority == eTaskPriorityNormal)
        result = queue.Enqueue(task);
    else
        result = CGlobal<CTaskScheduler>(nullptr)->PriorityQueue(priority).Enqueue(task);
    if (!result && group)
        CSysThread::AtomicDecrementVariable64(&group->value);
#ifdef LEQ_ANDROID
    ::NLeq::WorkAdded();
#endif
    return result;
}
}

namespace NRadEngine {
unsigned int CTaskKernel::ExecuteTask(const volatile TTaskGroup *groupfilter)
{
    STask task;
    for (unsigned __int64 i = 0, iused = queues.Used(); i < iused; ++i) {
        CLockFreeQueue<STask> &currqueue = *queues[i];
        __int64 rejections = 0;
        const __int64 maxrejections = CMath::Max<__int64>(currqueue.Used(), 0);
        while (currqueue.HasEntries()) {
            if (!currqueue.Dequeue(task))
                break;
            flags |= 2;
            if (task.sync && !IsGroupFinished(task.sync)) {
                if (groupfilter && task.group == groupfilter) {
                    SyncOnGroup(task.sync, eTaskGroupSyncGroupOnly, "<sync dependents>");
                    do { } while (0);
                } else if (reject) {
                    ReEnqueue(*reject, task);
                    if (++rejections > maxrejections)
                        break;
                    continue;
                } else {
                    ReEnqueue(currqueue, task);
                    continue;
                }
            }
            if (!(CoreMask() & task.mask) || (groupfilter && task.group != groupfilter)) {
                ReEnqueue(currqueue, task);
                if (++rejections > maxrejections)
                    break;
                continue;
            }
#ifdef LEQ_ANDROID
            {
                LEQ_ZONE_FUNCTION(task.pname && task.pname[0] != '<' && strcmp(task.pname, "Unknown Task") ? task.pname : nullptr, task.callback);
#endif
            task.callback(*this, task);
#ifdef LEQ_ANDROID
            }
#endif
            if (task.group) {
                CSysThread::AtomicDecrementVariable64(&task.group->value);
                do { } while (0);
            }
            flags &= ~2u;
            return 1;
        }
        if (groupfilter && IsGroupFinished(groupfilter))
            break;
    }
    return 0;
}
}

namespace NRadEngine {
unsigned int CTaskKernel::IsGroupFinished(const volatile TTaskGroup *group)
{
    if (!group)
        return 1;
    return group->value == 0;
}
}

namespace NRadEngine {
void CTaskKernel::SyncOnGroup(const volatile TTaskGroup *group, ETaskGroupSyncOption option, const char *)
{
#ifdef LEQ_ANDROID
    if (IsGroupFinished(group))  // the loops below would not run; no zone for that
        return;
    LEQ_ZONE("wait for tasks");
#endif
    switch (option) {
    case eTaskGroupSyncGroupOnly:
#ifdef LEQ_ANDROID
        for (unsigned int tries = 0; !IsGroupFinished(group);)
            if (ExecuteTask(group))
                tries = 0;
            else
                ::NLeq::WaitABit(tries);  // more threads than cores: the thread with the last task needs this one
#else
        while (!IsGroupFinished(group))
            ExecuteTask(group);
#endif
        break;
    case eTaskGroupSyncAny:
#ifdef LEQ_ANDROID
        for (unsigned int tries = 0; !IsGroupFinished(group);)
            if (ExecuteTask(nullptr))
                tries = 0;
            else
                ::NLeq::WaitABit(tries);
#else
        while (!IsGroupFinished(group))
            ExecuteTask(nullptr);
#endif
        break;
    case eTaskGroupSyncSpinWait:
#ifdef LEQ_ANDROID
        for (unsigned int tries = 0; !IsGroupFinished(group);)
            ::NLeq::WaitABit(tries);
#else
        while (!IsGroupFinished(group))
            ;
#endif
        break;
    }
}
}

namespace NRadEngine {
bool CTaskKernel::HasAnyTasks() const {
    for (const CLockFreeQueue<STask> *q : queues)
        if (q->HasEntries())
            return true;
    return false;
}
}

namespace NRadEngine {
void CTaskKernelSleep::Initialize() {
    CSysThread::CreateMutex(mutex);
    CSysThread::CreateCondition(condvar);
    wakeup = 1;
}
}

namespace NRadEngine {
void CTaskKernelSleep::Shutdown() {
    CSysThread::DestroyMutex(mutex);
    CSysThread::DestroyCondition(condvar);
}
}

namespace NRadEngine {
void CTaskKernelSleep::GoToSleep() {
    if (!CSysThread::TryLockMutex(mutex))
        return;
    if (!wakeuprequest) {
        wakeup = 0;
        while (!wakeup && !wakeuprequest)
            CSysThread::WaitCondition(condvar, mutex, (unsigned __int64)-1);
    }
    if (wakeuprequest) {
        wakeup = 1;
        wakeuprequest = 0;
    }
    CSysThread::UnlockMutex(mutex);
}
}

namespace NRadEngine {
void CTaskKernelSleep::WakeUp()
{
    unsigned int signal = 0;
    CSysThread::LockMutex(mutex);
    if (!wakeup && !wakeuprequest) {
        wakeuprequest = 1;
        signal = 1;
    }
    CSysThread::UnlockMutex(mutex);
    if (signal)
        CSysThread::SignalConditionAll(condvar);
}
}

namespace NRadEngine {
void CTaskKernelThread::Main()
{
    RAD_ASSERT(kernel.Scheduler().Initialized());
    CThreadData<CTaskKernel, 0>::SelectInstance(&kernel);
    unsigned __int64 attempts = 0;
#ifdef LEQ_ANDROID
    unsigned int tries = 0;
#endif
    __try {
        while (Running() || kernel.LocalTaskQueue().HasEntries()) {
#ifdef LEQ_ANDROID
            const unsigned int seen = ::NLeq::WorkCount();
#endif
            if (!kernel.ExecuteTask(0)) {
                if (attempts < (unsigned __int64)-1 && !kernel.HasAnyTasks())
                    ++attempts;
                else
                    attempts = 0;
                if (Running() && autosleep && attempts > 1000) {
                    autosleep->GoToSleep();
                    attempts = 0;
                }
#ifdef LEQ_ANDROID
                else
                    attempts ? ::NLeq::WaitForWork(tries, seen) : ::NLeq::WaitABit(tries);  // attempts == 0: tasks are there, but they wait for others
#endif
            } else {
                attempts = 0;
#ifdef LEQ_ANDROID
                tries = 0;
#endif
            }
        }
    } __except (CDebugCrashReport::ExceptionHandler("RADStudios-Programmers", "RAD Studios - Programmers", GetExceptionInformation())) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "A crash was detected while running thread: %s ", ThreadName()); } while (0);
        CSysOS::HardExit(1);
    }
    CThreadData<CTaskKernel, 0>::UnselectInstance();
}
}

#include "multicore/ctaskscheduler.h"
#include "multicore/ctaskkernel.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/threading/clockfreepool.h"
#include "engine/libs/threading/clockfreequeue.h"
#ifdef LEQ_ANDROID
#include "leq_platform.h"
#endif

namespace NRadEngine {
CTaskScheduler::CTaskScheduler()
    : flags(0), roundrobin(0), threads(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr())),
      kernels(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()))
{
}
}

namespace NRadEngine {
CTaskScheduler::~CTaskScheduler()
{
    if (Initialized())
        Shutdown();
}
}

namespace NRadEngine {
void CTaskScheduler::Initialize(unsigned __int64 queuesize, unsigned __int64 localqueuesize, unsigned __int64 rejectsize, unsigned __int64 numgroups, unsigned __int64 numkernels, unsigned int useautosleep)
{
    RAD_ASSERT(numkernels <= 32);
    RAD_ASSERT(flags.False(1));
    const unsigned __int64 numthreads = numkernels;
    ++numkernels;
    CThreadData<CTaskKernel, 0>::InitData();
    for (int i = 0; i < 4; ++i)
        queues[i].Initialize(queuesize);
    reject.Initialize(rejectsize);
    groups.Initialize(numgroups);
    taskinterfaces.Initialize(localqueuesize * numkernels);

    kernels.RemoveAll();
    kernels.Reserve(numkernels);
    kernels.SetUsed(numkernels);
    kernels[numkernels - 1] = CThreadData<CTaskKernel, 0>::Instance();
    threads.RemoveAll();
    threads.Reserve(numthreads);
    threads.SetUsed(numthreads);

    flags.SetTo(4, useautosleep);
    if (useautosleep)
        autosleep.Initialize();
    for (unsigned __int64 i = 0; i < numthreads; ++i) {
        threads[i] = RAD_NEW(CTaskKernelThread);
        kernels[i] = &threads[i]->Kernel();
        if (useautosleep)
            threads[i]->EnableAutoSleep(autosleep);
    }
    for (unsigned __int64 i = 0; i < numkernels; ++i) {
        CTaskKernel *kernel = kernels[i];
        kernel->Initialize(this, localqueuesize, i, &queues[0]);
        for (unsigned __int64 j = i + 1;; ++j) {
            if (j == numkernels)
                j = 0;
            if (j == i)
                break;
            kernel->AddExternalQueue(kernels[j]->LocalTaskQueue());
        }
        kernel->SetRejectionQueue(reject);
        kernel->AddExternalQueue(reject);
        kernel->AddExternalQueue(queues[1]);
        kernel->AddExternalQueue(queues[2]);
        if (i < numkernels - 1)
            kernel->AddExternalQueue(queues[3]);
    }
    flags.Set(1);
    for (unsigned __int64 i = 0; i < numthreads; ++i)
        threads[i]->Fork(0);
}
}

namespace NRadEngine {
void CTaskScheduler::Finish()
{
    RAD_ASSERT(Initialized());
    for (int i = 0; i < eMaxTaskPriorities; ++i) {
        while (queues[i].HasEntries()) {
            CThreadData<CTaskKernel, 0>::Instance()->ExecuteTask(nullptr);
            CSysThread::Sleep(0);
        }
    }
}
}

namespace NRadEngine {
void CTaskScheduler::Shutdown()
{
    RAD_ASSERT(Initialized());
    for (unsigned __int64 i = 0, iused = threads.Used(); i < iused; ++i)
        threads[i]->SetRunning(0);
    if (flags.True(4))
        autosleep.WakeUp();
    for (unsigned __int64 i = 0, iused = threads.Used(); i < iused; ++i)
        threads[i]->Join(1);
    for (unsigned __int64 i = 0, iused = kernels.Used(); i < iused; ++i)
        kernels[i]->Shutdown();
    for (unsigned __int64 i = 0, iused = threads.Used(); i < iused; ++i)
        RAD_DELETE(threads[i]);
    kernels.RemoveAll();
    threads.RemoveAll();
    RAD_ASSERT(reject.HasEntries() == false);
    reject.Shutdown();
    for (int i = 0; i < eMaxTaskPriorities; ++i) {
        RAD_ASSERT(queues[i].HasEntries() == false);
        queues[i].Shutdown();
    }
    taskinterfaces.Shutdown();
    groups.Shutdown();
    autosleep.Shutdown();
    CThreadData<CTaskKernel, 0>::ShutdownData();
    flags.Clear(1);
}
}

namespace NRadEngine {
unsigned int CTaskScheduler::AddTask(void (*callback)(CTaskKernel &, const STask &), void *data, unsigned __int64 size, TTaskGroup *group, TTaskGroup *sync,
                                     unsigned int core, unsigned int mask, ETaskPriority priority, const char *pname, unsigned int pcolor)
{
    RAD_ASSERT(Initialized());
    RAD_ASSERT(priority < eMaxTaskPriorities);
    STask task;
    task.callback = callback;
    task.mem = data;
    task.size = size;
    task.mask = mask;
    task.sync = sync;
    task.group = group;
    task.pname = pname;
    task.pcolor = pcolor;
    if (group)
        CSysThread::AtomicIncrementVariable64(&group->value);
    unsigned int status = 0;
    if (core == (unsigned int)-1) {
        if (priority == eTaskPriorityNormal && RoundRobin()) {
            const unsigned int usedkernels = CGlobal<CTaskScheduler>(0)->UsedKernels();
            unsigned int queueidx = CSysThread::AtomicIncrementVariable32(&roundrobin) % usedkernels;
            status = KernelQueue(queueidx).Enqueue(task);
        } else {
            status = queues[priority].Enqueue(task);
        }
    } else {
        status = kernels[core]->LocalTaskQueue().Enqueue(task);
    }
    if (!status && group)
        CSysThread::AtomicDecrementVariable64(&group->value);
#ifdef LEQ_ANDROID
    ::NLeq::WorkAdded();
#endif
    if (status)
        ForceWakeAutoSleepKernels();
    return status;
}
}

namespace NRadEngine {
TTaskGroup *CTaskScheduler::AddGroup() {
    TTaskGroup *group = groups.Alloc();
    if (group)
        group->value = 0;
    return group;
}
}

namespace NRadEngine {
void CTaskScheduler::RemoveGroup(TTaskGroup *group) {
    if (group) {
        groups.Free(static_cast<TTaskGroupPadded *>(group));
    }
}
}

namespace NRadEngine {
STaskInterface *CTaskScheduler::AllocInterface() {
    STaskInterface *i = taskinterfaces.Alloc();
    if (i) {
        i->refcount = 1;
        i->state = 0;
    }
    return i;
}
}

namespace NRadEngine {
void CTaskScheduler::FreeInterface(STaskInterface *ti)
{
    RAD_ASSERT(Initialized());
    if (!ti)
        return;
    ti->state = 4;
    taskinterfaces.Free(ti);
}
}

namespace NRadEngine {
unsigned int CTaskScheduler::IsGroupFinished(volatile TTaskGroup *group) {
    if (!group)
        return 1;
    return group->value == 0;
}
}

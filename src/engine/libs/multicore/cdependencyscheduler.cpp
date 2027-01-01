#ifdef LEQ_ANDROID
#include "leq_platform.h"
#endif
#include "multicore/cdependencyscheduler.h"
#include "containers/cgraph.h"
#include "multicore/ctaskscheduler.h"
#include "containers/cstackallocator.h"
#include "essentials/cmemory.h"
#include "threading/cthreaddata.h"
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

namespace NRadEngine {
void CDependencyScheduler::RunTask(unsigned int vertex, unsigned int async) {
    vertexstate[vertex] = 1;
    running.Grow(vertex);
    SDependencyTask *task = tasks[vertex];
    CGlobal<CTaskScheduler> scheduler(0);
    if (CGlobal<CTaskScheduler>::Instance() && async)
        scheduler->AddTask(task->task.callback, task->task.mem, task->task.size, &groups[vertex], 0, 0xffffffff, 0xffffffff,
                           eTaskPriorityNormal, task->task.pname, 0x800000ff);
    else
        task->task.callback(*taskkernel, task->task);
}
}

namespace NRadEngine {
CDependencyScheduler::CDependencyScheduler() : taskkernel(0) {}
}

namespace NRadEngine {
void CDependencyScheduler::Initialize(CTaskKernel &kernel) {
    taskkernel = &kernel;
    tasks.Reserve(0x400);
}
}
namespace NRadEngine {
void CDependencyScheduler::AddTask(::NRadEngine::SDependencyTask &task)
{
    RAD_ASSERT(task.vertex == (unsigned int)-1);
    unsigned int id = dag.Add(::NRadEngine::CVertex());
    task.vertex = id;
    if (id >= tasks.Used())
    {
        ::NRadEngine::SDependencyTask *nulltask = 0;
        tasks.Grow(&nulltask, id - tasks.Used() + 1);
    }
    tasks[id] = &task;
}
}

namespace NRadEngine {
void CDependencyScheduler::AddTask(SDependencyTask *tasks_, unsigned __int64 numtasks, void *usermem)
{
    if (usermem) {
        unsigned int offset = 0;
        for (unsigned __int64 i = 0; i < numtasks; ++i) {
            SDependencyTask &task = tasks_[i];
            unsigned int itemspertask = task.numitemspertask;
            if (offset + itemspertask >= task.numitems)
                itemspertask = task.numitems - offset;
            task.itemoffset = offset;
            task.numitemspertask = itemspertask;
            task.usermem = usermem;
            task.task.mem = &task;
            offset += itemspertask;
            AddTask(tasks_[i]);
        }
    } else {
        AddTask(tasks_[0]);
    }
}
}

namespace NRadEngine {
void CDependencyScheduler::RunTasks(unsigned int async) {
    RAD_ASSERT(taskkernel != 0);
    RAD_ASSERT((CThreadData<CStackAllocator, 0>::Instance()) != 0);
    const unsigned __int64 vertexcount = dag.VertexCount();
    if (vertexcount == 0)
        return;
    CStackAllocator &salloc = *CThreadData<CStackAllocator, 0>::Instance();
    groups.AllocTemp(salloc, vertexcount);
    groups.SetUsed(vertexcount);
    vertexstate.AllocTemp(salloc, vertexcount);
    vertexstate.SetUsed(vertexcount);
    running.AllocTemp(salloc, vertexcount);
    const unsigned __int64 sz = vertexcount * sizeof(TTaskGroupPadded);
    CMemory::Fill(&groups[0], 0, sz);
    for (unsigned __int64 i = 0; i < vertexcount; ++i)
        vertexstate[i] = 0;
    const CMap<unsigned int, unsigned int> &sourceroots = dag.SourceLeafs();
    const unsigned __int64 numsourceroots = sourceroots.Used();
    RAD_ASSERT(numsourceroots > 0);
    for (unsigned __int64 sourceidx = 0; sourceidx < numsourceroots; ++sourceidx) {
        const unsigned int vertexidx = sourceroots.GetKeyID(sourceidx);
        RunTask(vertexidx, async);
    }
    unsigned __int64 finishedcounter = 0;
#ifdef LEQ_ANDROID
    unsigned __int64 finished = 0;
    unsigned int tries = 0;
#endif
    do {
        const unsigned __int64 numrunning = running.LastUsed();
        for (unsigned __int64 runidx = 0; runidx <= numrunning; ++runidx) {
            if (!running.InUse(runidx))
                continue;
            const unsigned int vertexidx = running[runidx];
            if (taskkernel->IsGroupFinished(&groups[vertexidx]) || !async) {
                ++finishedcounter;
                running.Free(runidx);
                vertexstate[vertexidx] = 2;
                CGraphT<CVertex, CEdge>::CIterator targetiter =
                    dag.BeginIter(dag.Vertex(vertexidx), CGraphT<CVertex, CEdge>::eTargetIterator);
                for (; targetiter != CGraphT<CVertex, CEdge>::EndIter(); ++targetiter) {
                    unsigned int ready = 1;
                    const unsigned int targetidx = targetiter->ID();
                    CGraphT<CVertex, CEdge>::CIterator sourceiter =
                        dag.BeginIter(*targetiter, CGraphT<CVertex, CEdge>::eSourceIterator);
                    for (; sourceiter != CGraphT<CVertex, CEdge>::EndIter(); ++sourceiter) {
                        const unsigned int id = sourceiter->ID();
                        if (vertexstate[id] != 2) {
                            ready = 0;
                            break;
                        }
                    }
                    if (ready)
                        RunTask(targetidx, async);
                }
                break;
            }
        }
#ifdef LEQ_ANDROID
        if (async) {
            if (finishedcounter != finished || taskkernel->ExecuteTask(0))
                tries = 0;
            else
                ::NLeq::WaitABit(tries);
            finished = finishedcounter;
        }
#else
        if (async)
            taskkernel->ExecuteTask(0);
#endif
    } while (finishedcounter != vertexcount);
    running.FreeTemp(salloc);
    vertexstate.FreeTemp(salloc);
    groups.FreeTemp(salloc);
    dag.Reset(0);
    tasks.SetUsed(0);
}
}

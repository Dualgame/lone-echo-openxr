#include "threading/cthread.h"
#include "engine/libs/debug/logging/cdebugcrashreport.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/essentials/cplatformservice.h"
#include "engine/libs/os/csysos.h"
#include "engine/libs/os/thread/csysthread.h"
#ifndef LEQ_ANDROID
#include <windows.h>
#endif
#undef CreateMutex
namespace NRadEngine {
CThreadLock::CThreadLock() { CSysThread::CreateMutex(mutex); }
}
namespace NRadEngine {
CThreadLock::~CThreadLock() { CSysThread::DestroyMutex(mutex); }
}

namespace NRadEngine {
CThreadLocker::CThreadLocker(CThreadLock &mtx) : lock(&mtx) { lock->Lock(); }
CThreadLocker::~CThreadLocker() { lock->Unlock(); }
}

namespace NRadEngine {
CThread::CThread() : threadhandle(0), threadid((unsigned __int64)-1), padding(0) {
    SetRunning(0);
    SetComplete(1);
}
}

namespace NRadEngine {
CThread::~CThread() {}
}

namespace NRadEngine {
static void ThreadMain(CThread *thread) {
    __try {
        thread->Main();
    } __except (CDebugCrashReport::ExceptionHandler("RADStudios-Tools", "RAD Studios - Tools", GetExceptionInformation())) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Crash detected in thread, email sent to programmers"); } while (0);
        CSysOS::HardExit(1);
    }
}
}

namespace NRadEngine {
static __int64 ThreadDispatcher(void *context) {
    CThread *thread = (CThread *)context;
    if (thread == nullptr)
        return 0xffffffff;
    if (!CPlatformService::InitializeEnvironment(0))
        return 0xffffffff;
    if (!CMemoryContext::CurrentPtr())
        CMemoryContext::SetCurrent(&CMemoryContext::System());
    thread->SetStarted(1);
    ThreadMain(thread);
    thread->SetRunning(0);
    __int64 errcond = 0;
    if (!CPlatformService::ShutdownEnvironment(0))
        errcond = 0xffffffff;
    thread->SetComplete(1);
    return errcond;
}
}

namespace NRadEngine {
void CThread::Fork(unsigned __int64 affinity) {
    Join(1);
    SetComplete(0);
    SetRunning(1);
    SetStarted(0);
    CSysThread::GenerateThread(threadhandle, threadid, ThreadDispatcher, this, ThreadName(), 0);
    if (affinity)
        CSysThread::SetAffinityMask(threadhandle, affinity);
    if (!threadhandle) {
        SetRunning(0);
    } else {
        while (!Started())
            CSysThread::Sleep(1);
    }
}
}

namespace NRadEngine {
void CThread::Join(unsigned int wait) {
    if (threadid == (unsigned __int64)-1)
        return;
    SetRunning(0);
    unsigned __int64 curthreadid;
    CSysThread::GetCurThreadId(curthreadid);
    if (threadid != curthreadid)
        CSysThread::CloseThread(threadhandle);
    threadid = (unsigned __int64)-1;
    if (wait)
        WaitForCompletion();
}
void CThread::WaitForCompletion() {
    while (!Complete())
        YieldThread();
}
void CThread::YieldThread() { CSysThread::YieldThread(); }
}

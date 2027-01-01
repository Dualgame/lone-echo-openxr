#pragma once
#include <stddef.h>
#include "containers/clinkedlist.h"
#include "containers/cmap.h"
#include "containers/cmemblock.h"
#include "essentials/cmemory.h"
#include "essentials/padding.h"
#include "threading/clockfreepool.h"
#include "threading/clockfreequeue.h"
#include <utility>
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

namespace NRadEngine {

class CAllocator;
class CDeferredMethodMarker;

class CFutureBase : public CLinkedNode<CFutureBase> {
public:
    unsigned int ready;
    SPad<4> pad_;
    CFutureBase() : ready(0) {}
    CFutureBase(const CFutureBase &o) : CLinkedNode<CFutureBase>(o) {
        ready = o.ready;
        if (o.root)
            o.root->Insert(this);
    }
    virtual ~CFutureBase() {}
    CFutureBase &operator=(const CFutureBase &);
    void Reset() { ready = 0; }
    unsigned int Ready() const { return ready; }
};
static_assert(sizeof(::NRadEngine::CFutureBase) == 40, "sizeof NRadEngine::CFutureBase");

template <class T> class CFuture : public CFutureBase {
public:
    T data;
    CFuture() {}
    CFuture(const CFuture &o) : CFutureBase(o), data(o.data) {}
    virtual ~CFuture() {}
    CFuture &operator=(const CFuture &o) {
        if (&o != this) {
            CMemory::Destruct(this);
            CMemory::Construct<CFuture>(this, o);
        }
        return *this;
    }
    void Set(const T &value) {
        Remove();
        ready = 1;
        data = value;
    }
    T &Get() { RAD_ASSERT(Ready()); return data; }
};

class CDeferredMethodQueue {
public:
    template <class R, class C> struct SFunctor0;
    template <class R, class C, class A1> struct SFunctor1;
    template <class R, class C, class A1, class A2> struct SFunctor2;
    template <class R, class C, class A1, class A2, class A3> struct SFunctor3;
    template <class R, class C, class A1, class A2, class A3, class A4> struct SFunctor4;
    template <class R, class C, class A1, class A2, class A3, class A4, class A5> struct SFunctor5;
    template <class R, class C, class A1, class A2, class A3, class A4, class A5, class A6> struct SFunctor6;
    template <class R, class C, class A1, class A2, class A3, class A4, class A5, class A6, class A7> struct SFunctor7;
    template <class R, class C, class A1, class A2, class A3, class A4, class A5, class A6, class A7, class A8> struct SFunctor8;
    CAllocator *allocator;
    CLockFreeQueue<char *> functors;
    CLockFreePool<CLinkedList<CFutureBase> > promises;
    CMap<void const *, void const *> groups;
    CMemBlock buffer;
    volatile __int64 used;
    unsigned __int64 invocationcounter;
    unsigned int invokeimmediate;
    SPad<4> pad_;
    CDeferredMethodQueue();
    virtual ~CDeferredMethodQueue();
    void Initialize(unsigned __int64, unsigned __int64, CAllocator &);
    void Shutdown();
    void SetInvokeImmediate() { ++invokeimmediate; }
    void ClearInvokeImmediate() { RAD_ASSERT(InvokeImmediate()); --invokeimmediate; }
    unsigned int InvokeImmediate() const { return invokeimmediate > 0; }
    void AddToGroup(const void *system, const void *group) { groups.AddKeySorted(system, group); }
    void RemoveFromGroup(const void *);
    const void *Group(const void *) const;
    CDeferredMethodMarker GetMarker() const;
    unsigned int CheckMarker(unsigned __int64 counter) const {
        return invocationcounter > counter || counter - invocationcounter > 0x80000000;
    }
    void InvokeMethods();
    unsigned int Initialized() const { return allocator != 0; }

protected:
    template <class F> F *QueueFunctor(void (*)(CDeferredMethodQueue &, char *));
    template <class R> void FulfillPromise(CLinkedList<CFutureBase> *, R);
};

template <class F> F *CDeferredMethodQueue::QueueFunctor(void (*invoke)(CDeferredMethodQueue &, char *)) {
    __int64 len = sizeof(invoke) + sizeof(F);
    __int64 prevused = CSysThread::AtomicAddVariable64(&used, len);
    RAD_ASSERT(prevused + len <= (__int64)buffer.Size());
    if (prevused + len > (__int64)buffer.Size()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CDeferredMethodQueue buffer is out of space (size = %lld). This is probably because of too many deferred calls from scriptnodes in Autorun threads that should be in Initialize instead. Please verify recent changes and if the issue continues, shelve your changes and alert the gameplay team.", buffer.Size()); } while (0);
        __debugbreak();
    }
    char *pos = buffer.GetString() + prevused;
    unsigned int enqueued = functors.Enqueue(pos);
    RAD_ASSERT(enqueued);
    if (!enqueued) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CDeferredMethodQueue buffer has exceeded max number of calls (%llu). This is probably because of too many deferred calls from scriptnodes in Autorun threads that should be in Initialize instead. Please verify recent changes and if the issue continues, shelve your changes and alert the gameplay team.", functors.Used()); } while (0);
        __debugbreak();
    }
    *(void (**)(CDeferredMethodQueue &, char *))pos = invoke;
    F *f = (F *)(pos + sizeof(invoke));
    CMemory::Construct<F>(f);
    return f;
}

template <class R> void CDeferredMethodQueue::FulfillPromise(CLinkedList<CFutureBase> *promise, R value) {
    CFutureBase *future = promise->Head();
    while (future) {
        static_cast<CFuture<R> *>(future)->Set(value);
        future->Remove();
        future = promise->Head();
    }
    promises.Free(promise);
}

template <class R, class C> struct CDeferredMethodQueue::SFunctor0 {
    C *callee;
    TMethod<R (C::*)()> method;
    CLinkedList<CFutureBase> *promise;
    static void InvokeMethod(CDeferredMethodQueue &queue, char *data);
    static CFuture<R> QueueMethod(CDeferredMethodQueue &queue, C *callee, R (C::*method)());
};
template <class R, class C> inline void CDeferredMethodQueue::SFunctor0<R, C>::InvokeMethod(CDeferredMethodQueue &queue, char *data) {
    SFunctor0 *functor = (SFunctor0 *)data;
    queue.FulfillPromise<R>(functor->promise, (functor->callee->*functor->method)());
    CMemory::Destruct(functor);
}
template <class R, class C> CFuture<R> CDeferredMethodQueue::SFunctor0<R, C>::QueueMethod(CDeferredMethodQueue &queue, C *callee, R (C::*method)()) {
    if (queue.InvokeImmediate()) {
        CFuture<R> future;
        future.Set((callee->*method)());
        return future;
    }
    SFunctor0 *functor = queue.QueueFunctor<SFunctor0>(&InvokeMethod);
    CFuture<R> future;
    CLinkedList<CFutureBase> *promise = queue.promises.Alloc();
    promise->Insert(&future);
    functor->callee = callee;
    functor->method = method;
    functor->promise = promise;
    return future;
}

template <class C> struct CDeferredMethodQueue::SFunctor0<void, C> {
    C *callee;
    TMethod<void (C::*)()> method;
    static void InvokeMethod(CDeferredMethodQueue &, char *data);
    static void QueueMethod(CDeferredMethodQueue &queue, C *callee, void (C::*method)());
};
template <class C> inline void CDeferredMethodQueue::SFunctor0<void, C>::InvokeMethod(CDeferredMethodQueue &, char *data) {
    SFunctor0 *functor = (SFunctor0 *)data;
    (functor->callee->*functor->method)();
}
template <class C> void CDeferredMethodQueue::SFunctor0<void, C>::QueueMethod(CDeferredMethodQueue &queue, C *callee, void (C::*method)()) {
    if (queue.InvokeImmediate()) {
        (callee->*method)();
        return;
    }
    SFunctor0 *functor = queue.QueueFunctor<SFunctor0>(&InvokeMethod);
    functor->callee = callee;
    functor->method = method;
}

template <class R, class C, class A1> struct CDeferredMethodQueue::SFunctor1 {
    C *callee;
    TMethod<R (C::*)(A1)> method;
    CLinkedList<CFutureBase> *promise;
    A1 arg1;
    static void InvokeMethod(CDeferredMethodQueue &queue, char *data);
    static CFuture<R> QueueMethod(CDeferredMethodQueue &queue, C *callee, R (C::*method)(A1), A1 arg1);
};
template <class R, class C, class A1> inline void CDeferredMethodQueue::SFunctor1<R, C, A1>::InvokeMethod(CDeferredMethodQueue &queue, char *data) {
    SFunctor1 *functor = (SFunctor1 *)data;
    queue.FulfillPromise<R>(functor->promise, (functor->callee->*functor->method)(functor->arg1));
    CMemory::Destruct(functor);
}
template <class R, class C, class A1> CFuture<R> CDeferredMethodQueue::SFunctor1<R, C, A1>::QueueMethod(CDeferredMethodQueue &queue, C *callee, R (C::*method)(A1), A1 arg1) {
    if (queue.InvokeImmediate()) {
        CFuture<R> future;
        future.Set((callee->*method)(arg1));
        return future;
    }
    SFunctor1 *functor = queue.QueueFunctor<SFunctor1>(&InvokeMethod);
    CFuture<R> future;
    CLinkedList<CFutureBase> *promise = queue.promises.Alloc();
    promise->Insert(&future);
    functor->callee = callee;
    functor->method = method;
    functor->promise = promise;
    functor->arg1 = arg1;
    return future;
}

template <class C, class A1> struct CDeferredMethodQueue::SFunctor1<void, C, A1> {
    C *callee;
    TMethod<void (C::*)(A1)> method;
    A1 arg1;
    static void InvokeMethod(CDeferredMethodQueue &, char *data);
    static void QueueMethod(CDeferredMethodQueue &queue, C *callee, void (C::*method)(A1), A1 arg1);
};
template <class C, class A1> inline void CDeferredMethodQueue::SFunctor1<void, C, A1>::InvokeMethod(CDeferredMethodQueue &, char *data) {
    SFunctor1 *functor = (SFunctor1 *)data;
    (functor->callee->*functor->method)(functor->arg1);
}
template <class C, class A1> void CDeferredMethodQueue::SFunctor1<void, C, A1>::QueueMethod(CDeferredMethodQueue &queue, C *callee, void (C::*method)(A1), A1 arg1) {
    if (queue.InvokeImmediate()) {
        (callee->*method)(arg1);
        return;
    }
    SFunctor1 *functor = queue.QueueFunctor<SFunctor1>(&InvokeMethod);
    functor->callee = callee;
    functor->method = method;
    functor->arg1 = arg1;
}

template <class R, class C, class A1, class A2> struct CDeferredMethodQueue::SFunctor2 {
    C *callee;
    TMethod<R (C::*)(A1, A2)> method;
    CLinkedList<CFutureBase> *promise;
    A1 arg1;
    A2 arg2;
    static void InvokeMethod(CDeferredMethodQueue &queue, char *data);
    static CFuture<R> QueueMethod(CDeferredMethodQueue &queue, C *callee, R (C::*method)(A1, A2), A1 arg1, A2 arg2);
};
template <class R, class C, class A1, class A2> inline void CDeferredMethodQueue::SFunctor2<R, C, A1, A2>::InvokeMethod(CDeferredMethodQueue &queue, char *data) {
    SFunctor2 *functor = (SFunctor2 *)data;
    queue.FulfillPromise<R>(functor->promise, (functor->callee->*functor->method)(functor->arg1, functor->arg2));
    CMemory::Destruct(functor);
}
template <class R, class C, class A1, class A2> CFuture<R> CDeferredMethodQueue::SFunctor2<R, C, A1, A2>::QueueMethod(CDeferredMethodQueue &queue, C *callee, R (C::*method)(A1, A2), A1 arg1, A2 arg2) {
    if (queue.InvokeImmediate()) {
        CFuture<R> future;
        future.Set((callee->*method)(arg1, arg2));
        return future;
    }
    SFunctor2 *functor = queue.QueueFunctor<SFunctor2>(&InvokeMethod);
    CFuture<R> future;
    CLinkedList<CFutureBase> *promise = queue.promises.Alloc();
    promise->Insert(&future);
    functor->callee = callee;
    functor->method = method;
    functor->promise = promise;
    functor->arg1 = arg1;
    functor->arg2 = arg2;
    return future;
}

template <class C, class A1, class A2> struct CDeferredMethodQueue::SFunctor2<void, C, A1, A2> {
    C *callee;
    TMethod<void (C::*)(A1, A2)> method;
    A1 arg1;
    A2 arg2;
    static void InvokeMethod(CDeferredMethodQueue &, char *data);
    static void QueueMethod(CDeferredMethodQueue &queue, C *callee, void (C::*method)(A1, A2), A1 arg1, A2 arg2);
};
template <class C, class A1, class A2> inline void CDeferredMethodQueue::SFunctor2<void, C, A1, A2>::InvokeMethod(CDeferredMethodQueue &, char *data) {
    SFunctor2 *functor = (SFunctor2 *)data;
    (functor->callee->*functor->method)(functor->arg1, functor->arg2);
}
template <class C, class A1, class A2> void CDeferredMethodQueue::SFunctor2<void, C, A1, A2>::QueueMethod(CDeferredMethodQueue &queue, C *callee, void (C::*method)(A1, A2), A1 arg1, A2 arg2) {
    if (queue.InvokeImmediate()) {
        (callee->*method)(arg1, arg2);
        return;
    }
    SFunctor2 *functor = queue.QueueFunctor<SFunctor2>(&InvokeMethod);
    functor->callee = callee;
    functor->method = method;
    functor->arg1 = arg1;
    functor->arg2 = arg2;
}

template <class R, class C, class A1, class A2, class A3> struct CDeferredMethodQueue::SFunctor3 {
    C *callee;
    TMethod<R (C::*)(A1, A2, A3)> method;
    CLinkedList<CFutureBase> *promise;
    A1 arg1;
    A2 arg2;
    A3 arg3;
    static void InvokeMethod(CDeferredMethodQueue &queue, char *data);
    static CFuture<R> QueueMethod(CDeferredMethodQueue &queue, C *callee, R (C::*method)(A1, A2, A3), A1 arg1, A2 arg2, A3 arg3);
};
template <class R, class C, class A1, class A2, class A3> inline void CDeferredMethodQueue::SFunctor3<R, C, A1, A2, A3>::InvokeMethod(CDeferredMethodQueue &queue, char *data) {
    SFunctor3 *functor = (SFunctor3 *)data;
    queue.FulfillPromise<R>(functor->promise, (functor->callee->*functor->method)(functor->arg1, functor->arg2, functor->arg3));
    CMemory::Destruct(functor);
}
template <class R, class C, class A1, class A2, class A3> CFuture<R> CDeferredMethodQueue::SFunctor3<R, C, A1, A2, A3>::QueueMethod(CDeferredMethodQueue &queue, C *callee, R (C::*method)(A1, A2, A3), A1 arg1, A2 arg2, A3 arg3) {
    if (queue.InvokeImmediate()) {
        CFuture<R> future;
        future.Set((callee->*method)(arg1, arg2, arg3));
        return future;
    }
    SFunctor3 *functor = queue.QueueFunctor<SFunctor3>(&InvokeMethod);
    CFuture<R> future;
    CLinkedList<CFutureBase> *promise = queue.promises.Alloc();
    promise->Insert(&future);
    functor->callee = callee;
    functor->method = method;
    functor->promise = promise;
    functor->arg1 = arg1;
    functor->arg2 = arg2;
    functor->arg3 = arg3;
    return future;
}

template <class C, class A1, class A2, class A3> struct CDeferredMethodQueue::SFunctor3<void, C, A1, A2, A3> {
    C *callee;
    TMethod<void (C::*)(A1, A2, A3)> method;
    A1 arg1;
    A2 arg2;
    A3 arg3;
    static void InvokeMethod(CDeferredMethodQueue &, char *data);
    static void QueueMethod(CDeferredMethodQueue &queue, C *callee, void (C::*method)(A1, A2, A3), A1 arg1, A2 arg2, A3 arg3);
};
template <class C, class A1, class A2, class A3> inline void CDeferredMethodQueue::SFunctor3<void, C, A1, A2, A3>::InvokeMethod(CDeferredMethodQueue &, char *data) {
    SFunctor3 *functor = (SFunctor3 *)data;
    (functor->callee->*functor->method)(functor->arg1, functor->arg2, functor->arg3);
}
template <class C, class A1, class A2, class A3> void CDeferredMethodQueue::SFunctor3<void, C, A1, A2, A3>::QueueMethod(CDeferredMethodQueue &queue, C *callee, void (C::*method)(A1, A2, A3), A1 arg1, A2 arg2, A3 arg3) {
    if (queue.InvokeImmediate()) {
        (callee->*method)(arg1, arg2, arg3);
        return;
    }
    SFunctor3 *functor = queue.QueueFunctor<SFunctor3>(&InvokeMethod);
    functor->callee = callee;
    functor->method = method;
    functor->arg1 = arg1;
    functor->arg2 = arg2;
    functor->arg3 = arg3;
}

template <class R, class C, class A1, class A2, class A3, class A4> struct CDeferredMethodQueue::SFunctor4 {
    C *callee;
    TMethod<R (C::*)(A1, A2, A3, A4)> method;
    CLinkedList<CFutureBase> *promise;
    A1 arg1;
    A2 arg2;
    A3 arg3;
    A4 arg4;
    static void InvokeMethod(CDeferredMethodQueue &queue, char *data);
    static CFuture<R> QueueMethod(CDeferredMethodQueue &queue, C *callee, R (C::*method)(A1, A2, A3, A4), A1 arg1, A2 arg2, A3 arg3, A4 arg4);
};
template <class R, class C, class A1, class A2, class A3, class A4> inline void CDeferredMethodQueue::SFunctor4<R, C, A1, A2, A3, A4>::InvokeMethod(CDeferredMethodQueue &queue, char *data) {
    SFunctor4 *functor = (SFunctor4 *)data;
    queue.FulfillPromise<R>(functor->promise, (functor->callee->*functor->method)(functor->arg1, functor->arg2, functor->arg3, functor->arg4));
    CMemory::Destruct(functor);
}
template <class R, class C, class A1, class A2, class A3, class A4> CFuture<R> CDeferredMethodQueue::SFunctor4<R, C, A1, A2, A3, A4>::QueueMethod(CDeferredMethodQueue &queue, C *callee, R (C::*method)(A1, A2, A3, A4), A1 arg1, A2 arg2, A3 arg3, A4 arg4) {
    if (queue.InvokeImmediate()) {
        CFuture<R> future;
        future.Set((callee->*method)(arg1, arg2, arg3, arg4));
        return future;
    }
    SFunctor4 *functor = queue.QueueFunctor<SFunctor4>(&InvokeMethod);
    CFuture<R> future;
    CLinkedList<CFutureBase> *promise = queue.promises.Alloc();
    promise->Insert(&future);
    functor->callee = callee;
    functor->method = method;
    functor->promise = promise;
    functor->arg1 = arg1;
    functor->arg2 = arg2;
    functor->arg3 = arg3;
    functor->arg4 = arg4;
    return future;
}

template <class C, class A1, class A2, class A3, class A4> struct CDeferredMethodQueue::SFunctor4<void, C, A1, A2, A3, A4> {
    C *callee;
    TMethod<void (C::*)(A1, A2, A3, A4)> method;
    A1 arg1;
    A2 arg2;
    A3 arg3;
    A4 arg4;
    static void InvokeMethod(CDeferredMethodQueue &, char *data);
    static void QueueMethod(CDeferredMethodQueue &queue, C *callee, void (C::*method)(A1, A2, A3, A4), A1 arg1, A2 arg2, A3 arg3, A4 arg4);
};
template <class C, class A1, class A2, class A3, class A4> inline void CDeferredMethodQueue::SFunctor4<void, C, A1, A2, A3, A4>::InvokeMethod(CDeferredMethodQueue &, char *data) {
    SFunctor4 *functor = (SFunctor4 *)data;
    (functor->callee->*functor->method)(functor->arg1, functor->arg2, functor->arg3, functor->arg4);
}
template <class C, class A1, class A2, class A3, class A4> void CDeferredMethodQueue::SFunctor4<void, C, A1, A2, A3, A4>::QueueMethod(CDeferredMethodQueue &queue, C *callee, void (C::*method)(A1, A2, A3, A4), A1 arg1, A2 arg2, A3 arg3, A4 arg4) {
    if (queue.InvokeImmediate()) {
        (callee->*method)(arg1, arg2, arg3, arg4);
        return;
    }
    SFunctor4 *functor = queue.QueueFunctor<SFunctor4>(&InvokeMethod);
    functor->callee = callee;
    functor->method = method;
    functor->arg1 = arg1;
    functor->arg2 = arg2;
    functor->arg3 = arg3;
    functor->arg4 = arg4;
}

template <class R, class C, class A1, class A2, class A3, class A4, class A5> struct CDeferredMethodQueue::SFunctor5 {
    C *callee;
    TMethod<R (C::*)(A1, A2, A3, A4, A5)> method;
    CLinkedList<CFutureBase> *promise;
    A1 arg1;
    A2 arg2;
    A3 arg3;
    A4 arg4;
    A5 arg5;
    static void InvokeMethod(CDeferredMethodQueue &queue, char *data);
    static CFuture<R> QueueMethod(CDeferredMethodQueue &queue, C *callee, R (C::*method)(A1, A2, A3, A4, A5), A1 arg1, A2 arg2, A3 arg3, A4 arg4, A5 arg5);
};
template <class R, class C, class A1, class A2, class A3, class A4, class A5> inline void CDeferredMethodQueue::SFunctor5<R, C, A1, A2, A3, A4, A5>::InvokeMethod(CDeferredMethodQueue &queue, char *data) {
    SFunctor5 *functor = (SFunctor5 *)data;
    queue.FulfillPromise<R>(functor->promise, (functor->callee->*functor->method)(functor->arg1, functor->arg2, functor->arg3, functor->arg4, functor->arg5));
    CMemory::Destruct(functor);
}
template <class R, class C, class A1, class A2, class A3, class A4, class A5> CFuture<R> CDeferredMethodQueue::SFunctor5<R, C, A1, A2, A3, A4, A5>::QueueMethod(CDeferredMethodQueue &queue, C *callee, R (C::*method)(A1, A2, A3, A4, A5), A1 arg1, A2 arg2, A3 arg3, A4 arg4, A5 arg5) {
    if (queue.InvokeImmediate()) {
        CFuture<R> future;
        future.Set((callee->*method)(arg1, arg2, arg3, arg4, arg5));
        return future;
    }
    SFunctor5 *functor = queue.QueueFunctor<SFunctor5>(&InvokeMethod);
    CFuture<R> future;
    CLinkedList<CFutureBase> *promise = queue.promises.Alloc();
    promise->Insert(&future);
    functor->callee = callee;
    functor->method = method;
    functor->promise = promise;
    functor->arg1 = arg1;
    functor->arg2 = arg2;
    functor->arg3 = arg3;
    functor->arg4 = arg4;
    functor->arg5 = arg5;
    return future;
}

template <class C, class A1, class A2, class A3, class A4, class A5> struct CDeferredMethodQueue::SFunctor5<void, C, A1, A2, A3, A4, A5> {
    C *callee;
    TMethod<void (C::*)(A1, A2, A3, A4, A5)> method;
    A1 arg1;
    A2 arg2;
    A3 arg3;
    A4 arg4;
    A5 arg5;
    static void InvokeMethod(CDeferredMethodQueue &, char *data);
    static void QueueMethod(CDeferredMethodQueue &queue, C *callee, void (C::*method)(A1, A2, A3, A4, A5), A1 arg1, A2 arg2, A3 arg3, A4 arg4, A5 arg5);
};
template <class C, class A1, class A2, class A3, class A4, class A5> inline void CDeferredMethodQueue::SFunctor5<void, C, A1, A2, A3, A4, A5>::InvokeMethod(CDeferredMethodQueue &, char *data) {
    SFunctor5 *functor = (SFunctor5 *)data;
    (functor->callee->*functor->method)(functor->arg1, functor->arg2, functor->arg3, functor->arg4, functor->arg5);
}
template <class C, class A1, class A2, class A3, class A4, class A5> void CDeferredMethodQueue::SFunctor5<void, C, A1, A2, A3, A4, A5>::QueueMethod(CDeferredMethodQueue &queue, C *callee, void (C::*method)(A1, A2, A3, A4, A5), A1 arg1, A2 arg2, A3 arg3, A4 arg4, A5 arg5) {
    if (queue.InvokeImmediate()) {
        (callee->*method)(arg1, arg2, arg3, arg4, arg5);
        return;
    }
    SFunctor5 *functor = queue.QueueFunctor<SFunctor5>(&InvokeMethod);
    functor->callee = callee;
    functor->method = method;
    functor->arg1 = arg1;
    functor->arg2 = arg2;
    functor->arg3 = arg3;
    functor->arg4 = arg4;
    functor->arg5 = arg5;
}

template <class R, class C, class A1, class A2, class A3, class A4, class A5, class A6> struct CDeferredMethodQueue::SFunctor6 {
    C *callee;
    TMethod<R (C::*)(A1, A2, A3, A4, A5, A6)> method;
    CLinkedList<CFutureBase> *promise;
    A1 arg1;
    A2 arg2;
    A3 arg3;
    A4 arg4;
    A5 arg5;
    A6 arg6;
    static void InvokeMethod(CDeferredMethodQueue &queue, char *data);
    static CFuture<R> QueueMethod(CDeferredMethodQueue &queue, C *callee, R (C::*method)(A1, A2, A3, A4, A5, A6), A1 arg1, A2 arg2, A3 arg3, A4 arg4, A5 arg5, A6 arg6);
};
template <class R, class C, class A1, class A2, class A3, class A4, class A5, class A6> inline void CDeferredMethodQueue::SFunctor6<R, C, A1, A2, A3, A4, A5, A6>::InvokeMethod(CDeferredMethodQueue &queue, char *data) {
    SFunctor6 *functor = (SFunctor6 *)data;
    queue.FulfillPromise<R>(functor->promise, (functor->callee->*functor->method)(functor->arg1, functor->arg2, functor->arg3, functor->arg4, functor->arg5, functor->arg6));
    CMemory::Destruct(functor);
}
template <class R, class C, class A1, class A2, class A3, class A4, class A5, class A6> CFuture<R> CDeferredMethodQueue::SFunctor6<R, C, A1, A2, A3, A4, A5, A6>::QueueMethod(CDeferredMethodQueue &queue, C *callee, R (C::*method)(A1, A2, A3, A4, A5, A6), A1 arg1, A2 arg2, A3 arg3, A4 arg4, A5 arg5, A6 arg6) {
    if (queue.InvokeImmediate()) {
        CFuture<R> future;
        future.Set((callee->*method)(arg1, arg2, arg3, arg4, arg5, arg6));
        return future;
    }
    SFunctor6 *functor = queue.QueueFunctor<SFunctor6>(&InvokeMethod);
    CFuture<R> future;
    CLinkedList<CFutureBase> *promise = queue.promises.Alloc();
    promise->Insert(&future);
    functor->callee = callee;
    functor->method = method;
    functor->promise = promise;
    functor->arg1 = arg1;
    functor->arg2 = arg2;
    functor->arg3 = arg3;
    functor->arg4 = arg4;
    functor->arg5 = arg5;
    functor->arg6 = arg6;
    return future;
}

template <class C, class A1, class A2, class A3, class A4, class A5, class A6> struct CDeferredMethodQueue::SFunctor6<void, C, A1, A2, A3, A4, A5, A6> {
    C *callee;
    TMethod<void (C::*)(A1, A2, A3, A4, A5, A6)> method;
    A1 arg1;
    A2 arg2;
    A3 arg3;
    A4 arg4;
    A5 arg5;
    A6 arg6;
    static void InvokeMethod(CDeferredMethodQueue &, char *data);
    static void QueueMethod(CDeferredMethodQueue &queue, C *callee, void (C::*method)(A1, A2, A3, A4, A5, A6), A1 arg1, A2 arg2, A3 arg3, A4 arg4, A5 arg5, A6 arg6);
};
template <class C, class A1, class A2, class A3, class A4, class A5, class A6> inline void CDeferredMethodQueue::SFunctor6<void, C, A1, A2, A3, A4, A5, A6>::InvokeMethod(CDeferredMethodQueue &, char *data) {
    SFunctor6 *functor = (SFunctor6 *)data;
    (functor->callee->*functor->method)(functor->arg1, functor->arg2, functor->arg3, functor->arg4, functor->arg5, functor->arg6);
}
template <class C, class A1, class A2, class A3, class A4, class A5, class A6> void CDeferredMethodQueue::SFunctor6<void, C, A1, A2, A3, A4, A5, A6>::QueueMethod(CDeferredMethodQueue &queue, C *callee, void (C::*method)(A1, A2, A3, A4, A5, A6), A1 arg1, A2 arg2, A3 arg3, A4 arg4, A5 arg5, A6 arg6) {
    if (queue.InvokeImmediate()) {
        (callee->*method)(arg1, arg2, arg3, arg4, arg5, arg6);
        return;
    }
    SFunctor6 *functor = queue.QueueFunctor<SFunctor6>(&InvokeMethod);
    functor->callee = callee;
    functor->method = method;
    functor->arg1 = arg1;
    functor->arg2 = arg2;
    functor->arg3 = arg3;
    functor->arg4 = arg4;
    functor->arg5 = arg5;
    functor->arg6 = arg6;
}

template <class R, class C, class A1, class A2, class A3, class A4, class A5, class A6, class A7> struct CDeferredMethodQueue::SFunctor7 {
    C *callee;
    TMethod<R (C::*)(A1, A2, A3, A4, A5, A6, A7)> method;
    CLinkedList<CFutureBase> *promise;
    A1 arg1;
    A2 arg2;
    A3 arg3;
    A4 arg4;
    A5 arg5;
    A6 arg6;
    A7 arg7;
    static void InvokeMethod(CDeferredMethodQueue &queue, char *data);
    static CFuture<R> QueueMethod(CDeferredMethodQueue &queue, C *callee, R (C::*method)(A1, A2, A3, A4, A5, A6, A7), A1 arg1, A2 arg2, A3 arg3, A4 arg4, A5 arg5, A6 arg6, A7 arg7);
};
template <class R, class C, class A1, class A2, class A3, class A4, class A5, class A6, class A7> inline void CDeferredMethodQueue::SFunctor7<R, C, A1, A2, A3, A4, A5, A6, A7>::InvokeMethod(CDeferredMethodQueue &queue, char *data) {
    SFunctor7 *functor = (SFunctor7 *)data;
    queue.FulfillPromise<R>(functor->promise, (functor->callee->*functor->method)(functor->arg1, functor->arg2, functor->arg3, functor->arg4, functor->arg5, functor->arg6, functor->arg7));
    CMemory::Destruct(functor);
}
template <class R, class C, class A1, class A2, class A3, class A4, class A5, class A6, class A7> CFuture<R> CDeferredMethodQueue::SFunctor7<R, C, A1, A2, A3, A4, A5, A6, A7>::QueueMethod(CDeferredMethodQueue &queue, C *callee, R (C::*method)(A1, A2, A3, A4, A5, A6, A7), A1 arg1, A2 arg2, A3 arg3, A4 arg4, A5 arg5, A6 arg6, A7 arg7) {
    if (queue.InvokeImmediate()) {
        CFuture<R> future;
        future.Set((callee->*method)(arg1, arg2, arg3, arg4, arg5, arg6, arg7));
        return future;
    }
    SFunctor7 *functor = queue.QueueFunctor<SFunctor7>(&InvokeMethod);
    CFuture<R> future;
    CLinkedList<CFutureBase> *promise = queue.promises.Alloc();
    promise->Insert(&future);
    functor->callee = callee;
    functor->method = method;
    functor->promise = promise;
    functor->arg1 = arg1;
    functor->arg2 = arg2;
    functor->arg3 = arg3;
    functor->arg4 = arg4;
    functor->arg5 = arg5;
    functor->arg6 = arg6;
    functor->arg7 = arg7;
    return future;
}

template <class C, class A1, class A2, class A3, class A4, class A5, class A6, class A7> struct CDeferredMethodQueue::SFunctor7<void, C, A1, A2, A3, A4, A5, A6, A7> {
    C *callee;
    TMethod<void (C::*)(A1, A2, A3, A4, A5, A6, A7)> method;
    A1 arg1;
    A2 arg2;
    A3 arg3;
    A4 arg4;
    A5 arg5;
    A6 arg6;
    A7 arg7;
    static void InvokeMethod(CDeferredMethodQueue &, char *data);
    static void QueueMethod(CDeferredMethodQueue &queue, C *callee, void (C::*method)(A1, A2, A3, A4, A5, A6, A7), A1 arg1, A2 arg2, A3 arg3, A4 arg4, A5 arg5, A6 arg6, A7 arg7);
};
template <class C, class A1, class A2, class A3, class A4, class A5, class A6, class A7> inline void CDeferredMethodQueue::SFunctor7<void, C, A1, A2, A3, A4, A5, A6, A7>::InvokeMethod(CDeferredMethodQueue &, char *data) {
    SFunctor7 *functor = (SFunctor7 *)data;
    (functor->callee->*functor->method)(functor->arg1, functor->arg2, functor->arg3, functor->arg4, functor->arg5, functor->arg6, functor->arg7);
}
template <class C, class A1, class A2, class A3, class A4, class A5, class A6, class A7> void CDeferredMethodQueue::SFunctor7<void, C, A1, A2, A3, A4, A5, A6, A7>::QueueMethod(CDeferredMethodQueue &queue, C *callee, void (C::*method)(A1, A2, A3, A4, A5, A6, A7), A1 arg1, A2 arg2, A3 arg3, A4 arg4, A5 arg5, A6 arg6, A7 arg7) {
    if (queue.InvokeImmediate()) {
        (callee->*method)(arg1, arg2, arg3, arg4, arg5, arg6, arg7);
        return;
    }
    SFunctor7 *functor = queue.QueueFunctor<SFunctor7>(&InvokeMethod);
    functor->callee = callee;
    functor->method = method;
    functor->arg1 = arg1;
    functor->arg2 = arg2;
    functor->arg3 = arg3;
    functor->arg4 = arg4;
    functor->arg5 = arg5;
    functor->arg6 = arg6;
    functor->arg7 = arg7;
}

template <class R, class C, class A1, class A2, class A3, class A4, class A5, class A6, class A7, class A8> struct CDeferredMethodQueue::SFunctor8 {
    C *callee;
    TMethod<R (C::*)(A1, A2, A3, A4, A5, A6, A7, A8)> method;
    CLinkedList<CFutureBase> *promise;
    A1 arg1;
    A2 arg2;
    A3 arg3;
    A4 arg4;
    A5 arg5;
    A6 arg6;
    A7 arg7;
    A8 arg8;
    static void InvokeMethod(CDeferredMethodQueue &queue, char *data);
    static CFuture<R> QueueMethod(CDeferredMethodQueue &queue, C *callee, R (C::*method)(A1, A2, A3, A4, A5, A6, A7, A8), A1 arg1, A2 arg2, A3 arg3, A4 arg4, A5 arg5, A6 arg6, A7 arg7, A8 arg8);
};
template <class R, class C, class A1, class A2, class A3, class A4, class A5, class A6, class A7, class A8> inline void CDeferredMethodQueue::SFunctor8<R, C, A1, A2, A3, A4, A5, A6, A7, A8>::InvokeMethod(CDeferredMethodQueue &queue, char *data) {
    SFunctor8 *functor = (SFunctor8 *)data;
    queue.FulfillPromise<R>(functor->promise, (functor->callee->*functor->method)(functor->arg1, functor->arg2, functor->arg3, functor->arg4, functor->arg5, functor->arg6, functor->arg7, functor->arg8));
    CMemory::Destruct(functor);
}
template <class R, class C, class A1, class A2, class A3, class A4, class A5, class A6, class A7, class A8> CFuture<R> CDeferredMethodQueue::SFunctor8<R, C, A1, A2, A3, A4, A5, A6, A7, A8>::QueueMethod(CDeferredMethodQueue &queue, C *callee, R (C::*method)(A1, A2, A3, A4, A5, A6, A7, A8), A1 arg1, A2 arg2, A3 arg3, A4 arg4, A5 arg5, A6 arg6, A7 arg7, A8 arg8) {
    if (queue.InvokeImmediate()) {
        CFuture<R> future;
        future.Set((callee->*method)(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8));
        return future;
    }
    SFunctor8 *functor = queue.QueueFunctor<SFunctor8>(&InvokeMethod);
    CFuture<R> future;
    CLinkedList<CFutureBase> *promise = queue.promises.Alloc();
    promise->Insert(&future);
    functor->callee = callee;
    functor->method = method;
    functor->promise = promise;
    functor->arg1 = arg1;
    functor->arg2 = arg2;
    functor->arg3 = arg3;
    functor->arg4 = arg4;
    functor->arg5 = arg5;
    functor->arg6 = arg6;
    functor->arg7 = arg7;
    functor->arg8 = arg8;
    return future;
}

template <class C, class A1, class A2, class A3, class A4, class A5, class A6, class A7, class A8> struct CDeferredMethodQueue::SFunctor8<void, C, A1, A2, A3, A4, A5, A6, A7, A8> {
    C *callee;
    TMethod<void (C::*)(A1, A2, A3, A4, A5, A6, A7, A8)> method;
    A1 arg1;
    A2 arg2;
    A3 arg3;
    A4 arg4;
    A5 arg5;
    A6 arg6;
    A7 arg7;
    A8 arg8;
    static void InvokeMethod(CDeferredMethodQueue &, char *data);
    static void QueueMethod(CDeferredMethodQueue &queue, C *callee, void (C::*method)(A1, A2, A3, A4, A5, A6, A7, A8), A1 arg1, A2 arg2, A3 arg3, A4 arg4, A5 arg5, A6 arg6, A7 arg7, A8 arg8);
};
template <class C, class A1, class A2, class A3, class A4, class A5, class A6, class A7, class A8> inline void CDeferredMethodQueue::SFunctor8<void, C, A1, A2, A3, A4, A5, A6, A7, A8>::InvokeMethod(CDeferredMethodQueue &, char *data) {
    SFunctor8 *functor = (SFunctor8 *)data;
    (functor->callee->*functor->method)(functor->arg1, functor->arg2, functor->arg3, functor->arg4, functor->arg5, functor->arg6, functor->arg7, functor->arg8);
}
template <class C, class A1, class A2, class A3, class A4, class A5, class A6, class A7, class A8> void CDeferredMethodQueue::SFunctor8<void, C, A1, A2, A3, A4, A5, A6, A7, A8>::QueueMethod(CDeferredMethodQueue &queue, C *callee, void (C::*method)(A1, A2, A3, A4, A5, A6, A7, A8), A1 arg1, A2 arg2, A3 arg3, A4 arg4, A5 arg5, A6 arg6, A7 arg7, A8 arg8) {
    if (queue.InvokeImmediate()) {
        (callee->*method)(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
        return;
    }
    SFunctor8 *functor = queue.QueueFunctor<SFunctor8>(&InvokeMethod);
    functor->callee = callee;
    functor->method = method;
    functor->arg1 = arg1;
    functor->arg2 = arg2;
    functor->arg3 = arg3;
    functor->arg4 = arg4;
    functor->arg5 = arg5;
    functor->arg6 = arg6;
    functor->arg7 = arg7;
    functor->arg8 = arg8;
}
class CDeferredMethodSetInvokeImmediate {
public:
    CDeferredMethodQueue &methodqueue;
    CDeferredMethodSetInvokeImmediate(CDeferredMethodQueue &q) : methodqueue(q) { methodqueue.SetInvokeImmediate(); }
    ~CDeferredMethodSetInvokeImmediate() { methodqueue.ClearInvokeImmediate(); }
};
static_assert(sizeof(::NRadEngine::CDeferredMethodSetInvokeImmediate) == 8, "sizeof NRadEngine::CDeferredMethodSetInvokeImmediate");

}
static_assert(sizeof(::NRadEngine::CDeferredMethodQueue) == 504, "sizeof NRadEngine::CDeferredMethodQueue");
static_assert(offsetof(::NRadEngine::CDeferredMethodQueue, allocator) == 8, "offsetof NRadEngine::CDeferredMethodQueue::allocator");
static_assert(offsetof(::NRadEngine::CDeferredMethodQueue, functors) == 16, "offsetof NRadEngine::CDeferredMethodQueue::functors");
static_assert(offsetof(::NRadEngine::CDeferredMethodQueue, promises) == 360, "offsetof NRadEngine::CDeferredMethodQueue::promises");
static_assert(offsetof(::NRadEngine::CDeferredMethodQueue, groups) == 392, "offsetof NRadEngine::CDeferredMethodQueue::groups");
static_assert(offsetof(::NRadEngine::CDeferredMethodQueue, buffer) == 456, "offsetof NRadEngine::CDeferredMethodQueue::buffer");
static_assert(offsetof(::NRadEngine::CDeferredMethodQueue, used) == 480, "offsetof NRadEngine::CDeferredMethodQueue::used");
static_assert(offsetof(::NRadEngine::CDeferredMethodQueue, invocationcounter) == 488, "offsetof NRadEngine::CDeferredMethodQueue::invocationcounter");
static_assert(offsetof(::NRadEngine::CDeferredMethodQueue, invokeimmediate) == 496, "offsetof NRadEngine::CDeferredMethodQueue::invokeimmediate");
#include <stddef.h>
namespace NRadEngine { class CDeferredMethodQueue; }
namespace NRadEngine {
class CDeferredMethodMarker {
public:
    const ::NRadEngine::CDeferredMethodQueue * queue;
    unsigned __int64 counter;
    CDeferredMethodMarker();
    CDeferredMethodMarker(const ::NRadEngine::CDeferredMethodQueue *, unsigned __int64);
    unsigned int Valid() const;
    unsigned int Ready() const;
};
}
static_assert(sizeof(::NRadEngine::CDeferredMethodMarker) == 16, "sizeof NRadEngine::CDeferredMethodMarker");
static_assert(offsetof(::NRadEngine::CDeferredMethodMarker, queue) == 0, "offsetof NRadEngine::CDeferredMethodMarker::queue");
static_assert(offsetof(::NRadEngine::CDeferredMethodMarker, counter) == 8, "offsetof NRadEngine::CDeferredMethodMarker::counter");

inline NRadEngine::CDeferredMethodMarker::CDeferredMethodMarker(const ::NRadEngine::CDeferredMethodQueue *q, unsigned __int64 count) : queue(q), counter(count) {}
inline ::NRadEngine::CDeferredMethodMarker NRadEngine::CDeferredMethodQueue::GetMarker() const {
    if (InvokeImmediate())
        return CDeferredMethodMarker(this, invocationcounter - 1);
    return CDeferredMethodMarker(this, invocationcounter);
}

inline unsigned int NRadEngine::CDeferredMethodMarker::Valid() const { return queue != 0; }
inline unsigned int NRadEngine::CDeferredMethodMarker::Ready() const { return queue ? queue->CheckMarker(counter) : 0; }

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::CDeferredMethodMarker::CDeferredMethodMarker() : queue(nullptr), counter(0) {}

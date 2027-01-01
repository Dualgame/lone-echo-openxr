#pragma once

#include "engine/libs/broadcast/tcpbroadcastertypes.h"
#include "engine/libs/containers/cheaparray.h"
#include <stddef.h>
namespace NRadEngine { template <class T0, __int64 N1> class CHeapQueue; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { struct STcpPeer; }
namespace NRadEngine {
enum ETcpBroadcastPeerMode : unsigned __int64 { eIncoming = 0, eOutgoing = 1 };
}
typedef ::NRadEngine::CHeapQueue<::NRadEngine::STcpPeer,0> NRadEngine_CHeapQueue_NRadEngine_STcpPeer_0;
namespace NRadEngine {
template <> class CHeapQueue<::NRadEngine::STcpPeer,0> {
public:
    ::NRadEngine::CHeapArray<::NRadEngine::STcpPeer,0> entries;
    unsigned __int64 writeidx;
    unsigned __int64 readidx;
    CHeapQueue();
    CHeapQueue(unsigned __int64, ::NRadEngine::CAllocator *);
    CHeapQueue(const ::NRadEngine::CHeapQueue<::NRadEngine::STcpPeer,0> &);
    CHeapQueue(::NRadEngine::CHeapQueue<::NRadEngine::STcpPeer,0> &&);
    ~CHeapQueue();
    ::NRadEngine::CHeapQueue<::NRadEngine::STcpPeer,0> & operator=(const ::NRadEngine::CHeapQueue<::NRadEngine::STcpPeer,0> &);
    ::NRadEngine::CHeapQueue<::NRadEngine::STcpPeer,0> & operator=(::NRadEngine::CHeapQueue<::NRadEngine::STcpPeer,0> &&);
    void Reset();
    void Reset(unsigned __int64, ::NRadEngine::CAllocator *);
    void Optimize();
    unsigned __int64 Used() const;
    unsigned __int64 Allocated() const;
    static unsigned __int64 EntrySize();
    unsigned __int64 UsedSize() const;
    unsigned __int64 Size() const;
    ::NRadEngine::STcpPeer & Front();
    const ::NRadEngine::STcpPeer & Front() const;
    ::NRadEngine::STcpPeer & Back();
    const ::NRadEngine::STcpPeer & Back() const;
    unsigned int Dequeue();
    unsigned int Dequeue(::NRadEngine::STcpPeer &);
};
}
static_assert(sizeof(::NRadEngine_CHeapQueue_NRadEngine_STcpPeer_0) == 40, "sizeof NRadEngine_CHeapQueue_NRadEngine_STcpPeer_0");
static_assert(offsetof(::NRadEngine_CHeapQueue_NRadEngine_STcpPeer_0, entries) == 0, "offsetof NRadEngine_CHeapQueue_NRadEngine_STcpPeer_0::entries");
static_assert(offsetof(::NRadEngine_CHeapQueue_NRadEngine_STcpPeer_0, writeidx) == 24, "offsetof NRadEngine_CHeapQueue_NRadEngine_STcpPeer_0::writeidx");
static_assert(offsetof(::NRadEngine_CHeapQueue_NRadEngine_STcpPeer_0, readidx) == 32, "offsetof NRadEngine_CHeapQueue_NRadEngine_STcpPeer_0::readidx");
typedef ::NRadEngine::CHeapQueue<unsigned int,0> NRadEngine_CHeapQueue_unsigned_int_0;
namespace NRadEngine {
template <> class CHeapQueue<unsigned int,0> {
public:
    ::NRadEngine::CHeapArray<unsigned int,0> entries;
    unsigned __int64 writeidx;
    unsigned __int64 readidx;
    CHeapQueue();
    CHeapQueue(unsigned __int64, ::NRadEngine::CAllocator *);
    CHeapQueue(const ::NRadEngine::CHeapQueue<unsigned int,0> &);
    CHeapQueue(::NRadEngine::CHeapQueue<unsigned int,0> &&);
    ~CHeapQueue();
    ::NRadEngine::CHeapQueue<unsigned int,0> & operator=(const ::NRadEngine::CHeapQueue<unsigned int,0> &);
    ::NRadEngine::CHeapQueue<unsigned int,0> & operator=(::NRadEngine::CHeapQueue<unsigned int,0> &&);
    void Reset();
    void Reset(unsigned __int64, ::NRadEngine::CAllocator *);
    void Optimize();
    unsigned __int64 Used() const;
    unsigned __int64 Allocated() const;
    static unsigned __int64 EntrySize();
    unsigned __int64 UsedSize() const;
    unsigned __int64 Size() const;
    unsigned int & Front();
    const unsigned int & Front() const;
    unsigned int & Back();
    const unsigned int & Back() const;
    unsigned int Dequeue();
    unsigned int Dequeue(unsigned int &);
};
}
static_assert(sizeof(::NRadEngine_CHeapQueue_unsigned_int_0) == 40, "sizeof NRadEngine_CHeapQueue_unsigned_int_0");
static_assert(offsetof(::NRadEngine_CHeapQueue_unsigned_int_0, entries) == 0, "offsetof NRadEngine_CHeapQueue_unsigned_int_0::entries");
static_assert(offsetof(::NRadEngine_CHeapQueue_unsigned_int_0, writeidx) == 24, "offsetof NRadEngine_CHeapQueue_unsigned_int_0::writeidx");
static_assert(offsetof(::NRadEngine_CHeapQueue_unsigned_int_0, readidx) == 32, "offsetof NRadEngine_CHeapQueue_unsigned_int_0::readidx");

#ifndef LEQ_ANDROID  // completion ports; nothing of it is reached (see below)
#include <windows.h>
#undef SetPort
#include "engine/libs/broadcast/ctcpbroadcaster.h"
#include "engine/libs/broadcast/stcppeertimestampq.h"
#include "engine/libs/containers/cfastallocator.h"
#include "engine/libs/containers/cpool.h"
#include "engine/libs/environment/cenvironment.h"
#include "engine/libs/environment/cenvdata.h"
#include "engine/libs/error/cerrordb.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/callocatorselect.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/essentials/cplatformservice.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/network/cnetstreamdefragmenter.h"
#include "engine/libs/network/ctlscodec.h"
#include "engine/libs/network/cwebsocketcodec.h"
#include "engine/libs/os/thread/csysthread.h"
#include "engine/libs/os/csystime.h"
#include "engine/libs/os/network/csystcpip.h"
#include "engine/libs/threading/cspinlockptr.h"
#include "engine/libs/threading/cthreaddata.h"
#include <atomic>

namespace NRadEngine {
extern const unsigned __int64 kTcpBroadcasterTimeout;
extern const unsigned __int64 kTcpBroadcasterKeepAliveDelay;

static const unsigned __int64 kFastAllocatorPools[24] = {8192, 4096, 2048, 1024, 1024, 1024, 1024, 1024, 512, 512, 256};
static __declspec(thread) CStackAllocator *gStackAlloc;
static const unsigned __int64 kStackMemory = 0x40000;

unsigned int InitializeThreadEnvironment(unsigned int mainthread)
{
    RAD_ASSERT(mainthread == false);
    CEnvironment::CScopedLock l_(CGlobal<CEnvironment>::Instance_());
    if (!CMemoryContext::CurrentPtr())
        CMemoryContext::SetCurrent(&CMemoryContext::System());
    CSystemAllocatorSelect a_;
    RAD_ASSERT(gStackAlloc == nullptr);
    gStackAlloc = RAD_NEW_IN_(CMemoryContext::System(), CStackAllocator)();
    CThreadData<CStackAllocator, 0>::InitData(gStackAlloc);
    void *mem = CMemoryContext::System().Alloc(kStackMemory);
    gStackAlloc->Init(mem, &CMemoryContext::System(), &CMemoryContext::System(), kStackMemory, "System.GlobalStack (TCP Worker)", 0x2000);
    CEnvData<CErrorDb, 0>::InitData((CEnvData<CErrorDb, 0>::EInitMode)0);
    CErrorDb::InstallBasicErrorTypes();
    return 1;
}

unsigned int ShutdownThreadEnvironment(unsigned int mainthread)
{
    RAD_ASSERT(mainthread == false);
    CEnvironment::CScopedLock l_(CGlobal<CEnvironment>::Instance_());
    CSystemAllocatorSelect a_;
    CErrorDb::ClearBasicErrorTypes();
    CEnvData<CErrorDb, 0>::ShutdownData();
    char *stackmem = gStackAlloc->Memory();
    gStackAlloc->Shutdown();
    CMemoryContext::System().Free(stackmem);
    CThreadData<CStackAllocator, 0>::ShutdownData();
    gStackAlloc = nullptr;
    return 1;
}

inline CHeapQueue<STcpPeer, 0>::CHeapQueue(unsigned __int64 count, CAllocator *allocator) : entries(count, allocator), writeidx(0), readidx(0) {}
inline CHeapQueue<STcpPeer, 0>::~CHeapQueue() {}
inline CHeapQueue<unsigned int, 0>::CHeapQueue(unsigned __int64 count, CAllocator *allocator) : entries(count, allocator), writeidx(0), readidx(0) {}
inline CHeapQueue<unsigned int, 0>::~CHeapQueue() {}

struct SServerData : public STcpBroadcasterData {
    struct SIoBuffer : public _OVERLAPPED {
        enum EOperation : unsigned int { eAccept = 0, eRecv = 1, eSend = 2, NOperations = 3 };
        static const char *const kOpNames[NOperations];
        unsigned int key;
        EOperation op;
        CHeapArray<char, 0> buf;
        void Reset(EOperation, unsigned __int64, CAllocator &);
        void Reset(EOperation);
    };
    struct SPeerData {
    protected:
        std::atomic<unsigned int> nref;
        std::atomic<unsigned int> nsend;
    public:
        unsigned int key;
        SPad<4> keypad;
        SServerData *owner;
        unsigned __int64 socket;
        CTlsCodec tlscodec;
        CWebSocketCodec wscodec;
        CNetStreamDefragmenter defragmenter;
        ETcpBroadcastPeerMode mode;
        CSysNet::SAddress addr;
        CUriContainer uri;
        CFixedStringT<128> displayname;
        unsigned __int64 lastsenttimeus;
        unsigned __int64 lastrecvtimeus;
        std::atomic_flag sendlock;
        std::atomic<bool> connecting;
        std::atomic<bool> disconnecting;
        SPad<2> flagpad;
        STcpPeerStats stats;
        SPeerData()
            : nref(1), nsend(0), key((unsigned int)-1), keypad(0), owner(nullptr), socket((unsigned __int64)-1),
              tlscodec(CDelegate<int, const CArrayView<const unsigned char, 0> &>(this, &SPeerData::CodecSendCB),
                       CDelegate<int, const CArrayView<unsigned char, 0> &>(&wscodec, &CWebSocketCodec::DecodeExternal)),
              wscodec(CDelegate<int, const CArrayView<const unsigned char, 0> &>(&tlscodec, &CTlsCodec::Send),
                      CDelegate<int, const CArrayView<unsigned char, 0> &>(&defragmenter, &CNetStreamDefragmenter::DefragmentExternal)),
              mode(eIncoming), addr(CSysNet::SAddress::eInvalid), displayname("[UNINITIALIZED]"), lastsenttimeus(CSysTime::GetTickUs()),
              lastrecvtimeus(CSysTime::GetTickUs()), sendlock(), connecting(false), disconnecting(false), flagpad(0), stats()
        {
        }
        ~SPeerData()
        {
            RAD_ASSERT(owner != nullptr);
            RAD_ASSERT(nref.load(std::memory_order_relaxed) == 0);
            RAD_CHECK_NOBREAK(CSysTcpIp::CloseSocket(socket));
        }
        void AddRef(SIoBuffer::EOperation);
        void RmvRef(SIoBuffer::EOperation);
        unsigned int TryAddRef(SIoBuffer::EOperation);
        void Disconnect(unsigned int);
        int CodecSendCB(const CArrayView<const unsigned char, 0> &);
        int HandshakeCompleteCB(char *, unsigned __int64 &);
        int ReceiveHeaderCB(char *, unsigned __int64 &);
        int ReceiveBodyCB(char *, unsigned __int64 &);
    };
    struct SThreadData {
        SServerData &owner;
        unsigned int key;
        SPad<4> pad;
        unsigned __int64 handle;
        SThreadData(SServerData &o) : owner(o), key((unsigned int)-1), pad(0), handle(0) {}
        ~SThreadData()
        {
            if (handle)
                ::CloseHandle(HANDLE(handle));
        }
    };
    struct SConnectionListener {
        CUriContainer uri;
        unsigned __int64 socket;
        unsigned __int64 acceptevt;
        SConnectionListener() : socket((unsigned __int64)-1), acceptevt(0) { CSysThread::CreateWaitEvent(acceptevt, 0, 1); }
        ~SConnectionListener()
        {
            if (socket != (unsigned __int64)-1)
                RAD_CHECK_NOBREAK(CSysTcpIp::CloseSocket(socket));
            if (acceptevt)
                CSysThread::DestroyWaitEvent(acceptevt);
        }
    };

    unsigned int (*initializethreadenvcb)(unsigned int);
    unsigned int (*shutdownthreadenvcb)(unsigned int);
    CFastAllocator *alloc;
    void *ioqueue;
    SPad<4> minworkerspad;
    unsigned int minworkers;
    unsigned __int64 timeoutus;
    unsigned __int64 keepalivedelayus;
    CHeapArray<SConnectionListener, 1> listeners;
    int(__stdcall *AcceptEx)(unsigned __int64, unsigned __int64, void *, unsigned RAD_LONG, unsigned RAD_LONG, unsigned RAD_LONG, unsigned RAD_LONG *, _OVERLAPPED *);
    void(__stdcall *GetAcceptExSockaddrs)(void *, unsigned RAD_LONG, unsigned RAD_LONG, unsigned RAD_LONG, sockaddr **, int *, sockaddr **, int *);
    CSpinLockPtr outgoingpeerslock;
    CHeapQueue<STcpPeer, 0> outgoingpeers;
    CPool<SPeerData, 1, 64> peers;
    CPoolBuffer<unsigned int, 0> peersgen;
    CPool<SIoBuffer, 1, 64> iobuffers;
    CPool<SThreadData, 1, 64> ioworkers;
    CSpinLockPtr peerstodestroylock;
    CHeapQueue<unsigned int, 0> peerstodestroy;
    STcpPeerTimestampQ timeout;
    STcpPeerTimestampQ keepalive;
    SPad<24> sharedpad;
    std::atomic<unsigned int> nworking;
    SPad<60> workerpad;

    SServerData(CTcpBroadcaster &o)
        : STcpBroadcasterData(o), initializethreadenvcb(nullptr), shutdownthreadenvcb(nullptr), alloc(nullptr), ioqueue(nullptr), minworkerspad(0), minworkers(2),
          timeoutus(kTcpBroadcasterTimeout * 1000000), keepalivedelayus(kTcpBroadcasterKeepAliveDelay * 1000000), listeners(2, CMemoryContext::CurrentPtr()),
          AcceptEx(nullptr), GetAcceptExSockaddrs(nullptr), outgoingpeerslock(CMemoryContext::Current()), outgoingpeers(8, CMemoryContext::CurrentPtr()),
          peers(1024, 0), peersgen(0), iobuffers(2048, 0), ioworkers(32, 0), peerstodestroylock(CMemoryContext::Current()),
          peerstodestroy(1024, CMemoryContext::CurrentPtr()), timeout(CMemParmsT<unsigned __int64>(0, 1024, CMemoryContext::CurrentPtr())),
          keepalive(CMemParmsT<unsigned __int64>(0, 8, CMemoryContext::CurrentPtr())), sharedpad(0), nworking(0), workerpad(0)
    {
        AddPeerBuffer(peersgen);
        initializethreadenvcb = CPlatformService::InitMethod();
        if (!initializethreadenvcb)
            initializethreadenvcb = &InitializeThreadEnvironment;
        shutdownthreadenvcb = CPlatformService::ShutdownMethod();
        if (!shutdownthreadenvcb)
            shutdownthreadenvcb = &ShutdownThreadEnvironment;
        alloc = RAD_NEW(CFastAllocator)();
        alloc->Setup(CMemoryContext::CurrentPtr(), "TCP Broadcast Fast Heap", 4, 13, kFastAllocatorPools);
        alloc->SetThreadSafe(1);
    }
    virtual ~SServerData() { RAD_DELETE(alloc); }
    int Initialize(const CSet<CUriContainer, CTable> &, const STcpServerSettings &);
    virtual void Shutdown();
    virtual unsigned int IsServer() const;
    virtual void AddPeerBuffer(CPoolBufferBase &);
    virtual unsigned __int64 PeerCount() const;
    virtual unsigned int HasPeer(STcpPeer) const;
    virtual unsigned int Connecting(STcpPeer) const;
    virtual unsigned int Connected(STcpPeer) const;
    virtual unsigned int Disconnecting(STcpPeer) const;
    virtual CSysNet::SAddress Address(STcpPeer) const;
    virtual const char *PeerDisplayName(STcpPeer) const;
    virtual STcpPeer Peer(const CSysNet::SAddress &) const;
    virtual STcpPeer Peer(unsigned int) const;
    void ConfigurePeerSocket(unsigned __int64);
    SPeerData *AllocPeer(STcpPeer &);
    virtual void FreePeer(STcpPeer);
    int Connect(STcpPeer, const CUriContainer &);
    virtual void Disconnect(STcpPeer);
    virtual void DisconnectAll();
    virtual STcpPeer CreatePeer(const CUriContainer &);
    STcpPeer CreatePeer(unsigned __int64);
    virtual void DestroyPeer(STcpPeer);
    const SPeerData *PeerData(STcpPeer) const;
    SPeerData *PeerData(STcpPeer);
    virtual void Send(STcpPeer, CSymbol64, const void *, unsigned __int64, const void *, unsigned __int64);
    virtual void Update();
    virtual const STcpPeerStats *Stats(STcpPeer) const;
    virtual STcpPeerStats *Stats(STcpPeer);
    SIoBuffer *AllocateIoBuffer();
    void FreeIoBuffer(const SIoBuffer &);
    int OnConnectionEstablished(STcpPeer);
    int QueuePeer(const SConnectionListener &, SIoBuffer *);
    unsigned int AcceptCompletion(unsigned int, STcpPeer, SIoBuffer &);
    unsigned int RecvCompletion(STcpPeer, SIoBuffer &, unsigned __int64);
    unsigned int SendCompletion(STcpPeer, SIoBuffer &, unsigned __int64);
    unsigned int DoWork();
    static __int64 Thread_Worker(void *);
};
static_assert(sizeof(SServerData) == 0x668 && sizeof(SServerData::SIoBuffer) == 0x40 && sizeof(SServerData::SPeerData) == 0x778, "sizes");
static_assert(sizeof(SServerData::SThreadData) == 0x18 && sizeof(SServerData::SConnectionListener) == 0x130, "sizes");

const char *const SServerData::SIoBuffer::kOpNames[SServerData::SIoBuffer::NOperations] = {"Accept", "Recv", "Send"};
}
#endif

#include "engine/libs/broadcast/ctcpbroadcaster.h"
#include "engine/libs/broadcast/tcpbroadcastertypes.h"
#include "engine/libs/containers/cdelegate.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/containers/chashtable.h"
#include "engine/libs/containers/cpool.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/network/curicontainer.h"
#include "engine/libs/os/network/csysnet.h"
#include "engine/libs/threading/creentrantmutex.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CTcpBroadcaster; }
namespace NRadEngine { class CPoolBufferBase; }
namespace NRadEngine { struct STcpPeer; }
namespace NRadEngine { class CUriContainer; }
namespace NRadEngine { template <class T0> struct STcpMsg; }
namespace NRadEngine { struct STcpPeerConnectEvent; }
namespace NRadEngine { struct STcpPeerConnectFailedEvent; }
namespace NRadEngine { struct STcpPeerDisconnectEvent; }
namespace NRadEngine { struct STcpPeerStats; }
namespace NRadEngine {
enum ETcpBroadcastConnectionMode : unsigned short { eContinuous = 0, eLazy = 1 };
}
namespace NRadEngine {
struct STcpConnectionRequireEvent {
public:
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
};
}
static_assert(sizeof(::NRadEngine::STcpConnectionRequireEvent) == 1, "sizeof NRadEngine::STcpConnectionRequireEvent");
namespace NRadEngine {
struct STcpConnectionUnrequireEvent {
public:
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
};
}
static_assert(sizeof(::NRadEngine::STcpConnectionUnrequireEvent) == 1, "sizeof NRadEngine::STcpConnectionUnrequireEvent");
namespace NRadEngine {
struct STcpBroadcastListener {
public:
    unsigned short next;
    ::NRadEngine::SPad<2> pad;
    unsigned int removing : 1;
    unsigned int unused : 31;
    ::NRadEngine::CSymbol64 type;
    ::NRadEngine::CDelegateProxy<void,::NRadEngine::STcpPeer,void const*,unsigned __int64> px;
    STcpBroadcastListener();
};
}
static_assert(sizeof(::NRadEngine::STcpBroadcastListener) == 48, "sizeof NRadEngine::STcpBroadcastListener");
static_assert(offsetof(::NRadEngine::STcpBroadcastListener, next) == 0, "offsetof NRadEngine::STcpBroadcastListener::next");
static_assert(offsetof(::NRadEngine::STcpBroadcastListener, pad) == 2, "offsetof NRadEngine::STcpBroadcastListener::pad");
static_assert(offsetof(::NRadEngine::STcpBroadcastListener, type) == 8, "offsetof NRadEngine::STcpBroadcastListener::type");
static_assert(offsetof(::NRadEngine::STcpBroadcastListener, px) == 16, "offsetof NRadEngine::STcpBroadcastListener::px");
namespace NRadEngine {
struct STcpBroadcastHeader {
public:
    ::NRadEngine::CSymbol64 type;
    unsigned __int64 size;
};
}
static_assert(sizeof(::NRadEngine::STcpBroadcastHeader) == 16, "sizeof NRadEngine::STcpBroadcastHeader");
static_assert(offsetof(::NRadEngine::STcpBroadcastHeader, type) == 0, "offsetof NRadEngine::STcpBroadcastHeader::type");
static_assert(offsetof(::NRadEngine::STcpBroadcastHeader, size) == 8, "offsetof NRadEngine::STcpBroadcastHeader::size");
namespace NRadEngine {
struct STcpPeerStats {
public:
    struct {
    public:
        unsigned __int64 totalmsg = 0;
        unsigned __int64 msgtotalbytes = 0;
        unsigned __int64 totalbytes = 0;
    } sent;
    struct {
    public:
        unsigned __int64 totalmsg = 0;
        unsigned __int64 msgtotalbytes = 0;
        unsigned __int64 totalbytes = 0;
    } recv;
};
}
static_assert(sizeof(::NRadEngine::STcpPeerStats) == 48, "sizeof NRadEngine::STcpPeerStats");
static_assert(offsetof(::NRadEngine::STcpPeerStats, sent) == 0, "offsetof NRadEngine::STcpPeerStats::sent");
static_assert(offsetof(::NRadEngine::STcpPeerStats, recv) == 24, "offsetof NRadEngine::STcpPeerStats::recv");
namespace NRadEngine {
struct STcpBroadcasterData {
public:
    struct SConnection;
    ::NRadEngine::CTcpBroadcaster & owner;
    ::NRadEngine::CSysNet::SAddress addr;
    ::NRadEngine::CFixedStringT<24> displayname;
    ::NRadEngine::CHashTable<::NRadEngine::STcpBroadcasterData::SConnection,unsigned __int64,&NRadEngine::CastHashKey<unsigned __int64>> connections;
    ::NRadEngine::CPoolBuffer<::NRadEngine::CSymbol64,0> peersconnectionid;
    ::NRadEngine::CPool<::NRadEngine::STcpBroadcastListener,1,0> listeners;
    ::NRadEngine::CHashTable<unsigned short,unsigned __int64,&::NRadEngine::CastHashKey<unsigned __int64> > listenidx;
    unsigned int statsenabled : 1;
    unsigned int unused : 31;
    ::NRadEngine::SPad<4> pad;
    ::NRadEngine::STcpPeerStats stats;
    ::NRadEngine::STcpPeerStats allpeerstats;
    STcpBroadcasterData(::NRadEngine::CTcpBroadcaster &);
    virtual ~STcpBroadcasterData();
    virtual void Shutdown() = 0;
    virtual unsigned int IsServer() const = 0;
    virtual void AddPeerBuffer(::NRadEngine::CPoolBufferBase &) = 0;
    virtual unsigned __int64 PeerCount() const = 0;
    virtual unsigned int HasPeer(::NRadEngine::STcpPeer) const = 0;
    virtual unsigned int Connecting(::NRadEngine::STcpPeer) const = 0;
    virtual unsigned int Connected(::NRadEngine::STcpPeer) const = 0;
    virtual unsigned int Disconnecting(::NRadEngine::STcpPeer) const = 0;
    virtual ::NRadEngine::CSysNet::SAddress Address(::NRadEngine::STcpPeer) const = 0;
    virtual const char * PeerDisplayName(::NRadEngine::STcpPeer) const = 0;
    virtual ::NRadEngine::STcpPeer Peer(unsigned int) const = 0;
    virtual ::NRadEngine::STcpPeer Peer(const ::NRadEngine::CSysNet::SAddress &) const = 0;
    virtual void FreePeer(::NRadEngine::STcpPeer) = 0;
    virtual void Disconnect(::NRadEngine::STcpPeer) = 0;
    virtual void DisconnectAll() = 0;
    virtual ::NRadEngine::STcpPeer CreatePeer(const ::NRadEngine::CUriContainer &) = 0;
    virtual void DestroyPeer(::NRadEngine::STcpPeer) = 0;
    virtual void Send(::NRadEngine::STcpPeer, ::NRadEngine::CSymbol64, const void *, unsigned __int64, const void *, unsigned __int64) = 0;
    virtual void Update() = 0;
    unsigned short Listen(::NRadEngine::CSymbol64, const ::NRadEngine::CDelegateProxy<void,::NRadEngine::STcpPeer,void const*,unsigned __int64> &, unsigned int);
    virtual unsigned int Handle(::NRadEngine::CSymbol64, ::NRadEngine::STcpPeer, const void *, unsigned __int64);
    void Raise(::NRadEngine::CSymbol64, ::NRadEngine::STcpPeer, const void *, unsigned __int64);
    void CleanupListeners();
    void Unlisten(unsigned short);
    void UnlistenAll(const void *);
    void AttemptReconnection(unsigned __int64);
    void OnConnectFailed(unsigned __int64);
    void RaiseIfRequired(unsigned __int64);
    void ConnectCB(const ::NRadEngine::STcpMsg<::NRadEngine::STcpPeerConnectEvent> &);
    void ConnectFailedCB(const ::NRadEngine::STcpMsg<::NRadEngine::STcpPeerConnectFailedEvent> &);
    void DisconnectCB(const ::NRadEngine::STcpMsg<::NRadEngine::STcpPeerDisconnectEvent> &);
    virtual ::NRadEngine::STcpPeerStats * Stats(::NRadEngine::STcpPeer) = 0;
    virtual const ::NRadEngine::STcpPeerStats * Stats(::NRadEngine::STcpPeer) const = 0;
    void StatsRecordSent(::NRadEngine::STcpPeer, unsigned __int64, unsigned __int64);
    void StatsRecordRecv(::NRadEngine::STcpPeer, unsigned __int64, unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::STcpBroadcasterData) == 744, "sizeof NRadEngine::STcpBroadcasterData");
static_assert(offsetof(::NRadEngine::STcpBroadcasterData, addr) == 16, "offsetof NRadEngine::STcpBroadcasterData::addr");
static_assert(offsetof(::NRadEngine::STcpBroadcasterData, displayname) == 144, "offsetof NRadEngine::STcpBroadcasterData::displayname");
static_assert(offsetof(::NRadEngine::STcpBroadcasterData, connections) == 168, "offsetof NRadEngine::STcpBroadcasterData::connections");
static_assert(offsetof(::NRadEngine::STcpBroadcasterData, peersconnectionid) == 296, "offsetof NRadEngine::STcpBroadcasterData::peersconnectionid");
static_assert(offsetof(::NRadEngine::STcpBroadcasterData, listeners) == 392, "offsetof NRadEngine::STcpBroadcasterData::listeners");
static_assert(offsetof(::NRadEngine::STcpBroadcasterData, listenidx) == 512, "offsetof NRadEngine::STcpBroadcasterData::listenidx");
static_assert(offsetof(::NRadEngine::STcpBroadcasterData, pad) == 644, "offsetof NRadEngine::STcpBroadcasterData::pad");
static_assert(offsetof(::NRadEngine::STcpBroadcasterData, stats) == 648, "offsetof NRadEngine::STcpBroadcasterData::stats");
static_assert(offsetof(::NRadEngine::STcpBroadcasterData, allpeerstats) == 696, "offsetof NRadEngine::STcpBroadcasterData::allpeerstats");
struct NRadEngine::STcpBroadcasterData::SConnection {
public:
    ::NRadEngine::CUriContainer uri;
    ::NRadEngine::STcpPeer peer;
    unsigned __int64 nattempts;
    unsigned __int64 nattemptsbeforerequired;
    float timetillretry;
    float retryinterval;
    ::NRadEngine::ETcpBroadcastConnectionMode mode;
    ::NRadEngine::SPad<2> pad;
    unsigned int lost : 1;
    unsigned int required : 1;
    unsigned int raised : 1;
    unsigned int unused : 29;
    ::NRadEngine::CReentrantMutex lock;
    SConnection();
};
static_assert(sizeof(::NRadEngine::STcpBroadcasterData::SConnection) == 344, "sizeof NRadEngine::STcpBroadcasterData::SConnection");
static_assert(offsetof(::NRadEngine::STcpBroadcasterData::SConnection, uri) == 0, "offsetof NRadEngine::STcpBroadcasterData::SConnection::uri");
static_assert(offsetof(::NRadEngine::STcpBroadcasterData::SConnection, peer) == 288, "offsetof NRadEngine::STcpBroadcasterData::SConnection::peer");
static_assert(offsetof(::NRadEngine::STcpBroadcasterData::SConnection, nattempts) == 296, "offsetof NRadEngine::STcpBroadcasterData::SConnection::nattempts");
static_assert(offsetof(::NRadEngine::STcpBroadcasterData::SConnection, nattemptsbeforerequired) == 304, "offsetof NRadEngine::STcpBroadcasterData::SConnection::nattemptsbeforerequired");
static_assert(offsetof(::NRadEngine::STcpBroadcasterData::SConnection, timetillretry) == 312, "offsetof NRadEngine::STcpBroadcasterData::SConnection::timetillretry");
static_assert(offsetof(::NRadEngine::STcpBroadcasterData::SConnection, retryinterval) == 316, "offsetof NRadEngine::STcpBroadcasterData::SConnection::retryinterval");
static_assert(offsetof(::NRadEngine::STcpBroadcasterData::SConnection, mode) == 320, "offsetof NRadEngine::STcpBroadcasterData::SConnection::mode");
static_assert(offsetof(::NRadEngine::STcpBroadcasterData::SConnection, pad) == 322, "offsetof NRadEngine::STcpBroadcasterData::SConnection::pad");
static_assert(offsetof(::NRadEngine::STcpBroadcasterData::SConnection, lock) == 328, "offsetof NRadEngine::STcpBroadcasterData::SConnection::lock");
#include "engine/libs/crypt/crypt.h"

#include "engine/libs/broadcast/tcpbroadcasterevents.h"
#include "engine/libs/threading/clocker.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/broadcast/ctcpbroadcaster_client.h"

#include "engine/libs/broadcast/ctcpbroadcaster_server_win.h"

namespace NRadEngine {
inline CSymbol64 STcpConnectionRequireEvent::TypeId() { return RAD_SYM("STcpConnectionRequireEvent"); }
}

namespace NRadEngine {
inline CSymbol64 STcpConnectionUnrequireEvent::TypeId() { return RAD_SYM("STcpConnectionUnrequireEvent"); }
}

namespace NRadEngine {
STcpPeer::STcpPeer() { *this = kInvalidPeer; }
STcpPeer::STcpPeer(unsigned int i, unsigned int g) : idx(i), gen(g) {}
STcpPeer::STcpPeer(unsigned __int64 key) : idx((unsigned int)key), gen((unsigned int)(key >> 32)) {}
STcpPeer::operator unsigned __int64() const { return ((unsigned __int64)gen << 32) | idx; }
}

namespace NRadEngine {
STcpBroadcastListener::STcpBroadcastListener() : next(0xffff), pad(0), removing(0), unused(0), type(kEmptySymbol), px(nullptr) {}
}

namespace NRadEngine {
STcpBroadcasterData::SConnection::SConnection() : peer(STcpPeer::kInvalidPeer), nattempts(0), nattemptsbeforerequired(0), timetillretry(INFINITY), retryinterval(0.0f),
    mode((ETcpBroadcastConnectionMode)0) {
    lost = 0;
    required = 0;
    raised = 0;
    unused = 0;
}
}

namespace NRadEngine {
STcpBroadcasterData::STcpBroadcasterData(CTcpBroadcaster &o)
    : owner(o), addr(CSysNet::SAddress::eInvalid), displayname("[UNINITIALIZED]"),
      connections(CMemParmsT<unsigned __int64>(0, 256, CMemoryContext::CurrentPtr())), peersconnectionid(kEmptySymbol), listeners(32, 0),
      listenidx(CMemParmsT<unsigned __int64>(0, 256, CMemoryContext::CurrentPtr())), statsenabled(0), unused(0), stats(), allpeerstats()
{
    addr = CSysNet::LocalHost(0);
    displayname = CSysNet::HostNamePort(addr);
}
}

namespace NRadEngine {
STcpBroadcasterData::~STcpBroadcasterData()
{
    CleanupListeners();
    RAD_ASSERT(listeners.Used() == 0);
}
}

namespace NRadEngine {
unsigned short STcpBroadcasterData::Listen(CSymbol64 type, const CDelegateProxy<void, STcpPeer, const void *, unsigned __int64> &px, unsigned int prepend)
{
    unsigned short idx = uint16_(listeners.Add());
    STcpBroadcastListener &listener = listeners.Get(idx);
    listener.type = type;
    listener.px = px;
    unsigned short *next = listenidx.Resolve(type);
    if (next) {
        if (!prepend) {
            while (*next != 0xffff)
                next = &listeners.Get(*next).next;
        } else {
            listener.next = *next;
        }
        *next = idx;
    } else {
        listenidx.FindOrCreate(listener.type) = idx;
    }
    return idx;
}
}

namespace NRadEngine {
unsigned int STcpBroadcasterData::Handle(CSymbol64 type, STcpPeer peer, const void *msg, unsigned __int64 size)
{
    if (type == RAD_SYM("keepalive")) {
        return 1;
    } else if (type == STcpConnectionRequireEvent::TypeId()) {
        for (unsigned __int64 idx = connections.Next((unsigned __int64)-1); idx != (unsigned __int64)-1; idx = connections.Next(idx)) {
            SConnection &connection = connections.ItemAtIndex(idx);
            if (connection.peer == peer)
                connection.required = 1;
        }
        return 1;
    } else if (type == STcpConnectionUnrequireEvent::TypeId()) {
        for (unsigned __int64 idx = connections.Next((unsigned __int64)-1); idx != (unsigned __int64)-1; idx = connections.Next(idx)) {
            SConnection &connection = connections.ItemAtIndex(idx);
            if (connection.peer == peer)
                connection.required = 0;
        }
        return 1;
    }
    return 0;
}
}

namespace NRadEngine {
void STcpBroadcasterData::Raise(CSymbol64 type, STcpPeer peer, const void *msg, unsigned __int64 size)
{
    unsigned short *next = listenidx.Resolve(type);
    if (next) {
        while (*next != 0xffff) {
            STcpBroadcastListener &listener = listeners.Get(*next);
            if (!listener.removing)
                listener.px(peer, msg, size);
            next = &listener.next;
        }
    }
}
}

namespace NRadEngine {
void STcpBroadcasterData::CleanupListeners()
{
    unsigned int idx = listeners.Iterate((unsigned int)-1);
    while (idx != (unsigned int)-1) {
        unsigned int nextidx = listeners.Iterate(idx);
        STcpBroadcastListener &listener = listeners.Get(idx);
        if (listener.removing) {
            unsigned short *next = listenidx.Resolve(listener.type);
            if (next) {
                while (*next != idx)
                    next = &listeners.Get(*next).next;
                *next = listener.next;
            }
            listeners.Remove(idx);
        }
        idx = nextidx;
    }
}
}

namespace NRadEngine {
void STcpBroadcasterData::Unlisten(unsigned short handle) { listeners.Get(handle).removing = 1; }
}

namespace NRadEngine {
void STcpBroadcasterData::UnlistenAll(const void *inst) {
    for (unsigned int idx = listeners.Iterate((unsigned int)-1); idx != (unsigned int)-1; idx = listeners.Iterate(idx)) {
        STcpBroadcastListener &listener = listeners.Get(idx);
        if (listener.px.Instance() == inst || (!inst && listener.px.Instance() != this))
            listener.removing = 1;
    }
}
}

namespace NRadEngine {
void STcpBroadcasterData::AttemptReconnection(unsigned __int64 idx)
{
    CSymbol64 cid(connections.KeyAtIndex(idx));
    SConnection &connection = connections.ItemAtIndex(idx);
    RAD_ASSERT(connection.peer == STcpPeer::kInvalidPeer);
    connection.peer = owner.Connect(connection.uri);
    if (connection.peer == STcpPeer::kInvalidPeer) {
        OnConnectFailed(idx);
    } else {
        connection.timetillretry = INFINITY;
        peersconnectionid.Get(connection.peer.idx) = cid;
    }
}
}

namespace NRadEngine {
void STcpBroadcasterData::OnConnectFailed(unsigned __int64 idx)
{
    SConnection &connection = connections.ItemAtIndex(idx);
    ++connection.nattempts;
    RaiseIfRequired(idx);
    if (connection.mode == eContinuous)
        connection.timetillretry = connection.retryinterval;
}
}

namespace NRadEngine {
void STcpBroadcasterData::RaiseIfRequired(unsigned __int64 idx)
{
    CSymbol64 cid(connections.KeyAtIndex(idx));
    SConnection &connection = connections.ItemAtIndex(idx);
    unsigned int raise = 0;
    if (connection.mode == eContinuous)
        raise = connection.required || connection.nattempts >= connection.nattemptsbeforerequired;
    else if (connection.mode == eLazy)
        raise = connection.required;
    if (raise && !connection.raised) {
        if (connection.lost) {
            STcpConnectionLostEvent evt;
            evt.cid = cid;
            Raise(STcpConnectionLostEvent::TypeId(), STcpPeer::kSelf, &evt, sizeof(evt));
        } else {
            STcpConnectionFailedEvent evt;
            evt.cid = cid;
            Raise(STcpConnectionFailedEvent::TypeId(), STcpPeer::kSelf, &evt, sizeof(evt));
        }
        connection.raised = 1;
    }
}
}

namespace NRadEngine {
void STcpBroadcasterData::ConnectCB(const STcpMsg<STcpPeerConnectEvent> &msg)
{
    CSymbol64 cid = peersconnectionid.Get(msg.sender.idx);
    if (cid == kEmptySymbol)
        return;
    SConnection &connection = connections.ItemAtIndex(connections.Find(cid));
    CLockerT<CReentrantMutex> _(connection.lock, IsServer());
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s connection to %s %s", "CTcpBroadcaster:", connection.uri.Recomposite().Ascii(), connection.lost ? "restored" : "established"); } while (0);
    if (!connection.lost) {
        STcpConnectionEstablishedEvent evt;
        evt.cid = cid;
        Raise(STcpConnectionEstablishedEvent::TypeId(), STcpPeer::kSelf, &evt, sizeof(evt));
    } else if (connection.raised) {
        STcpConnectionRestoredEvent evt;
        evt.cid = cid;
        Raise(STcpConnectionRestoredEvent::TypeId(), STcpPeer::kSelf, &evt, sizeof(evt));
    }
    connection.raised = 0;
    connection.lost = 0;
    connection.nattempts = 0;
}
}
namespace NRadEngine {
void STcpBroadcasterData::ConnectFailedCB(const STcpMsg<STcpPeerConnectFailedEvent> &rec)
{
    CSymbol64 cid = peersconnectionid.Get(rec.sender.idx);
    if (cid == kEmptySymbol)
        return;
    unsigned __int64 cidx = connections.Find(cid);
    SConnection &connection = connections.ItemAtIndex(cidx);
    CLockerT<CReentrantMutex> _(connection.lock, IsServer());
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s connection to %s failed", "CTcpBroadcaster:", connection.uri.Recomposite().Ascii()); } while (0);
    OnConnectFailed(cidx);
    connection.peer = STcpPeer::kInvalidPeer;
}
}

namespace NRadEngine {
void STcpBroadcasterData::DisconnectCB(const STcpMsg<STcpPeerDisconnectEvent> &msg)
{
    CSymbol64 cid = peersconnectionid.Get(msg.sender.idx);
    if (cid == kEmptySymbol)
        return;
    const unsigned __int64 cidx = connections.Find(cid);
    SConnection &connection = connections.ItemAtIndex(cidx);
    CLockerT<CReentrantMutex> _(connection.lock, IsServer());
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s connection to %s lost", "CTcpBroadcaster:", connection.uri.Recomposite().Ascii()); } while (0);
    connection.peer = STcpPeer::kInvalidPeer;
    connection.lost = 1;
    connection.nattempts = 0;
    RAD_ASSERT(connection.raised == false);
    RaiseIfRequired(cidx);
    RAD_ASSERT(connection.timetillretry == INFINITY);
    if (connection.mode == eContinuous)
        connection.timetillretry = 0.0f;
}
}

namespace NRadEngine {
void STcpBroadcasterData::StatsRecordSent(STcpPeer peer, unsigned __int64 msgsize, unsigned __int64 totalsize) {
    STcpPeerStats *peerstats = Stats(peer);
    if (!peerstats)
        return;
    ++peerstats->sent.totalmsg;
    peerstats->sent.msgtotalbytes += msgsize;
    peerstats->sent.totalbytes += totalsize;
    if (peer != STcpPeer::kAllPeers && peer != STcpPeer::kSelf)
        StatsRecordSent(STcpPeer::kAllPeers, msgsize, totalsize);
}

void STcpBroadcasterData::StatsRecordRecv(STcpPeer peer, unsigned __int64 msgsize, unsigned __int64 totalsize) {
    STcpPeerStats *peerstats = Stats(peer);
    if (!peerstats)
        return;
    ++peerstats->recv.totalmsg;
    peerstats->recv.msgtotalbytes += msgsize;
    peerstats->recv.totalbytes += totalsize;
    if (peer != STcpPeer::kAllPeers && peer != STcpPeer::kSelf)
        StatsRecordRecv(STcpPeer::kAllPeers, msgsize, totalsize);
}
}

namespace NRadEngine {
void CTcpBroadcaster::Send(CSymbol64 cid, CSymbol64 msgtype, const void *item, unsigned __int64 itemsize, const void *buf, unsigned __int64 bufsize, unsigned int require) {
    data->Send(require ? RequireConnection(cid) : ConnectionPeer(cid), msgtype, item, itemsize, buf, bufsize);
}
}

namespace NRadEngine {
unsigned short CTcpBroadcaster::Listen(CSymbol64 type, const CDelegateProxy<void, STcpPeer, const void *, unsigned __int64> &px, unsigned int prepend) { return data->Listen(type, px, prepend); }
}

NRadEngine::CTcpBroadcaster::CTcpBroadcaster() : data(nullptr) {}

namespace NRadEngine {
CTcpBroadcaster::~CTcpBroadcaster()
{
    Shutdown();
}
}

namespace NRadEngine {
unsigned int CTcpBroadcaster::Initialized() const
{
    return data != 0;
}
}

namespace NRadEngine {
void CTcpBroadcaster::InitializeClient()
{
    Shutdown();
    data = RAD_NEW(SClientData)(*this);
    data->AddPeerBuffer(data->peersconnectionid);
}
}

#ifndef LEQ_ANDROID  // the server half, see ctcpbroadcaster_server_win.h
namespace NRadEngine {
int CTcpBroadcaster::InitializeServer(const CSet<CUriContainer, CTable> &listeners, const STcpServerSettings &settings)
{
    Shutdown();
    SServerData *server = RAD_NEW(SServerData)(*this);
    data = server;
    data->AddPeerBuffer(data->peersconnectionid);
    return server->Initialize(listeners, settings);
}
}
#endif

namespace NRadEngine {
void CTcpBroadcaster::Shutdown()
{
    if (!data)
        return;
    data->Shutdown();
    UnlistenAll(data);
    RAD_DELETE(data);
    data = 0;
}
}

namespace NRadEngine {
STcpPeer CTcpBroadcaster::Connect(const CUriContainer &uri)
{
    CSysNet::SAddress addr = CSysTcpIp::Lookup(uri.Host().Ascii(), uri.Port());
    if (addr == CSysNet::SAddress(CSysNet::SAddress::eInvalid))
        return STcpPeer::kInvalidPeer;
    STcpPeer peer = data->Peer(addr);
    if (peer != STcpPeer::kInvalidPeer && !data->Disconnecting(peer))
        return peer;
    peer = data->CreatePeer(uri);
    if (peer == STcpPeer::kInvalidPeer)
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "%s Peer creation failed for host %s", "CTcpBroadcaster:", CSysNet::HostNamePort(addr).Ascii()); } while (0);
    return peer;
}
}

namespace NRadEngine {
void CTcpBroadcaster::BeginConnection(CSymbol64 id, ETcpBroadcastConnectionMode mode, CUriContainer &uri, const STcpConnectionSettings &settings)
{
    if (!data->connections.LiveCount()) {
        Listen(data, &STcpBroadcasterData::ConnectCB, 1);
        Listen(data, &STcpBroadcasterData::ConnectFailedCB, 1);
        Listen(data, &STcpBroadcasterData::DisconnectCB, 1);
    } else if (const STcpBroadcasterData::SConnection *connection = data->connections.Resolve(id)) {
        const STcpPeer peer = connection->peer;
        data->connections.Destroy(id);
        data->Disconnect(peer);
    }
    if (!uri.HasScheme()) {
        if (settings.schemedefault == SUriScheme::eUndefined) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "%s uri %s contains no scheme and no default scheme is configured", "CTcpBroadcaster:", uri.Recomposite().Ascii()); } while (0);
            return;
        }
        uri.SetScheme(settings.schemedefault);
    }
    if (!uri.HasPort())
        uri.SetPort(settings.portdefaults[uri.Scheme()]);
    STcpBroadcasterData::SConnection &connection = data->connections.FindOrCreate(id);
    connection.uri = uri;
    connection.mode = mode;
    connection.nattemptsbeforerequired = settings.nattemptsbeforerequired;
    connection.retryinterval = settings.retryinterval;
    if (mode != eLazy) {
        connection.peer = Connect(uri);
        if (connection.peer == STcpPeer::kInvalidPeer)
            data->OnConnectFailed(data->connections.Find(id));
        else
            data->peersconnectionid.Get(connection.peer.idx) = id;
    }
}
}

namespace NRadEngine {
void CTcpBroadcaster::EndConnection(CSymbol64 id)
{
    if (STcpBroadcasterData::SConnection *connection = data->connections.Resolve(id)) {
        const STcpPeer peer = connection->peer;
        data->connections.Destroy(id);
        data->Disconnect(peer);
        if (!data->connections.LiveCount())
            UnlistenAll(data);
    }
}
}

namespace NRadEngine {
STcpPeer CTcpBroadcaster::RequireConnection(CSymbol64 id)
{
    const unsigned __int64 idx = data->connections.Find(id);
    if (idx != (unsigned __int64)-1) {
        STcpBroadcasterData::SConnection &connection = data->connections.ItemAtIndex(idx);
        CLockerT<CReentrantMutex> _(connection.lock, data->IsServer());
        connection.required = 1;
        if (!data->Connected(connection.peer) && connection.peer == STcpPeer::kInvalidPeer)
            data->AttemptReconnection(idx);
        return connection.peer;
    }
    return STcpPeer::kInvalidPeer;
}
}

namespace NRadEngine {
void CTcpBroadcaster::UnrequireConnection(CSymbol64 id)
{
    const unsigned __int64 idx = data->connections.Find(id);
    if (idx != (unsigned __int64)-1) {
        STcpBroadcasterData::SConnection &connection = data->connections.ItemAtIndex(idx);
        CLockerT<CReentrantMutex> _(connection.lock, data->IsServer());
        connection.required = 0;
    }
}
}

namespace NRadEngine {
void CTcpBroadcaster::Disconnect(STcpPeer peer) {
    if (peer == STcpPeer::kInvalidPeer || peer == STcpPeer::kSelf)
        return;
    if (peer == STcpPeer::kAllPeers)
        data->DisconnectAll();
    else
        data->Disconnect(peer);
}
}

namespace NRadEngine {
void CTcpBroadcaster::Update(float dt)
{
    for (unsigned __int64 cidx = data->connections.Next((unsigned __int64)-1); cidx != (unsigned __int64)-1; cidx = data->connections.Next(cidx)) {
        STcpBroadcasterData::SConnection &connection = data->connections.ItemAtIndex(cidx);
        CLockerT<CReentrantMutex> _(connection.lock, data->IsServer());
        connection.timetillretry -= dt;
        if (connection.timetillretry <= 0.0f)
            data->AttemptReconnection(cidx);
    }
    data->Update();
}
}

namespace NRadEngine {
unsigned int CTcpBroadcaster::HasConnection(CSymbol64 id) const {
    return data->connections.Exists(static_cast<__int64>(id));
}
}

namespace NRadEngine {
STcpPeer CTcpBroadcaster::ConnectionPeer(CSymbol64 id) const
{
    STcpBroadcasterData::SConnection *connection = data->connections.Resolve(id);
    if (connection) {
        CLockerT<CReentrantMutex> _(connection->lock, data->IsServer());
        return connection->peer;
    }
    return STcpPeer::kInvalidPeer;
}
}

namespace NRadEngine {
unsigned int CTcpBroadcaster::ConnectionAlive(CSymbol64 cid) const
{
    return Connected(ConnectionPeer(cid));
}
}

namespace NRadEngine {
unsigned int CTcpBroadcaster::Connected(STcpPeer peer) const
{
    if (peer == STcpPeer::kInvalidPeer)
        return 0;
    if (peer == STcpPeer::kAllPeers || peer == STcpPeer::kSelf)
        return 1;
    return data->Connected(peer);
}
}

namespace NRadEngine {
void CTcpBroadcaster::Unlisten(unsigned short handle) { data->Unlisten(handle); }
}

namespace NRadEngine {
void CTcpBroadcaster::UnlistenAll(const void *inst) { data->UnlistenAll(inst); }
}

namespace NRadEngine {
const STcpPeer STcpPeer::kSelf((unsigned int)-3, 0);
const STcpPeer STcpPeer::kAllPeers((unsigned int)-2, 0);
const STcpPeer STcpPeer::kInvalidPeer((unsigned int)-1, 0);
}

#ifndef LEQ_ANDROID  // only for the order of the PC exe
namespace NRadEngine {
#pragma inline_depth(0)
void StandIn_ctcpbroadcaster(CWebSocketCodec &codec, const CArrayView<unsigned char, 0> &view, const CUriContainer &uri, unsigned short &port) { codec.DecodeExternal(view); port = uri.Port(); }
#pragma inline_depth()
}
namespace NRadEngine {
template int CDelegate<int, const CArrayView<unsigned char, 0> &>::ProxyFn<CWebSocketCodec>(void *, const void *, const CArrayView<unsigned char, 0> &);
}
#endif

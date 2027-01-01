#include "engine/libs/broadcast/cpacketencoder.h"
#include "engine/libs/broadcast/cmessageencoder.h"
#include "engine/libs/broadcast/cbroadcaster.h"
#include "engine/libs/broadcast/cbroadcaster_internal.h"
#include "engine/libs/broadcast/sbroadcastpeer.h"
#include "engine/libs/containers/cdelegate.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/chashtable.h"
#include "engine/libs/containers/cpriorityq.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/multicore/ctaskkernel.h"
#include "engine/libs/os/network/csysnet.h"
#include "engine/libs/profile/ctimer.h"
#include <stddef.h>
namespace NRadEngine { struct SMsgNameLookup; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { class CBroadcaster; }
namespace NRadEngine { namespace  { struct SPendingPing; }}
namespace NRadEngine { namespace  { struct SIntroduction; }}
namespace NRadEngine { namespace  { struct SBroadcastListener; }}
namespace NRadEngine { namespace  { struct SBroadcasterBatchEvent; }}
namespace NRadEngine { class CMessageEncoder; }
namespace NRadEngine { class CMessageDecoder; }
namespace NRadEngine { template <class T0> struct SMsg; }
namespace NRadEngine { struct SBroadcasterMsgEncodingSupportEvent_1; }
namespace NRadEngine { struct SBroadcasterMsgEncodingSupportEvent_0; }
namespace NRadEngine { struct SBroadcasterMsgEncodingFailEvent; }
namespace NRadEngine { struct SBroadcasterRequestEncodingResetEvent; }
namespace NRadEngine { struct SBroadcasterResetEncodingEvent; }
namespace NRadEngine { struct SBroadcasterPingUpdate; }
namespace NRadEngine { struct SBroadcasterConnectEvent; }
namespace NRadEngine { struct SBroadcasterDisconnectEvent; }
namespace NRadEngine { struct SBroadcasterIntroduceReqEvent; }
namespace NRadEngine { struct SBroadcasterIntroduceAckEvent; }
namespace NRadEngine { struct SBroadcasterIntroduceFailEvent; }
namespace NRadEngine { struct SBroadcasterIntroduceFinEvent; }
namespace NRadEngine { struct SBroadcastPeer; }
namespace NRadEngine { namespace  { struct SPacketHeader; }}
namespace NRadEngine { struct SPeer; }
namespace NRadEngine { struct SBroadcasterStats; }
namespace NRadEngine { class CMsgHistory; }
namespace NRadEngine { struct SBroadcasterData; }
namespace NRadEngine {
struct SMsgNameLookup {
public:
    ::NRadEngine::CSymbol64 id;
    const char * name;
    unsigned __int64 reliable;
    static __int64 Compare(::NRadEngine::SMsgNameLookup, ::NRadEngine::CSymbol64);
};
}
static_assert(sizeof(::NRadEngine::SMsgNameLookup) == 24, "sizeof NRadEngine::SMsgNameLookup");
static_assert(offsetof(::NRadEngine::SMsgNameLookup, id) == 0, "offsetof NRadEngine::SMsgNameLookup::id");
static_assert(offsetof(::NRadEngine::SMsgNameLookup, name) == 8, "offsetof NRadEngine::SMsgNameLookup::name");
static_assert(offsetof(::NRadEngine::SMsgNameLookup, reliable) == 16, "offsetof NRadEngine::SMsgNameLookup::reliable");
namespace NRadEngine {
struct SBroadcasterData {
public:
    struct SDefragmentTask;
    ::NRadEngine::CAllocator * alloc;
    ::NRadEngine::CBroadcaster * owner;
    ::NRadEngine::CBroadcastPort bcastport;
    ::NRadEngine::CDelegate<void,char const*> logcb;
    ::NRadEngine::CFlagsT<unsigned int,1> selftype;
    ::NRadEngine::CFlagsT<unsigned int,1> dummytype;
    ::NRadEngine::CTimer timer;
    ::NRadEngine::CSysNet::SAddress addr;
    ::NRadEngine::CFixedStringT<128> displayname;
    ::NRadEngine::CFixedStringT<128> name;
    ::NRadEngine::CFlagsT<unsigned __int64,1> config;
    unsigned __int64 relihistsend;
    unsigned __int64 relihistrecv;
    unsigned __int64 mailhistsend;
    unsigned __int64 mailhistrecv;
    unsigned int frame : 10;
    unsigned int statsenabled : 1;
    unsigned int infologgingenabled : 1;
    unsigned int reliableloggingenabled : 1;
    unsigned int mailboxloggingenabled : 1;
    unsigned int suspendevents : 1;
    unsigned int ineventdispatch : 1;
    unsigned int decodeframe : 10;
    unsigned int unused : 6;
    unsigned int batchcount;
    float sendintv;
    float recvintv;
    float pingspring;
    float packetloss;
    ::NRadEngine::SPeer decodepeer;
    unsigned __int64 nextpeer;
    unsigned __int64 lastsendtime;
    unsigned __int64 lastrcvdtime;
    unsigned __int64 sendelapsed;
    unsigned __int64 timeout;
    unsigned __int64 decodefailtimeout;
    unsigned __int64 connecttimeout;
    unsigned __int64 disconnecttimeout;
    unsigned __int64 perfbroadcast;
    unsigned __int64 perflisten;
    unsigned __int64 perfsend;
    unsigned __int64 perfreceive;
    unsigned __int64 perfencode;
    unsigned __int64 perfdecode;
    unsigned __int64 bwdelta;
    ::NRadEngine::CTimer bwtimer;
    ::NRadEngine::CHashTable<::NRadEngine::SBroadcastPeer,unsigned __int64,&::NRadEngine::CastHashKey<unsigned __int64> > peers;
    ::NRadEngine::CTable<::NRadEngine::SPendingPing> rawpings;
    unsigned __int64 nextpingid;
    ::NRadEngine::CTable<::NRadEngine::SIntroduction> introductions;
    ::NRadEngine::CHashTable<unsigned short,unsigned __int64,&::NRadEngine::CastHashKey<unsigned __int64> > listenidx;
    ::NRadEngine::CTable<::NRadEngine::SBroadcastListener> listeners;
    ::NRadEngine::CTable<char> batchdata;
    ::NRadEngine::CTable<char> pendingdata;
    ::NRadEngine::CHashTable<unsigned int,unsigned __int64,&::NRadEngine::CastHashKey<unsigned __int64> > selfmailboxes;
    ::NRadEngine::CPriorityQ<::NRadEngine::SBroadcastHeapItem,::NRadEngine::SBroadcastHeapItem> selfmsgpri;
    ::NRadEngine::CTable<::NRadEngine::CMessageEncoder *> dstrenc;
    ::NRadEngine::CTable<::NRadEngine::CMessageDecoder *> dstrdec;
    ::NRadEngine::SBroadcasterStats selfstats;
    ::NRadEngine::SBroadcasterStats allpeerstats;
    ::NRadEngine::SBroadcasterStats totalstats;
    SBroadcasterData();
    ~SBroadcasterData();
    void Log(const char *);
    void OnMessageEncodingSupport(const ::NRadEngine::SMsg<::NRadEngine::SBroadcasterMsgEncodingSupportEvent_1> &);
    void OnMessageEncodingSupportPrev(const ::NRadEngine::SMsg<::NRadEngine::SBroadcasterMsgEncodingSupportEvent_0> &);
    void OnEncodingFail(const ::NRadEngine::SMsg<::NRadEngine::SBroadcasterMsgEncodingFailEvent> &);
    void OnEncodingResetRequest(const ::NRadEngine::SMsg<::NRadEngine::SBroadcasterRequestEncodingResetEvent> &);
    void OnEncodingReset(const ::NRadEngine::SMsg<::NRadEngine::SBroadcasterResetEncodingEvent> &);
    void OnPing(const ::NRadEngine::SMsg<::NRadEngine::SBroadcasterPingUpdate> &);
    void OnConnect(const ::NRadEngine::SMsg<::NRadEngine::SBroadcasterConnectEvent> &);
    void OnDisconnect(const ::NRadEngine::SMsg<::NRadEngine::SBroadcasterDisconnectEvent> &);
    void OnIntroduceReq(const ::NRadEngine::SMsg<::NRadEngine::SBroadcasterIntroduceReqEvent> &);
    void OnIntroduceAck(const ::NRadEngine::SMsg<::NRadEngine::SBroadcasterIntroduceAckEvent> &);
    void OnIntroduceFail(const ::NRadEngine::SMsg<::NRadEngine::SBroadcasterIntroduceFailEvent> &);
    void OnIntroduceFin(const ::NRadEngine::SMsg<::NRadEngine::SBroadcasterIntroduceFinEvent> &);
    void OnBatch(const ::NRadEngine::SMsg<::NRadEngine::SBroadcasterBatchEvent> &);
    void AddInternalListeners();
    void Acknowledge(unsigned int, ::NRadEngine::SBroadcastPeer &, unsigned int);
    void FillAcknowledgments(::NRadEngine::SBroadcastPeer &, ::NRadEngine::SPacketHeader &);
    ::NRadEngine::SPeer CreatePeer(const ::NRadEngine::CSysNet::SAddress &);
    void Prioritize();
    void ConsumeAcknowledgedReliable(::NRadEngine::SBroadcastPeer &);
    unsigned short EncodeReliable(::NRadEngine::SBroadcastPeer &, unsigned int &, unsigned int &, unsigned __int64 &);
    void PackReliable(::NRadEngine::SBroadcastPeer &);
    unsigned int FinalizeAndSend(::NRadEngine::SBroadcastPeer &, const char *, unsigned __int64);
    unsigned int SendReliable(::NRadEngine::SBroadcastPeer &);
    unsigned short EncodeMailboxes(::NRadEngine::SBroadcastPeer &, unsigned __int64 &);
    unsigned int SendMailboxes(::NRadEngine::SBroadcastPeer &);
    void Send();
    void DefragmentOutgoing();
    void ReceivePending(::NRadEngine::SBroadcastPeer &, unsigned int);
    void PrepareDecodePacket(::NRadEngine::SBroadcastPeer &, char *, unsigned __int64);
    unsigned int Decode(::NRadEngine::SBroadcastPeer &, char *, unsigned __int64);
    void SavePacket(::NRadEngine::SBroadcastPeer &, char *, unsigned __int64);
    void ReceiveFragment(::NRadEngine::SBroadcastPeer &, char *, unsigned __int64);
    unsigned int ReceiveFromPeer(::NRadEngine::SBroadcastPeer &, char *, unsigned __int64);
    void InvokeListeners(::NRadEngine::CSymbol64, unsigned __int64, ::NRadEngine::SPeer, const void *, unsigned __int64);
    void CleanupListeners();
    void DispatchSelfEvents();
    void DispatchEvents(::NRadEngine::SBroadcastPeer &);
    void DispatchEvents();
    void DefragmentEvents(::NRadEngine::SBroadcastPeer &);
    void DefragmentIncoming(::NRadEngine::SBroadcastPeer &);
    unsigned int ValidatePacket(const ::NRadEngine::SPacketHeader *, unsigned __int64);
    void Receive();
    void DestroyPeer(::NRadEngine::SBroadcastPeer &);
    void DestroyPeer(unsigned __int64);
    void DestroyExpiredStreams();
    void CleanupPings();
    void CleanupPeers();
    const ::NRadEngine::SBroadcasterStats * ResolveStats(::NRadEngine::SPeer) const;
    ::NRadEngine::SBroadcasterStats * ResolveStats(::NRadEngine::SPeer);
    void StatsRecordEnqueue(::NRadEngine::SPeer, unsigned __int64, unsigned __int64);
    void StatsRecordSent(::NRadEngine::SPeer, unsigned int, unsigned __int64, unsigned __int64, unsigned __int64);
    void StatsRecordReceivedPacket(::NRadEngine::SPeer, unsigned int, unsigned __int64);
    void StatsRecordReceivedHeader(::NRadEngine::SPeer, unsigned int, unsigned __int64);
    void StatsRecordReceived(::NRadEngine::SPeer, unsigned __int64, unsigned __int64);
    void StatsRecordDecodeFailure(::NRadEngine::SPeer);
};
}
static_assert(sizeof(::NRadEngine::SBroadcasterData) == 2600, "sizeof NRadEngine::SBroadcasterData");
static_assert(offsetof(::NRadEngine::SBroadcasterData, alloc) == 0, "offsetof NRadEngine::SBroadcasterData::alloc");
static_assert(offsetof(::NRadEngine::SBroadcasterData, owner) == 8, "offsetof NRadEngine::SBroadcasterData::owner");
static_assert(offsetof(::NRadEngine::SBroadcasterData, bcastport) == 16, "offsetof NRadEngine::SBroadcasterData::bcastport");
static_assert(offsetof(::NRadEngine::SBroadcasterData, logcb) == 192, "offsetof NRadEngine::SBroadcasterData::logcb");
static_assert(offsetof(::NRadEngine::SBroadcasterData, selftype) == 224, "offsetof NRadEngine::SBroadcasterData::selftype");
static_assert(offsetof(::NRadEngine::SBroadcasterData, dummytype) == 228, "offsetof NRadEngine::SBroadcasterData::dummytype");
static_assert(offsetof(::NRadEngine::SBroadcasterData, timer) == 232, "offsetof NRadEngine::SBroadcasterData::timer");
static_assert(offsetof(::NRadEngine::SBroadcasterData, addr) == 264, "offsetof NRadEngine::SBroadcasterData::addr");
static_assert(offsetof(::NRadEngine::SBroadcasterData, displayname) == 392, "offsetof NRadEngine::SBroadcasterData::displayname");
static_assert(offsetof(::NRadEngine::SBroadcasterData, name) == 520, "offsetof NRadEngine::SBroadcasterData::name");
static_assert(offsetof(::NRadEngine::SBroadcasterData, config) == 648, "offsetof NRadEngine::SBroadcasterData::config");
static_assert(offsetof(::NRadEngine::SBroadcasterData, relihistsend) == 656, "offsetof NRadEngine::SBroadcasterData::relihistsend");
static_assert(offsetof(::NRadEngine::SBroadcasterData, relihistrecv) == 664, "offsetof NRadEngine::SBroadcasterData::relihistrecv");
static_assert(offsetof(::NRadEngine::SBroadcasterData, mailhistsend) == 672, "offsetof NRadEngine::SBroadcasterData::mailhistsend");
static_assert(offsetof(::NRadEngine::SBroadcasterData, mailhistrecv) == 680, "offsetof NRadEngine::SBroadcasterData::mailhistrecv");
static_assert(offsetof(::NRadEngine::SBroadcasterData, batchcount) == 692, "offsetof NRadEngine::SBroadcasterData::batchcount");
static_assert(offsetof(::NRadEngine::SBroadcasterData, sendintv) == 696, "offsetof NRadEngine::SBroadcasterData::sendintv");
static_assert(offsetof(::NRadEngine::SBroadcasterData, recvintv) == 700, "offsetof NRadEngine::SBroadcasterData::recvintv");
static_assert(offsetof(::NRadEngine::SBroadcasterData, pingspring) == 704, "offsetof NRadEngine::SBroadcasterData::pingspring");
static_assert(offsetof(::NRadEngine::SBroadcasterData, packetloss) == 708, "offsetof NRadEngine::SBroadcasterData::packetloss");
static_assert(offsetof(::NRadEngine::SBroadcasterData, decodepeer) == 712, "offsetof NRadEngine::SBroadcasterData::decodepeer");
static_assert(offsetof(::NRadEngine::SBroadcasterData, nextpeer) == 720, "offsetof NRadEngine::SBroadcasterData::nextpeer");
static_assert(offsetof(::NRadEngine::SBroadcasterData, lastsendtime) == 728, "offsetof NRadEngine::SBroadcasterData::lastsendtime");
static_assert(offsetof(::NRadEngine::SBroadcasterData, lastrcvdtime) == 736, "offsetof NRadEngine::SBroadcasterData::lastrcvdtime");
static_assert(offsetof(::NRadEngine::SBroadcasterData, sendelapsed) == 744, "offsetof NRadEngine::SBroadcasterData::sendelapsed");
static_assert(offsetof(::NRadEngine::SBroadcasterData, timeout) == 752, "offsetof NRadEngine::SBroadcasterData::timeout");
static_assert(offsetof(::NRadEngine::SBroadcasterData, decodefailtimeout) == 760, "offsetof NRadEngine::SBroadcasterData::decodefailtimeout");
static_assert(offsetof(::NRadEngine::SBroadcasterData, connecttimeout) == 768, "offsetof NRadEngine::SBroadcasterData::connecttimeout");
static_assert(offsetof(::NRadEngine::SBroadcasterData, disconnecttimeout) == 776, "offsetof NRadEngine::SBroadcasterData::disconnecttimeout");
static_assert(offsetof(::NRadEngine::SBroadcasterData, perfbroadcast) == 784, "offsetof NRadEngine::SBroadcasterData::perfbroadcast");
static_assert(offsetof(::NRadEngine::SBroadcasterData, perflisten) == 792, "offsetof NRadEngine::SBroadcasterData::perflisten");
static_assert(offsetof(::NRadEngine::SBroadcasterData, perfsend) == 800, "offsetof NRadEngine::SBroadcasterData::perfsend");
static_assert(offsetof(::NRadEngine::SBroadcasterData, perfreceive) == 808, "offsetof NRadEngine::SBroadcasterData::perfreceive");
static_assert(offsetof(::NRadEngine::SBroadcasterData, perfencode) == 816, "offsetof NRadEngine::SBroadcasterData::perfencode");
static_assert(offsetof(::NRadEngine::SBroadcasterData, perfdecode) == 824, "offsetof NRadEngine::SBroadcasterData::perfdecode");
static_assert(offsetof(::NRadEngine::SBroadcasterData, bwdelta) == 832, "offsetof NRadEngine::SBroadcasterData::bwdelta");
static_assert(offsetof(::NRadEngine::SBroadcasterData, bwtimer) == 840, "offsetof NRadEngine::SBroadcasterData::bwtimer");
static_assert(offsetof(::NRadEngine::SBroadcasterData, peers) == 872, "offsetof NRadEngine::SBroadcasterData::peers");
static_assert(offsetof(::NRadEngine::SBroadcasterData, rawpings) == 1000, "offsetof NRadEngine::SBroadcasterData::rawpings");
static_assert(offsetof(::NRadEngine::SBroadcasterData, nextpingid) == 1056, "offsetof NRadEngine::SBroadcasterData::nextpingid");
static_assert(offsetof(::NRadEngine::SBroadcasterData, introductions) == 1064, "offsetof NRadEngine::SBroadcasterData::introductions");
static_assert(offsetof(::NRadEngine::SBroadcasterData, listenidx) == 1120, "offsetof NRadEngine::SBroadcasterData::listenidx");
static_assert(offsetof(::NRadEngine::SBroadcasterData, listeners) == 1248, "offsetof NRadEngine::SBroadcasterData::listeners");
static_assert(offsetof(::NRadEngine::SBroadcasterData, batchdata) == 1304, "offsetof NRadEngine::SBroadcasterData::batchdata");
static_assert(offsetof(::NRadEngine::SBroadcasterData, pendingdata) == 1360, "offsetof NRadEngine::SBroadcasterData::pendingdata");
static_assert(offsetof(::NRadEngine::SBroadcasterData, selfmailboxes) == 1416, "offsetof NRadEngine::SBroadcasterData::selfmailboxes");
static_assert(offsetof(::NRadEngine::SBroadcasterData, selfmsgpri) == 1544, "offsetof NRadEngine::SBroadcasterData::selfmsgpri");
static_assert(offsetof(::NRadEngine::SBroadcasterData, dstrenc) == 1600, "offsetof NRadEngine::SBroadcasterData::dstrenc");
static_assert(offsetof(::NRadEngine::SBroadcasterData, dstrdec) == 1656, "offsetof NRadEngine::SBroadcasterData::dstrdec");
static_assert(offsetof(::NRadEngine::SBroadcasterData, selfstats) == 1712, "offsetof NRadEngine::SBroadcasterData::selfstats");
static_assert(offsetof(::NRadEngine::SBroadcasterData, allpeerstats) == 2008, "offsetof NRadEngine::SBroadcasterData::allpeerstats");
static_assert(offsetof(::NRadEngine::SBroadcasterData, totalstats) == 2304, "offsetof NRadEngine::SBroadcasterData::totalstats");
struct NRadEngine::SBroadcasterData::SDefragmentTask {
public:
    ::NRadEngine::TTaskGroup group;
    ::NRadEngine::CMsgHistory * * hist;
    volatile RAD_LONG index;
    ::NRadEngine::SPad<4> pad0;
    SDefragmentTask(::NRadEngine::SBroadcasterData *, ::NRadEngine::CMsgHistory * *, unsigned int);
    ~SDefragmentTask();
    void Main(unsigned __int64);
};
static_assert(sizeof(::NRadEngine::SBroadcasterData::SDefragmentTask) == 24, "sizeof NRadEngine::SBroadcasterData::SDefragmentTask");
static_assert(offsetof(::NRadEngine::SBroadcasterData::SDefragmentTask, group) == 0, "offsetof NRadEngine::SBroadcasterData::SDefragmentTask::group");
static_assert(offsetof(::NRadEngine::SBroadcasterData::SDefragmentTask, hist) == 8, "offsetof NRadEngine::SBroadcasterData::SDefragmentTask::hist");
static_assert(offsetof(::NRadEngine::SBroadcasterData::SDefragmentTask, index) == 16, "offsetof NRadEngine::SBroadcasterData::SDefragmentTask::index");
static_assert(offsetof(::NRadEngine::SBroadcasterData::SDefragmentTask, pad0) == 20, "offsetof NRadEngine::SBroadcasterData::SDefragmentTask::pad0");
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/broadcast/cbroadcaster.h"
#include "engine/libs/broadcast/cbroadcaster_internal.h"
#include "engine/libs/containers/cdelegate.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/os/network/csysnet.h"
#include <stddef.h>
namespace NRadEngine {
extern const unsigned short kNeverFrame = 0x3ff;
static const unsigned __int64 kDeadlist = 0xfffffffffffffffe;
}
namespace NRadEngine { struct SPingResult; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace  {
struct SRawEvent {
public:
    ::NRadEngine::CSymbol64 evt;
    unsigned __int64 dat;
};
}}
static_assert(sizeof(::NRadEngine::SRawEvent) == 16, "sizeof NRadEngine::SRawEvent");
static_assert(offsetof(::NRadEngine::SRawEvent, evt) == 0, "offsetof NRadEngine::SRawEvent::evt");
static_assert(offsetof(::NRadEngine::SRawEvent, dat) == 8, "offsetof NRadEngine::SRawEvent::dat");
namespace NRadEngine { namespace  {
struct SPendingPing {
public:
    ::NRadEngine::CDelegate<void,::NRadEngine::SPingResult const&> resultcb{nullptr};
    ::NRadEngine::CSysNet::SAddress addr{::NRadEngine::CSysNet::SAddress::eInvalid};
    unsigned __int64 uniqueid;
    unsigned __int64 timesent;
    unsigned __int64 timeout;
    void OnResult(::NRadEngine::SPingResult::EResult);
    void Success();
    void TimeOut();
    void Replace();
    void AbortOp();
};
}}
static_assert(sizeof(::NRadEngine::SPendingPing) == 184, "sizeof NRadEngine::SPendingPing");
static_assert(offsetof(::NRadEngine::SPendingPing, resultcb) == 0, "offsetof NRadEngine::SPendingPing::resultcb");
static_assert(offsetof(::NRadEngine::SPendingPing, addr) == 32, "offsetof NRadEngine::SPendingPing::addr");
static_assert(offsetof(::NRadEngine::SPendingPing, uniqueid) == 160, "offsetof NRadEngine::SPendingPing::uniqueid");
static_assert(offsetof(::NRadEngine::SPendingPing, timesent) == 168, "offsetof NRadEngine::SPendingPing::timesent");
static_assert(offsetof(::NRadEngine::SPendingPing, timeout) == 176, "offsetof NRadEngine::SPendingPing::timeout");
namespace NRadEngine { namespace  {
struct SBroadcasterBatchEvent {
public:
    unsigned int count;
    void EnforceTypeMatch();
    static ::NRadEngine::CSymbol64 TypeId();
    static const char * TypeName();
    static unsigned __int64 TypeSize();
};
}}
static_assert(sizeof(::NRadEngine::SBroadcasterBatchEvent) == 4, "sizeof NRadEngine::SBroadcasterBatchEvent");
static_assert(offsetof(::NRadEngine::SBroadcasterBatchEvent, count) == 0, "offsetof NRadEngine::SBroadcasterBatchEvent::count");
namespace NRadEngine { namespace  {
struct SBroadcastListener {
public:
    unsigned short next;
    unsigned short reliable;
    unsigned short removepending;
    ::NRadEngine::SPad<2> pad0;
    ::NRadEngine::CSymbol64 type;
    ::NRadEngine::CDelegateProxy<void,void const*,unsigned __int64,unsigned __int64,::NRadEngine::SPeer> px;
    SBroadcastListener();
};
}}
static_assert(sizeof(::NRadEngine::SBroadcastListener) == 48, "sizeof NRadEngine::SBroadcastListener");
static_assert(offsetof(::NRadEngine::SBroadcastListener, next) == 0, "offsetof NRadEngine::SBroadcastListener::next");
static_assert(offsetof(::NRadEngine::SBroadcastListener, reliable) == 2, "offsetof NRadEngine::SBroadcastListener::reliable");
static_assert(offsetof(::NRadEngine::SBroadcastListener, removepending) == 4, "offsetof NRadEngine::SBroadcastListener::removepending");
static_assert(offsetof(::NRadEngine::SBroadcastListener, pad0) == 6, "offsetof NRadEngine::SBroadcastListener::pad0");
static_assert(offsetof(::NRadEngine::SBroadcastListener, type) == 8, "offsetof NRadEngine::SBroadcastListener::type");
static_assert(offsetof(::NRadEngine::SBroadcastListener, px) == 16, "offsetof NRadEngine::SBroadcastListener::px");
namespace NRadEngine { namespace  {
struct SBroadcastMessage {
public:
    ::NRadEngine::SPeer peer;
    unsigned __int64 time;
    unsigned __int64 dst;
    ::NRadEngine::CSymbol64 type;
    ::NRadEngine::CSymbol64 pool;
    unsigned int size;
    unsigned int frame;
    float pri;
    int tpri;
};
}}
static_assert(sizeof(::NRadEngine::SBroadcastMessage) == 56, "sizeof NRadEngine::SBroadcastMessage");
static_assert(offsetof(::NRadEngine::SBroadcastMessage, peer) == 0, "offsetof NRadEngine::SBroadcastMessage::peer");
static_assert(offsetof(::NRadEngine::SBroadcastMessage, time) == 8, "offsetof NRadEngine::SBroadcastMessage::time");
static_assert(offsetof(::NRadEngine::SBroadcastMessage, dst) == 16, "offsetof NRadEngine::SBroadcastMessage::dst");
static_assert(offsetof(::NRadEngine::SBroadcastMessage, type) == 24, "offsetof NRadEngine::SBroadcastMessage::type");
static_assert(offsetof(::NRadEngine::SBroadcastMessage, pool) == 32, "offsetof NRadEngine::SBroadcastMessage::pool");
static_assert(offsetof(::NRadEngine::SBroadcastMessage, size) == 40, "offsetof NRadEngine::SBroadcastMessage::size");
static_assert(offsetof(::NRadEngine::SBroadcastMessage, frame) == 44, "offsetof NRadEngine::SBroadcastMessage::frame");
static_assert(offsetof(::NRadEngine::SBroadcastMessage, pri) == 48, "offsetof NRadEngine::SBroadcastMessage::pri");
static_assert(offsetof(::NRadEngine::SBroadcastMessage, tpri) == 52, "offsetof NRadEngine::SBroadcastMessage::tpri");
namespace NRadEngine { namespace  {
struct SDecodedHeader {
public:
    unsigned __int64 dst;
    ::NRadEngine::CSymbol64 type;
    unsigned int frame;
    unsigned int size;
};
}}
static_assert(sizeof(::NRadEngine::SDecodedHeader) == 24, "sizeof NRadEngine::SDecodedHeader");
static_assert(offsetof(::NRadEngine::SDecodedHeader, dst) == 0, "offsetof NRadEngine::SDecodedHeader::dst");
static_assert(offsetof(::NRadEngine::SDecodedHeader, type) == 8, "offsetof NRadEngine::SDecodedHeader::type");
static_assert(offsetof(::NRadEngine::SDecodedHeader, frame) == 16, "offsetof NRadEngine::SDecodedHeader::frame");
static_assert(offsetof(::NRadEngine::SDecodedHeader, size) == 20, "offsetof NRadEngine::SDecodedHeader::size");
namespace NRadEngine { namespace  {
struct SPacketInfo {
public:
    unsigned int origsize;
    unsigned int size;
    unsigned int messages;
    unsigned int elapsed;
    unsigned int totalelapsed;
};
}}
static_assert(sizeof(::NRadEngine::SPacketInfo) == 20, "sizeof NRadEngine::SPacketInfo");
static_assert(offsetof(::NRadEngine::SPacketInfo, origsize) == 0, "offsetof NRadEngine::SPacketInfo::origsize");
static_assert(offsetof(::NRadEngine::SPacketInfo, size) == 4, "offsetof NRadEngine::SPacketInfo::size");
static_assert(offsetof(::NRadEngine::SPacketInfo, messages) == 8, "offsetof NRadEngine::SPacketInfo::messages");
static_assert(offsetof(::NRadEngine::SPacketInfo, elapsed) == 12, "offsetof NRadEngine::SPacketInfo::elapsed");
static_assert(offsetof(::NRadEngine::SPacketInfo, totalelapsed) == 16, "offsetof NRadEngine::SPacketInfo::totalelapsed");
namespace NRadEngine { namespace  {
struct SPacketHeader {
public:
    unsigned int reliable : 1;
    unsigned int fragmented : 1;
    unsigned int frame : 10;
    unsigned int reliack : 10;
    unsigned int mailack : 10;
    unsigned char srcid;
    unsigned char dstid;
    unsigned short encoded : 1;
    unsigned short hasconnect : 1;
    unsigned short mailackcnt : 3;
    unsigned short checksum : 11;
};
}}
static_assert(sizeof(::NRadEngine::SPacketHeader) == 8, "sizeof NRadEngine::SPacketHeader");
static_assert(offsetof(::NRadEngine::SPacketHeader, srcid) == 4, "offsetof NRadEngine::SPacketHeader::srcid");
static_assert(offsetof(::NRadEngine::SPacketHeader, dstid) == 5, "offsetof NRadEngine::SPacketHeader::dstid");
namespace NRadEngine { namespace  {
struct SPacketFragment {
public:
    unsigned short idx;
    unsigned short maxidx;
};
}}
static_assert(sizeof(::NRadEngine::SPacketFragment) == 4, "sizeof NRadEngine::SPacketFragment");
static_assert(offsetof(::NRadEngine::SPacketFragment, idx) == 0, "offsetof NRadEngine::SPacketFragment::idx");
static_assert(offsetof(::NRadEngine::SPacketFragment, maxidx) == 2, "offsetof NRadEngine::SPacketFragment::maxidx");
namespace NRadEngine { namespace  {
struct SIntroduction {
public:
    ::NRadEngine::SPeer p0int;
    ::NRadEngine::SPeer p1int;
    ::NRadEngine::SPeer p0ext;
    ::NRadEngine::SPeer p1ext;
};
}}
static_assert(sizeof(::NRadEngine::SIntroduction) == 32, "sizeof NRadEngine::SIntroduction");
static_assert(offsetof(::NRadEngine::SIntroduction, p0int) == 0, "offsetof NRadEngine::SIntroduction::p0int");
static_assert(offsetof(::NRadEngine::SIntroduction, p1int) == 8, "offsetof NRadEngine::SIntroduction::p1int");
static_assert(offsetof(::NRadEngine::SIntroduction, p0ext) == 16, "offsetof NRadEngine::SIntroduction::p0ext");
static_assert(offsetof(::NRadEngine::SIntroduction, p1ext) == 24, "offsetof NRadEngine::SIntroduction::p1ext");
#include "engine/libs/multicore/ctaskscheduler.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/containers/ctemptable.h"
#include "engine/libs/essentials/callocatorselect.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/os/csystime.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/essentials/csymbol.h"
#include "engine/libs/json/json.h"
#include <math.h>

namespace NRadEngine {
__int64 SMsgNameLookup::Compare(SMsgNameLookup lookup, CSymbol64 id) { return (__int64)((__int64)lookup.id > (__int64)id) - (__int64)((__int64)id > (__int64)lookup.id); }
}

namespace NRadEngine {
extern const unsigned __int64 kBroadcasterMTU;
extern const unsigned __int64 kBroadcasterSendBuffer;
extern const unsigned __int64 kBroadcasterRecvBuffer;
extern const unsigned __int64 kBroadcasterDecodeFailResetCount;
extern const unsigned __int64 kBroadcasterMaxRawPings;
extern const unsigned __int64 kBroadcasterRawPingTimeoutMs;
extern const unsigned __int64 kBroadcasterPingWaitTimeout;
extern const unsigned __int64 kBroadcasterReliableTimeout;
namespace { inline unsigned __int64 SBroadcasterBatchEvent::TypeSize() { return sizeof(SBroadcasterBatchEvent); } }
extern const unsigned __int64 kBroadcasterMailboxMaxDelay;
extern const unsigned __int64 kBroadcasterKeepAliveDelay;
extern const unsigned __int64 kBroadcasterReliableMaxDelay;
extern const unsigned __int64 kBroadcasterTimeout;
extern const unsigned __int64 kBroadcasterTimeoutConnect;
extern const unsigned __int64 kBroadcasterTimeoutDisconnect;
extern const unsigned __int64 kBroadcasterTimeoutDecodeFail;
extern const unsigned __int64 kEnableBroadcasterInfoLogging;
extern const unsigned __int64 kEnableBroadcasterReliableLogging;
extern const unsigned __int64 kEnableBroadcasterMailboxLogging;
extern const unsigned __int64 kEnableBroadcasterMessageEncoding;
extern const unsigned __int64 kEnableNetLogging;
extern const float kBroadcasterReliablePingPercent;
extern const float kBroadcasterMaxSendFrequency;
extern const float kBroadcasterMaxRecvFrequency;
unsigned int MsgName(CSymbol64, const char *&);
unsigned int MsgReliable(CSymbol64);
namespace {
unsigned short CheckSum(SPacketHeader, const char *, unsigned __int64);
inline unsigned __int64 PairKey(unsigned int a, unsigned int b) { return ((unsigned __int64)a << 32) | b; }
}
}

namespace NRadEngine {
static CFixedTable<SMsgNameLookup, 1024> &MsgRegNames() {
    static CFixedTable<SMsgNameLookup, 1024> names;
    return names;
}
}

namespace NRadEngine {
unsigned int MsgName(CSymbol64 id, const char *&name) {
    const unsigned __int64 at = MsgRegNames().BinarySearch(id, &SMsgNameLookup::Compare);
    name = at != (unsigned __int64)-1 ? MsgRegNames()[at].name : "<unknown>";
    return at != (unsigned __int64)-1;
}
}

namespace NRadEngine {
unsigned int MsgReliable(CSymbol64 id) {
    const unsigned __int64 at = MsgRegNames().BinarySearch(id, &SMsgNameLookup::Compare);
    return at != (unsigned __int64)-1 ? MsgRegNames()[at].reliable > 0 : 0;
}
}

namespace NRadEngine {
void RegMsgName(CSymbol64 id, const char *name, unsigned int reliable) {
    unsigned __int64 at;
    MsgRegNames().BinarySearch(id, at, &SMsgNameLookup::Compare);
    const SMsgNameLookup lookup = {id, name, reliable};
    MsgRegNames().Insert(at, lookup, 1);
}
}

namespace NRadEngine {
namespace {
void SPendingPing::OnResult(SPingResult::EResult result) {
    if (resultcb != nullptr) {
        SPingResult ping;
        ping.id = uniqueid;
        ping.addr = addr;
        ping.result = result;
        const unsigned __int64 frequency = CSysTime::GetTicksPerSecond();
        ping.pingms = (unsigned int)((CSysTime::GetTick() - timesent) * 1000 / frequency);
        resultcb(ping);
    }
}
}
}
namespace NRadEngine { namespace {
inline void SPendingPing::Success() { OnResult(SPingResult::eReceived); }
}}
namespace NRadEngine { namespace {
inline void SPendingPing::TimeOut() { OnResult(SPingResult::eTimedOut); }
}}
namespace NRadEngine { namespace {
inline void SPendingPing::Replace() { OnResult(SPingResult::eReplaced); }
}}
namespace NRadEngine { namespace {
inline void SPendingPing::AbortOp() { OnResult(SPingResult::eCanceled); }
}}
namespace NRadEngine {
namespace { inline const char *SBroadcasterBatchEvent::TypeName() { return "SBroadcasterBatchEvent"; } }
template struct SMsgReg<SBroadcasterBatchEvent>;
}
namespace NRadEngine { namespace {
inline CSymbol64 SBroadcasterBatchEvent::TypeId() { return RAD_SYM("SBroadcasterBatchEvent"); }
}}

namespace NRadEngine {
SBroadcasterData::SBroadcasterData()
    : alloc(0),
      owner(0),
      bcastport(),
      logcb(nullptr),
      selftype(0),
      dummytype(0),
      timer(),
      addr(CSysNet::SAddress::eInvalid),
      displayname(),
      name(),
      config(0),
      relihistsend(0x400),
      relihistrecv(0x400),
      mailhistsend(0x400),
      mailhistrecv(0x400),
      frame(0),
      statsenabled(1),
      infologgingenabled(kEnableBroadcasterInfoLogging != 0),
      reliableloggingenabled(kEnableBroadcasterReliableLogging != 0),
      mailboxloggingenabled(kEnableBroadcasterMailboxLogging != 0),
      suspendevents(0),
      ineventdispatch(0),
      decodeframe(kNeverFrame),
      batchcount(0),
      sendintv(1.0f / kBroadcasterMaxSendFrequency),
      recvintv(1.0f / kBroadcasterMaxRecvFrequency),
      pingspring(0.3f),
      decodepeer(SPeer::kSelfAndAllPeers),
      nextpeer(0),
      lastsendtime(0),
      lastrcvdtime(0),
      sendelapsed(0),
      timeout(kBroadcasterTimeout),
      decodefailtimeout(kBroadcasterTimeoutDecodeFail),
      connecttimeout(kBroadcasterTimeoutConnect),
      disconnecttimeout(kBroadcasterTimeoutDisconnect),
      perfbroadcast(0),
      perflisten(0),
      perfsend(0),
      perfreceive(0),
      perfencode(0),
      perfdecode(0),
      bwdelta(0),
      bwtimer(),
      peers(CMemParmsT<unsigned __int64>(0, 0x100)),
      rawpings(CMemParmsT<unsigned __int64>(0, 0x20)),
      nextpingid(0),
      introductions(CMemParmsT<unsigned __int64>(0, 0x20)),
      listenidx(CMemParmsT<unsigned __int64>(0, 0x100)),
      listeners(CMemParmsT<unsigned __int64>(0, 0x20)),
      batchdata(CMemParmsT<unsigned __int64>(0, 0x20)),
      pendingdata(CMemParmsT<unsigned __int64>(0x100000, 0x100000)),
      selfmailboxes(CMemParmsT<unsigned __int64>(0, 0x100)),
      selfmsgpri(CMemParmsT<unsigned __int64>(0x20, 0x20)),
      dstrenc(CMemParmsT<unsigned __int64>(0, 0x20)),
      dstrdec(CMemParmsT<unsigned __int64>(0, 0x20)),
      selfstats(),
      allpeerstats(),
      totalstats() {
    timer.RememberMicroSeconds();
    bwtimer.RememberMicroSeconds();
}
}

namespace NRadEngine {
SBroadcasterData::~SBroadcasterData() {
    const unsigned int prev = ineventdispatch;
    ineventdispatch = 1;
    for (unsigned __int64 i = 0; i < rawpings.Used(); ++i)
        rawpings[i].AbortOp();
    rawpings.RemoveAll();
    ineventdispatch = prev;
}
}

namespace NRadEngine {
void SBroadcasterData::Log(const char *msg) {
    if (!kEnableNetLogging)
        return;
    if (logcb != nullptr)
        logcb(msg);
    else
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s", msg); } while (0);
}
}

namespace NRadEngine {
void SBroadcasterData::OnMessageEncodingSupport(const SMsg<SBroadcasterMsgEncodingSupportEvent_1> &msg) {
    if (kEnableBroadcasterMessageEncoding) {
        SBroadcasterEnableCompressionEvent_1 cmpmsg;
        owner->Broadcast(cmpmsg, msg.sender, (unsigned __int64)-1, 1.0f, kEmptySymbol);
    }
}
}

namespace NRadEngine {
void SBroadcasterData::OnMessageEncodingSupportPrev(const SMsg<SBroadcasterMsgEncodingSupportEvent_0> &msg) {
    if (kEnableBroadcasterMessageEncoding) {
        SBroadcasterEnableCompressionEvent_0 cmpmsg;
        owner->Broadcast(cmpmsg, msg.sender, (unsigned __int64)-1, 1.0f, kEmptySymbol);
    }
}
}

namespace NRadEngine {
void SBroadcasterData::OnEncodingFail(const SMsg<SBroadcasterMsgEncodingFailEvent> &msg) {
    if (SBroadcastPeer *peer = peers.Resolve(msg.sender.idx)) {
        const unsigned __int64 *ids = static_cast<const unsigned __int64 *>(msg.buf);
        const unsigned __int64 count = msg.size / sizeof(unsigned __int64);
        if (!peer->mailrecovsupport)
            peer->mailrecovcounter += (unsigned short)count;
        if (peer->mailrecovcounter > kBroadcasterDecodeFailResetCount) {
            peer->mailencode->ClearAll();
            peer->mailrecovcounter = 0;
        } else {
            for (unsigned __int64 i = 0; i < count; ++i) {
                if (infologgingenabled)
                    Log(MakeTStrPrintF<512>("%s: Decompressing %llx failed for %s", name.Ascii(), ids[i], peer->displayname.Ascii()).Ascii());
                peer->mailencode->Clear(ids[i]);
            }
        }
    }
}
}

namespace NRadEngine {
void SBroadcasterData::OnEncodingResetRequest(const SMsg<SBroadcasterRequestEncodingResetEvent> &msg) {
    if (SBroadcastPeer *peer = peers.Resolve(msg.sender.idx)) {
        peer->mailencode->ClearAll();
        SBroadcasterResetEncodingEvent evt;
        evt.nextkeyid = peer->mailencode->NextKeyID();
        owner->Broadcast(evt, msg.sender, (unsigned __int64)-1, 1.0f, kEmptySymbol);
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s: Encoding reset requested for %s: message IDs below %llu invalidated", name.Ascii(), peer->displayname.Ascii(),
                            evt.nextkeyid); } while (0);
    }
}
}

namespace NRadEngine {
void SBroadcasterData::OnEncodingReset(const SMsg<SBroadcasterResetEncodingEvent> &msg) {
    if (SBroadcastPeer *peer = peers.Resolve(msg.sender.idx)) {
        peer->maildecode->Recover(msg->nextkeyid);
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s: Reset decoding for %s: message IDs below %llu invalidated", name.Ascii(), peer->displayname.Ascii(), msg->nextkeyid); } while (0);
    }
}
}

namespace NRadEngine {
void SBroadcasterData::OnPing(const SMsg<SBroadcasterPingUpdate> &msg) {
    SBroadcastPeer *peer = peers.Resolve(msg.sender.idx);
    if (peer) {
        peer->forcesendack = 1;
    }
}
}

namespace NRadEngine {
void SBroadcasterData::OnConnect(const SMsg<SBroadcasterConnectEvent> &msg) {
    if (SBroadcastPeer *peer = peers.Resolve(msg.sender.idx)) {
        if (infologgingenabled)
            Log(MakeTStrPrintF<512>("%s: Connect received from %s", name.Ascii(), peer->displayname.Ascii()).Ascii());
        peer->connected = 1;
        for (unsigned __int64 i = peers.Next((unsigned __int64)-1); i != (unsigned __int64)-1; i = peers.Next(i)) {
            SBroadcastPeer &other = peers.ItemAtIndex(i);
            if (peer->addr == other.addr && peer != &other && !peer->decoder.Initialized() && !other.decoder.Initialized()) {
                do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "%s: Destroying old connection to %s", name.Ascii(), other.displayname.Ascii()); } while (0);
                SBroadcasterDisconnectEvent evt;
                InvokeListeners(SBroadcasterDisconnectEvent::TypeId(), (unsigned __int64)-1, other.key, &evt, sizeof(evt));
                other.addr = CSysNet::SAddress::kInvalid;
                other.connected = 0;
            }
        }
        if (!peer->connectpending) {
            SBroadcasterConnectEvent evt;
            evt.srcaddr = addr;
            evt.dstaddr = peer->addr;
            owner->Broadcast(evt, msg.sender, (unsigned __int64)-1, INFINITY, kEmptySymbol);
        }
        if (kEnableBroadcasterMessageEncoding) {
            SBroadcasterMsgEncodingSupportEvent_0 cmpmsgprv;
            SBroadcasterMsgEncodingSupportEvent_1 cmpmsg;
            owner->Broadcast(cmpmsg, msg.sender, (unsigned __int64)-1, 1.0f, kEmptySymbol);
            owner->Broadcast(cmpmsgprv, msg.sender, (unsigned __int64)-1, 1.0f, kEmptySymbol);
        }
        peer->connectpending = 0;
        peer->selfaddr = msg->srcaddr;
        peer->connaddr = msg->dstaddr;
    }
}
}

namespace NRadEngine {
void SBroadcasterData::OnDisconnect(const SMsg<SBroadcasterDisconnectEvent> &msg) {
    SBroadcastPeer *peer = peers.Resolve(msg.sender.idx);
    if (peer) {
        peer->disconnectreceived = 1;
    }
}
}

namespace NRadEngine {
void SBroadcasterData::OnIntroduceReq(const SMsg<SBroadcasterIntroduceReqEvent> &msg) {
    if (CSysNet::ValidAddress(addr)) {
        if (SBroadcastPeer *old = peers.Resolve(owner->Peer(msg->addr).idx)) {
            if (old->disconnectpending || old->disconnectreceived) {
                SBroadcasterDisconnectEvent evt;
                InvokeListeners(SBroadcasterDisconnectEvent::TypeId(), (unsigned __int64)-1, old->key, &evt, sizeof(evt));
                old->addr = CSysNet::SAddress::kInvalid;
                old->connected = 0;
            } else {
                do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "%s: Introduced to existing peer %s", name.Ascii(), old->displayname.Ascii()); } while (0);
            }
        }
        const SPeer newpeer = CreatePeer(msg->addr);
        if (SBroadcastPeer *peer = peers.Resolve(newpeer.idx)) {
            peer->introducepending = 1;
            if (infologgingenabled)
                Log(MakeTStrPrintF<512>("%s: Introduction request received for %s", name.Ascii(), peer->displayname.Ascii()).Ascii());
            SBroadcasterIntroduceAckEvent evt;
            evt.introid = msg->peerid;
            evt.peerid = newpeer;
            owner->Broadcast(evt, msg.sender, (unsigned __int64)-1, INFINITY, kEmptySymbol);
        }
    } else {
        if (infologgingenabled) {
            CFixedStringT<128> hostname;
            CSysNet::HostNamePort(msg->addr, hostname.Ascii(), hostname.Size(), config.False(2));
            Log(MakeTStrPrintF<512>("%s: Introduction request made with INVALID ADDRESS: %s", name.Ascii(), hostname.Ascii()).Ascii());
        }
        SBroadcasterIntroduceFailEvent evt;
        evt.introid = msg->peerid;
        owner->Broadcast(evt, msg.sender, (unsigned __int64)-1, INFINITY, kEmptySymbol);
    }
}
}

namespace NRadEngine {
void SBroadcasterData::OnIntroduceAck(const SMsg<SBroadcasterIntroduceAckEvent> &msg) {
    SBroadcastPeer *peer = peers.Resolve(msg.sender);
    if (!peer)
        return;
    for (unsigned __int64 i = 0; i < introductions.Used(); ++i) {
        SIntroduction &intro = introductions[i];
        if (intro.p0int == msg.sender && intro.p1int == msg->introid) {
            intro.p0ext = msg->peerid;
        } else if (intro.p1int == msg.sender && intro.p0int == msg->introid) {
            intro.p1ext = msg->peerid;
        } else {
            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "%s: Invalid introduction acknowledgement from %s", name.Ascii(), peer->displayname.Ascii()); } while (0);
            continue;
        }
        Log(MakeTStrPrintF<512>("%s: Introduction request acknowledged by %s", name.Ascii(), peer->displayname.Ascii()).Ascii());
        if (intro.p0ext != SPeer::kInvalidPeer && intro.p1ext != SPeer::kInvalidPeer) {
            if (infologgingenabled) {
                SBroadcastPeer *peer1 = peers.Resolve(intro.p0int);
                SBroadcastPeer *peer2 = peers.Resolve(intro.p1int);
                if (peer1 && peer2)
                    Log(MakeTStrPrintF<512>("%s: Finalizing introduction between %s and %s", name.Ascii(), peer1->displayname.Ascii(), peer2->displayname.Ascii()).Ascii());
            }
            SBroadcasterIntroduceFinEvent evt;
            evt.srcid = intro.p0ext;
            evt.dstid = intro.p1ext;
            owner->Broadcast(evt, intro.p0int, (unsigned __int64)-1, INFINITY, kEmptySymbol);
            evt.srcid = intro.p1ext;
            evt.dstid = intro.p0ext;
            owner->Broadcast(evt, intro.p1int, (unsigned __int64)-1, INFINITY, kEmptySymbol);
            introductions[i] = introductions.GetLast();
            introductions.RemoveLast();
        }
        break;
    }
}
}

namespace NRadEngine {
void SBroadcasterData::OnIntroduceFail(const SMsg<SBroadcasterIntroduceFailEvent> &msg) {
    if (infologgingenabled) {
        if (SBroadcastPeer *peer = peers.Resolve(msg.sender))
            Log(MakeTStrPrintF<512>("%s: Introduction failed for %s", name.Ascii(), peer->displayname.Ascii()).Ascii());
    }
    for (unsigned __int64 i = 0; i < introductions.Used(); ++i) {
        SIntroduction &intro = introductions[i];
        if ((intro.p0int == msg.sender && intro.p1int == msg->introid) || (intro.p1int == msg.sender && intro.p0int == msg->introid)) {
            introductions[i] = introductions.GetLast();
            introductions.RemoveLast();
            break;
        }
    }
}
}

namespace NRadEngine {
void SBroadcasterData::OnIntroduceFin(const SMsg<SBroadcasterIntroduceFinEvent> &msg) {
    if (SBroadcastPeer *peer = peers.Resolve(msg->srcid.idx)) {
        if (infologgingenabled)
            Log(MakeTStrPrintF<512>("%s: Attempting connection to %s", name.Ascii(), peer->displayname.Ascii()).Ascii());
        peer->introducepending = 0;
        if (!peer->connected && !peer->connectpending) {
            SBroadcasterConnectEvent evt;
            evt.srcaddr = addr;
            evt.dstaddr = peer->addr;
            owner->Broadcast(evt, peer->key, (unsigned __int64)-1, INFINITY, kEmptySymbol);
            peer->connectpending = 1;
        }
    }
}
}

namespace NRadEngine {
void SBroadcasterData::OnBatch(const SMsg<SBroadcasterBatchEvent> &msg) {
    const char *p = static_cast<const char *>(msg.buf);
    for (unsigned __int64 i = 0; i < msg->count; ++i) {
        const CSymbol64 mtype = *reinterpret_cast<const CSymbol64 *>(p);
        p += sizeof(CSymbol64);
        const unsigned int size = *reinterpret_cast<const unsigned int *>(p);
        p += sizeof(unsigned int);
        InvokeListeners(mtype, msg.dst, msg.sender, p, size);
        p += size;
    }
}
}

namespace NRadEngine {
void SBroadcasterData::AddInternalListeners() {
    owner->Listen(this, &SBroadcasterData::OnMessageEncodingSupportPrev);
    owner->Listen(this, &SBroadcasterData::OnMessageEncodingSupport);
    owner->Listen(this, &SBroadcasterData::OnEncodingFail);
    owner->Listen(this, &SBroadcasterData::OnEncodingResetRequest);
    owner->Listen(this, &SBroadcasterData::OnEncodingReset);
    owner->Listen(this, &SBroadcasterData::OnPing);
    owner->Listen(this, &SBroadcasterData::OnConnect);
    owner->Listen(this, &SBroadcasterData::OnDisconnect);
    owner->Listen(this, &SBroadcasterData::OnIntroduceReq);
    owner->Listen(this, &SBroadcasterData::OnIntroduceAck);
    owner->Listen(this, &SBroadcasterData::OnIntroduceFail);
    owner->Listen(this, &SBroadcasterData::OnIntroduceFin);
    owner->Listen(this, &SBroadcasterData::OnBatch);
}
}

namespace NRadEngine {
void SBroadcasterData::Acknowledge(unsigned int reliable, SBroadcastPeer &peer, unsigned int) {
    if (reliable) {
        peer.reliableidxrcvd = peer.reliableidxrcvd + 1;
        peer.reliableidxrcvd = peer.reliableidxrcvd % kNeverFrame;
        peer.forcesendack = 1;
    } else {
        peer.mailboxidxrcvd = peer.mailboxidxrcvd + 1;
        peer.mailboxidxrcvd = peer.mailboxidxrcvd % kNeverFrame;
        peer.mailboxackcnt = CMath::Min<unsigned __int64>(peer.mailboxackcnt + 1, 8);
    }
}
}

namespace NRadEngine {
inline void SBroadcastPeer::ResetNeverRelative() {
    mailencode->SetNeverRelative(SBroadcasterMsgEncodingFailEvent::TypeId(), SBroadcasterMsgEncodingFailEvent::TypeId());
    mailencode->SetNeverRelative(SBroadcasterPingUpdate::TypeId(), SBroadcasterPingUpdate::TypeId());
}
}

namespace NRadEngine {
inline void SBroadcasterData::FillAcknowledgments(SBroadcastPeer &peer, SPacketHeader &header) {
    header.reliack = peer.reliableidxrcvd;
    header.mailack = peer.mailboxidxrcvd;
    header.mailackcnt = peer.mailboxackcnt - 1;
}
}

namespace NRadEngine {
SPeer SBroadcasterData::CreatePeer(const CSysNet::SAddress &peeraddr) {
    const SPeer newpeer(nextpeer++);
    CFixedStringT<128> hostname;
    if (peeraddr == CSysNet::SAddress::kUnknown)
        hostname = "UNKNOWN";
    else
        CSysNet::HostNamePort(peeraddr, hostname.Ascii(), hostname.Size(), config.False(2));
    unsigned char intid = (unsigned char)(CSysTime::GetTickMs() / 62 % 255);
    const unsigned char startid = intid;
    unsigned int found = 0;
    do {
        found = 0;
        for (unsigned __int64 i = peers.Next((unsigned __int64)-1); i != (unsigned __int64)-1; i = peers.Next(i)) {
            const SBroadcastPeer &other = peers.ItemAtIndex(i);
            if (peeraddr == other.addr && intid == other.intid) {
                found = 1;
                ++intid;
                intid %= 255;
                if (intid == startid)
                    break;
            }
        }
    } while (found && intid != startid);
    if (found) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "%s: Unable to allocate a unique session for address %s", name.Ascii(), hostname.Ascii()); } while (0);
        return SPeer::kInvalidPeer;
    }
    SBroadcastPeer &peer = peers.FindOrCreate(newpeer.idx);
    peer.intid = intid;
    peer.extid = 255;
    peer.connected = 0;
    peer.connectpending = 0;
    peer.introducepending = 0;
    peer.disconnectpending = 0;
    peer.disconnectsent = 0;
    peer.disconnectreceived = 0;
    peer.lastrcvdtime = lastrcvdtime;
    peer.addr = peeraddr;
    peer.key = newpeer;
    peer.displayname = hostname;
    peer.reliencode = RAD_NEW(CMessageEncoder)(relihistsend);
    peer.relidecode = RAD_NEW(CMessageDecoder)(relihistrecv);
    peer.mailencode = RAD_NEW(CMessageEncoder)(mailhistsend);
    peer.maildecode = RAD_NEW(CMessageDecoder)(mailhistrecv);
    peer.reliencode->SetUseRel(config.True(0x4));
    peer.reliencode->SetUsePrt(config.True(0x8));
    peer.reliencode->SetUseXor(config.True(0x10));
    peer.reliencode->SetUseSub(config.True(0x20));
    peer.reliencode->SetUseMix(config.True(0x40));
    peer.mailencode->SetUseRel(config.True(0x80));
    peer.mailencode->SetUsePrt(config.True(0x100));
    peer.mailencode->SetUseXor(config.True(0x200));
    peer.mailencode->SetUseSub(config.True(0x400));
    peer.mailencode->SetUseMix(config.True(0x800));
    peer.ResetNeverRelative();
    if (infologgingenabled)
        Log(MakeTStrPrintF<512>("%s: Create Peer %llu %s", name.Ascii(), newpeer.idx, hostname.Ascii()).Ascii());
    return newpeer;
}
}

namespace NRadEngine {
void SBroadcasterData::Prioritize() {
    const unsigned __int64 curtime = timer.DeltaMicroSeconds();
    for (unsigned __int64 idx = peers.Next((unsigned __int64)-1); idx != (unsigned __int64)-1; idx = peers.Next(idx)) {
        SBroadcastPeer &peer = peers.ItemAtIndex(idx);
        peer.reliableheap.DiscardAll();
        peer.mailboxheap.DiscardAll();
        peer.mailboxes.DiscardAll();
        const CHashTable<char, unsigned __int64, &CastHashKey<unsigned __int64>> &missing = peer.maildecode->Missing();
        if (missing.LiveCount() && !peer.maildecode->Recovering()) {
            if (!peer.maildecode->Failed()) {
                unsigned __int64 idx = 0;
                SBroadcasterMsgEncodingFailEvent evt;
                CTempArray<unsigned __int64, 0> buf(missing.LiveCount());
                for (unsigned __int64 iter = missing.Next((unsigned __int64)-1); iter != (unsigned __int64)-1; iter = missing.Next(iter))
                    buf[idx++] = missing.KeyAtIndex(iter);
                owner->Broadcast(evt, buf.Get(), buf.Size(), peer.key, SBroadcasterMsgEncodingFailEvent::TypeId(), 1.0f, kEmptySymbol);
            } else if (peer.mailrecovsupport) {
                do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "%s: encoding for %s failed, requesting recovery", name.Ascii(), peer.displayname.Ascii()); } while (0);
                peer.maildecode->SetRecovering();
                SBroadcasterRequestEncodingResetEvent evt;
                owner->Broadcast(evt, peer.key, (unsigned __int64)-1, 1.0f, kEmptySymbol);
            } else {
                do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s: disconnecting from %s, no mailrecovsupport.", name.Ascii(), peer.displayname.Ascii()); } while (0);
                owner->Disconnect(peer.key);
            }
        } else if (peer.pingmsg == kNeverFrame && (peer.forcesendack || curtime - peer.lastsendtime > kBroadcasterKeepAliveDelay)) {
            owner->Broadcast(SBroadcasterPingUpdate(), peer.key, SBroadcasterPingUpdate::TypeId(), 1.0f, kEmptySymbol);
        }
        peer.maildecode->ClearMissing();
    }
    char *begin = pendingdata.Get();
    char *read = begin;
    char *end = read + pendingdata.Used();
    while (read < end) {
        const unsigned int loc = (unsigned int)(read - begin);
        SBroadcastMessage *msg = reinterpret_cast<SBroadcastMessage *>(read);
        read += msg->size + sizeof(SBroadcastMessage);
        SBroadcastPeer *peer = peers.Resolve(msg->peer.idx);
        if (!peer && msg->peer != SPeer::kSelf)
            msg->type = kEmptySymbol;
        if (msg->type == kEmptySymbol || msg->peer == SPeer::kSelf)
            continue;
        SBroadcastHeapItem hrec;
        hrec.idx = loc;
        hrec.pri = msg->pri;
        hrec.tpri = msg->tpri;
        const unsigned __int64 dst = msg->dst;
        if (dst != (unsigned __int64)-1)
            hrec.pri *= (float)(lastsendtime - msg->time);
        RAD_ASSERT(peer != nullptr);
        if (dst == (unsigned __int64)-1) {
            peer->reliableheap.Enqueue(hrec);
        } else {
            unsigned int existed = 0;
            unsigned int &mb = peer->mailboxes.FindOrCreate(dst, &existed);
            if (!existed) {
                mb = loc;
            } else {
                SBroadcastMessage *cur = reinterpret_cast<SBroadcastMessage *>(begin + mb);
                const unsigned __int64 ts = CMath::Min(cur->time, msg->time);
                if (cur->pri * (float)(lastsendtime - cur->time) <= msg->pri * (float)(lastsendtime - msg->time)) {
                    mb = loc;
                    msg->time = ts;
                    cur->type = kEmptySymbol;
                } else {
                    cur->time = ts;
                    msg->type = kEmptySymbol;
                }
            }
            if (msg->type != kEmptySymbol)
                peer->mailboxheap.Enqueue(hrec);
        }
    }
}
}

namespace NRadEngine {
void SBroadcasterData::ConsumeAcknowledgedReliable(SBroadcastPeer &peer) {
    if (peer.reliableack == kNeverFrame)
        return;
    char *begin = peer.reliablepackets.GetString();
    char *end = begin + peer.reliablepackets.Used();
    char *cur = begin;
    while (cur != end) {
        const SPacketInfo *info = reinterpret_cast<const SPacketInfo *>(cur);
        const SPacketHeader *header = reinterpret_cast<const SPacketHeader *>(info + 1);
        if (CMath::ModGE<unsigned int>(header->frame, (unsigned int)peer.reliableack, kNeverFrame))
            break;
        cur += info->size;
    }
    const unsigned __int64 used = end - cur;
    CMemory::Move(begin, cur, used);
    peer.reliablepackets.SetUsed(used, 0);
}
}

namespace NRadEngine {
unsigned short SBroadcasterData::EncodeReliable(SBroadcastPeer &peer, unsigned int &hasconnect, unsigned int &hasdisconnect, unsigned __int64 &size) {
    CProfileTimer timer;
    timer.Save();
    unsigned short count = 0;
    hasconnect = 0;
    hasdisconnect = 0;
    peer.reliencode->BeginFrame();
    while (peer.reliableheap.HasEntries() && count != 0xffff) {
        if (peer.reliencode->UseEnc() != peer.mailencode->UseEnc()) {
            if (peer.reliableidxsend == peer.reliableack)
                peer.mailencode->SetUseEnc(1);
            else
                break;
        }
        const unsigned int idx = peer.reliableheap.Root().idx;
        SBroadcastMessage *msg = reinterpret_cast<SBroadcastMessage *>(pendingdata.Get() + idx);
        if (msg->type == SBroadcasterConnectEvent::TypeId())
            hasconnect = 1;
        if (msg->type == SBroadcasterDisconnectEvent::TypeId())
            hasdisconnect = 1;
        if (msg->type == SBroadcasterEnableCompressionEvent_1::TypeId()) {
            peer.reliencode->SetUseEnc(1);
            peer.mailencode->SetUseEnc(1);
            peer.mailrecovsupport = 1;
        }
        if (msg->type == SBroadcasterEnableCompressionEvent_0::TypeId())
            peer.reliencode->SetUseEnc(1);
        const unsigned __int64 dataidx = idx + sizeof(SBroadcastMessage);
        peer.reliencode->Encode(msg->type, msg->dst, pendingdata.Get() + dataidx, msg->size);
        size += (unsigned __int64)msg->size + 16;
        msg->type = kEmptySymbol;
        peer.reliableheap.Dequeue();
        ++count;
        if (peer.reliencode->UseEnc() != peer.mailencode->UseEnc())
            break;
    }
    peer.reliencode->EndFrame();
    perfencode += timer.DeltaAsMicroSeconds();
    return count;
}
}

namespace NRadEngine {
void SBroadcasterData::PackReliable(SBroadcastPeer &peer) {
    if (CMath::ModLT<unsigned __int64>(peer.reliableidxsend + 1, peer.reliableack, kNeverFrame))
        return;
    unsigned int hasconnect = 0;
    unsigned int hasdisconnect = 0;
    unsigned __int64 origsize = 0;
    SPacketInfo info;
    info.elapsed = 0xffffffff;
    info.messages = EncodeReliable(peer, hasconnect, hasdisconnect, origsize);
    if (!info.messages)
        return;
    const unsigned __int64 maxpacketsize = peer.encoder.MaxPacketPayloadSize();
    SPacketFragment frag;
    const unsigned __int64 size = peer.reliencode->EncodedBytes();
    const char *encodedbuf = peer.reliencode->EncodedData();
    unsigned __int64 headersize = sizeof(SPacketHeader);
    SPacketHeader header;
    header.reliable = 1;
    header.encoded = peer.reliencode->WroteEncoded() ? 1 : 0;
    header.hasconnect = hasconnect;
    header.fragmented = headersize + size > maxpacketsize;
    header.frame = peer.reliableidxsend;
    peer.reliableidxsend = peer.reliableidxsend + 1;
    header.reliack = kNeverFrame;
    header.mailack = kNeverFrame;
    header.mailackcnt = 0;
    if (peer.reliableidxsend == kNeverFrame)
        peer.reliableidxsend = 0;
    if (hasdisconnect) {
        peer.disconnectmsg = header.frame;
        peer.disconnectsent = 1;
    }
    if (header.fragmented) {
        headersize += sizeof(SPacketFragment);
        unsigned __int64 dataperpacket = maxpacketsize - headersize;
        const unsigned __int64 pcount = (size + dataperpacket - 1) / dataperpacket;
        frag.maxidx = (unsigned short)(pcount - 1);
        for (unsigned __int64 i = 0; i < pcount; ++i) {
            frag.idx = (unsigned short)i;
            const unsigned __int64 outidx = peer.reliablepackets.Used();
            const unsigned __int64 offset = dataperpacket * frag.idx;
            if (frag.idx == frag.maxidx)
                dataperpacket = size - offset;
            info.size = (unsigned short)(headersize + dataperpacket + sizeof(SPacketInfo));
            peer.reliablepackets.Grow((const char *)0, info.size);
            char *output = peer.reliablepackets.GetString() + outidx;
            CMemory::Copy(output, &info, sizeof(info));
            output += sizeof(info);
            CMemory::Copy(output, &header, sizeof(header));
            output += sizeof(header);
            CMemory::Copy(output, &frag, sizeof(frag));
            output += sizeof(frag);
            CMemory::Copy(output, encodedbuf + offset, dataperpacket);
            origsize += headersize;
        }
    } else {
        const unsigned __int64 outidx = peer.reliablepackets.Used();
        info.size = (unsigned short)(headersize + size + sizeof(SPacketInfo));
        peer.reliablepackets.Grow((const char *)0, info.size);
        char *output = peer.reliablepackets.GetString() + outidx;
        CMemory::Copy(output, &info, sizeof(info));
        output += sizeof(info);
        CMemory::Copy(output, &header, sizeof(header));
        output += sizeof(header);
        CMemory::Copy(output, encodedbuf, size);
        origsize += headersize;
    }
    info.origsize = (unsigned int)origsize;
}
}

namespace NRadEngine {
unsigned int SBroadcasterData::FinalizeAndSend(SBroadcastPeer &peer, const char *packet, unsigned __int64 size) {
    if (!size || size > peer.encoder.MaxPacketPayloadSize())
        return 0;
    if (!peer.encoder.Initialized())
        return bcastport.Send(peer.addr, packet, size) != 0;
    CTempArray<char, 0> output(kBroadcasterMTU);
    unsigned __int64 outsize = kBroadcasterMTU;
    return peer.encoder.Encode(output.Get(), outsize, packet, size) && bcastport.Send(peer.addr, output.Get(), outsize);
}
}

namespace NRadEngine {
namespace {
unsigned short CheckSum(SPacketHeader header, const char *data, unsigned __int64 size) {
    header.checksum = 0;
    const unsigned short *words = reinterpret_cast<const unsigned short *>(&header);
    unsigned short sum = 0;
    for (unsigned __int64 i = 0; i < sizeof(SPacketHeader) / sizeof(unsigned short); ++i)
        sum ^= words[i];
    for (unsigned __int64 i = 0; i < size; ++i)
        sum ^= (unsigned short)data[i] << ((i & 1) << 3);
    header.checksum = sum;
    return header.checksum;
}
}
unsigned int SBroadcasterData::SendReliable(SBroadcastPeer &peer) {
    ConsumeAcknowledgedReliable(peer);
    PackReliable(peer);
    unsigned int sent = 0;
    char *begin = peer.reliablepackets.GetString();
    char *end = begin + peer.reliablepackets.Used();
    char *cur = begin;
    while (cur != end) {
        SPacketInfo *info = reinterpret_cast<SPacketInfo *>(cur);
        cur += sizeof(SPacketInfo);
        const unsigned __int64 size = info->size - sizeof(SPacketInfo);
        const unsigned int first = info->elapsed == 0xffffffff;
        const unsigned int overflow = info->elapsed + sendelapsed > 0xfffffffe;
        if (first || overflow || info->elapsed > kBroadcasterReliableMaxDelay ||
            (float)info->elapsed * 0.001f > peer.ping * kBroadcasterReliablePingPercent * 0.01f) {
            if (first)
                info->totalelapsed = 0;
            SPacketHeader *header = reinterpret_cast<SPacketHeader *>(cur);
            if (CMath::ModLT<unsigned int>(header->frame, (unsigned int)peer.reliableack, kNeverFrame))
                break;
            FillAcknowledgments(peer, *header);
            header->srcid = peer.intid;
            header->dstid = peer.extid;
            header->checksum = CheckSum(*header, cur + sizeof(SPacketHeader), size - sizeof(SPacketHeader));
            if (first && (peer.pingmsg == kNeverFrame || !peer.pingrel)) {
                peer.pingmsg = header->frame;
                peer.pingrel = 1;
                peer.pingtime = timer.DeltaMicroSeconds();
            }
            if (FinalizeAndSend(peer, cur, size)) {
                info->elapsed = 0;
                sent = 1;
                if (owner->StatisticsEnabled())
                    StatsRecordSent(peer.key, 1, info->messages, size, info->origsize);
            }
        } else {
            info->elapsed += (unsigned int)sendelapsed;
            info->totalelapsed += (unsigned int)sendelapsed;
            if (info->totalelapsed > (unsigned int)kBroadcasterReliableTimeout) {
                peer.addr = CSysNet::SAddress::kInvalid;
                break;
            }
        }
        cur += size;
    }
    return sent;
}
}

namespace NRadEngine {
unsigned short SBroadcasterData::EncodeMailboxes(SBroadcastPeer &peer, unsigned __int64 &size) {
    CProfileTimer proftimer;
    proftimer.Save();
    unsigned short count = 0;
    peer.mailencode->BeginFrame();
    while (peer.mailboxheap.HasEntries() && count != 0xffff) {
        const unsigned int idx = peer.mailboxheap.Root().idx;
        const SBroadcastMessage *msg = reinterpret_cast<const SBroadcastMessage *>(pendingdata.Get() + idx);
        peer.mailboxheap.Dequeue();
        if (msg->type == kEmptySymbol)
            continue;
        SMailboxHeapItem item;
        item.idx = idx;
        item.mb = msg->dst;
        peer.sortmailheap.Enqueue(item);
        ++count;
    }
    while (peer.sortmailheap.HasEntries()) {
        const unsigned int idx = peer.sortmailheap.Root().idx;
        SBroadcastMessage *msg = reinterpret_cast<SBroadcastMessage *>(pendingdata.Get() + idx);
        const unsigned __int64 dataidx = idx + sizeof(SBroadcastMessage);
        peer.mailencode->Encode(msg->type, msg->dst, pendingdata.Get() + dataidx, msg->size);
        if (msg->type == SBroadcasterPingUpdate::TypeId()) {
            peer.pingmsg = peer.mailboxidxsend;
            peer.pingrel = 0;
            peer.pingtime = timer.DeltaMicroSeconds();
        }
        size += (unsigned __int64)msg->size + 16;
        msg->type = kEmptySymbol;
        peer.sortmailheap.Dequeue();
    }
    peer.mailencode->EndFrame();
    perfencode += proftimer.DeltaAsMicroSeconds();
    return count;
}
}

namespace NRadEngine {
unsigned int SBroadcasterData::SendMailboxes(SBroadcastPeer &peer) {
    const unsigned __int64 maxsize = peer.encoder.MaxPacketPayloadSize();
    CTempArray<char, 0> output(maxsize);
    char *packet = output.Get();
    char *cur = packet;
    unsigned __int64 origsize = 0;
    const unsigned __int64 messages = EncodeMailboxes(peer, origsize);
    if (!messages)
        return 0;
    const unsigned __int64 datasize = peer.mailencode->EncodedBytes();
    const char *encoded = peer.mailencode->EncodedData();
    unsigned __int64 headersize = sizeof(SPacketHeader);
    SPacketHeader *header = reinterpret_cast<SPacketHeader *>(cur);
    cur += sizeof(SPacketHeader);
    header->reliable = 0;
    header->encoded = peer.mailencode->UseEnc() ? 1 : 0;
    header->hasconnect = 0;
    header->fragmented = headersize + datasize > maxsize;
    header->frame = peer.mailboxidxsend;
    peer.mailboxidxsend = peer.mailboxidxsend + 1;
    FillAcknowledgments(peer, *header);
    if (peer.mailboxidxsend == kNeverFrame)
        peer.mailboxidxsend = 0;
    unsigned __int64 sentsize = 0;
    if (header->fragmented) {
        SPacketFragment *fragment = reinterpret_cast<SPacketFragment *>(cur);
        cur += sizeof(SPacketFragment);
        headersize += sizeof(SPacketFragment);
        unsigned __int64 fragsize = maxsize - headersize;
        const unsigned __int64 pcount = (datasize + fragsize - 1) / fragsize;
        fragment->maxidx = (unsigned short)(pcount - 1);
        for (unsigned __int64 i = 0; i < pcount; ++i) {
            fragment->idx = (unsigned short)i;
            const unsigned __int64 offset = fragsize * fragment->idx;
            if (fragment->idx == fragment->maxidx)
                fragsize = datasize - offset;
            const unsigned __int64 packetsize = headersize + fragsize;
            sentsize += packetsize;
            origsize += headersize;
            CMemory::Copy(cur, encoded + offset, fragsize);
            header->srcid = peer.intid;
            header->dstid = peer.extid;
            header->checksum = CheckSum(*header, packet + sizeof(SPacketHeader), packetsize - sizeof(SPacketHeader));
            FinalizeAndSend(peer, packet, packetsize);
        }
    } else {
        const unsigned __int64 packetsize = headersize + datasize;
        sentsize += packetsize;
        origsize += headersize;
        CMemory::Copy(cur, encoded, datasize);
        header->srcid = peer.intid;
        header->dstid = peer.extid;
        header->checksum = CheckSum(*header, packet + sizeof(SPacketHeader), packetsize - sizeof(SPacketHeader));
        FinalizeAndSend(peer, packet, packetsize);
    }
    if (owner->StatisticsEnabled())
        StatsRecordSent(peer.key, 0, messages, sentsize, origsize);
    return 1;
}
}

namespace NRadEngine {
void SBroadcasterData::Send() {
    const unsigned __int64 now = timer.DeltaMicroSeconds();
    for (unsigned __int64 i = peers.Next((unsigned __int64)-1); i != (unsigned __int64)-1; i = peers.Next(i)) {
        SBroadcastPeer &peer = peers.ItemAtIndex(i);
        if (peer.addr == CSysNet::SAddress::kInvalid || peer.addr == CSysNet::SAddress::kUnknown)
            continue;
        const float bytes = (float)sendelapsed * 0.000001f * 125.0f;
        for (unsigned __int64 j = peer.bandwidth.Next((unsigned __int64)-1); j != (unsigned __int64)-1; j = peer.bandwidth.Next(j)) {
            SBandwidthPool &pool = peer.bandwidth.ItemAtIndex(j);
            pool.pool += bytes * pool.kbps;
        }
        unsigned int sent = SendMailboxes(peer);
        sent |= SendReliable(peer);
        if (!peer.connected || sent) {
            peer.lastsendtime = now;
            peer.forcesendack = 0;
        }
    }
}
}

namespace NRadEngine {
void SBroadcasterData::DefragmentOutgoing() {
    if (!pendingdata.Used())
        return;
    char *begin = pendingdata.Get();
    char *end = begin + pendingdata.Used();
    char *read = begin;
    char *write = begin;
    while (read < end) {
        SBroadcastMessage *msg = reinterpret_cast<SBroadcastMessage *>(read);
        const unsigned __int64 size = msg->size + sizeof(SBroadcastMessage);
        const unsigned int self = msg->peer == SPeer::kSelf;
        if (msg->type != kEmptySymbol && (self || peers.Resolve(msg->peer.idx))) {
            if (write != read) {
                if (self && msg->dst != (unsigned __int64)-1) {
                    unsigned int existed = 0;
                    unsigned int &mb = selfmailboxes.FindOrCreate(msg->dst, &existed);
                    mb = (unsigned int)(write - begin);
                }
                CMemory::Move(write, read, size);
            }
            write += size;
        }
        read += size;
    }
    pendingdata.SetUsed(write - begin, 0);
}
}

namespace NRadEngine {
void SBroadcasterData::ReceivePending(SBroadcastPeer &peer, unsigned int reliable) {
    CHashTable<unsigned int, unsigned __int64, &CastHashKey<unsigned __int64>> &packets = reliable ? peer.incomingreli : peer.incomingmail;
    for (;;) {
        const unsigned __int64 idx = packets.Find(PairKey(reliable ? peer.reliableidxrcvd : peer.mailboxidxrcvd, 0));
        if (idx == (unsigned __int64)-1)
            return;
        const CHashTable<unsigned int, unsigned __int64, &CastHashKey<unsigned __int64>> &indices = reliable ? peer.incomingreli : peer.incomingmail;
        const unsigned int offset = indices.ItemAtIndex(idx);
        SPacketInfo *info = reinterpret_cast<SPacketInfo *>(&peer.incomingpackets[offset]);
        SPacketHeader *header = reinterpret_cast<SPacketHeader *>(info + 1);
        if (header->fragmented) {
            const SPacketFragment *fragment = reinterpret_cast<const SPacketFragment *>(header + 1);
            for (unsigned int i = 1; i < fragment->maxidx + 1u; ++i) {
                if (!packets.Exists(PairKey(reliable ? peer.reliableidxrcvd : peer.mailboxidxrcvd, i)))
                    return;
            }
        }
        if (!header->reliable && header->encoded && !peer.maildecode->UseEnc())
            return;
        if (!Decode(peer, reinterpret_cast<char *>(header), info->size - sizeof(SPacketInfo)))
            return;
    }
}
}

namespace NRadEngine {
void SBroadcasterData::PrepareDecodePacket(SBroadcastPeer &peer, char *data, unsigned __int64 size) {
    SPacketHeader *header = reinterpret_cast<SPacketHeader *>(data);
    const char *payload = data + 8;
    unsigned __int64 payloadsize = size - 8;
    if (header->fragmented) {
        payload += 4;
        payloadsize -= 4;
    }
    if (owner->StatisticsEnabled()) {
        StatsRecordReceivedHeader(peer.key, header->reliable, payload - data);
    }
    CMessageDecoder *decoder = header->reliable ? peer.relidecode : peer.maildecode;
    decoder->PrepareData(payload, payloadsize);
    header->frame = 0x3ff;
}
}

namespace NRadEngine {
unsigned int SBroadcasterData::Decode(SBroadcastPeer &peer, char *packet, unsigned __int64 size) {
    CProfileTimer proftimer;
    proftimer.Save();
    const SPacketHeader *header = reinterpret_cast<const SPacketHeader *>(packet);
    const SPacketFragment *fragment = reinterpret_cast<const SPacketFragment *>(header + 1);
    CMessageDecoder *decoder = header->reliable ? peer.relidecode : peer.maildecode;
    if (!header->reliable && header->encoded && !decoder->UseEnc()) {
        SavePacket(peer, packet, size);
        return 0;
    }
    if (header->encoded != decoder->UseEnc()) {
        if (infologgingenabled)
            Log(MakeTStrPrintF<512>("Discarding %s packet because it %s compressed but we were expecting %s messages", header->reliable ? "reliable" : "mailbox",
                                    header->encoded ? "was" : "wasn't", decoder->UseEnc() ? "compressed" : "uncompressed")
                    .Ascii());
        return 0;
    }
    const unsigned int frame = header->frame;
    RAD_ASSERT(header->reliable == false || frame == peer.reliableidxrcvd);
    decoder->BeginFrame();
    if (header->fragmented) {
        const CHashTable<unsigned int, unsigned __int64, &CastHashKey<unsigned __int64>> &packets = header->reliable ? peer.incomingreli : peer.incomingmail;
        for (unsigned int i = 0; i < fragment->maxidx + 1u; ++i) {
            if (i == fragment->idx) {
                PrepareDecodePacket(peer, packet, size);
            } else {
                const unsigned int offset = *packets.Resolve(PairKey(frame, i));
                SPacketInfo *info = reinterpret_cast<SPacketInfo *>(&peer.incomingpackets[offset]);
                PrepareDecodePacket(peer, reinterpret_cast<char *>(info + 1), info->size - sizeof(SPacketInfo));
            }
        }
    } else {
        PrepareDecodePacket(peer, packet, size);
    }
    unsigned int decoded = 1;
    while (!decoder->Done()) {
        CMessageDecoder::SMessage msg;
        const __int64 result = decoder->Decode(header->reliable, msg);
        if (result == 1) {
            unsigned int keep = 1;
            if (owner->StatisticsEnabled())
                StatsRecordReceived(peer.key, msg.dst, msg.size);
            if (!header->reliable) {
                const unsigned __int64 found = peer.decodedmailitems.Find(msg.dst);
                if (found != (unsigned __int64)-1) {
                    const unsigned int &offset = peer.decodedmailitems.ItemAtIndex(found);
                    SDecodedHeader *prev = reinterpret_cast<SDecodedHeader *>(&peer.decodedmessages[offset]);
                    keep = CMath::ModLT<unsigned int>(prev->frame, frame, kNeverFrame);
                    if (keep)
                        prev->frame = kNeverFrame;
                }
            }
            if (keep) {
                const unsigned __int64 idx = peer.decodedmessages.Used();
                peer.decodedmessages.Grow((const char *)0, msg.size + sizeof(SDecodedHeader));
                SDecodedHeader *dh = reinterpret_cast<SDecodedHeader *>(peer.decodedmessages.GetString() + idx);
                dh->dst = msg.dst;
                dh->type = CSymbol64(msg.type);
                dh->frame = (unsigned short)frame;
                dh->size = (unsigned int)msg.size;
                CMemory::Copy(dh + 1, msg.data, msg.size);
                if (!header->reliable)
                    peer.decodedmailitems.FindOrCreate(msg.dst) = (unsigned int)idx;
                if (CSymbol64(msg.type) == SBroadcasterEnableCompressionEvent_1::TypeId()) {
                    peer.relidecode->SetUseEnc(1);
                    peer.maildecode->SetUseEnc(1);
                }
                if (CSymbol64(msg.type) == SBroadcasterEnableCompressionEvent_0::TypeId()) {
                    peer.relidecode->SetUseEnc(1);
                    peer.maildecode->SetUseEnc(1);
                }
            }
        } else if (result) {
            RAD_ASSERT(header->reliable == false);
            if (owner->StatisticsEnabled())
                StatsRecordDecodeFailure(peer.key);
        }
    }
    decoder->EndFrame();
    perfdecode += proftimer.DeltaAsMicroSeconds();
    if (decoded)
        Acknowledge(header->reliable, peer, frame);
    return decoded;
}
}

namespace NRadEngine {
void SBroadcasterData::SavePacket(SBroadcastPeer &peer, char *packet, unsigned __int64 size) {
    const SPacketHeader *header = reinterpret_cast<const SPacketHeader *>(packet);
    const SPacketFragment *fragment = reinterpret_cast<const SPacketFragment *>(header + 1);
    CHashTable<unsigned int, unsigned __int64, &CastHashKey<unsigned __int64>> &packets = header->reliable ? peer.incomingreli : peer.incomingmail;
    const unsigned __int64 idx = peer.incomingpackets.Used();
    peer.incomingpackets.Grow((const char *)0, size + sizeof(SPacketInfo));
    char *output = &peer.incomingpackets[idx];
    SPacketInfo *info = reinterpret_cast<SPacketInfo *>(output);
    output += sizeof(SPacketInfo);
    info->messages = 0;
    info->elapsed = 0;
    info->size = (unsigned short)(size + sizeof(SPacketInfo));
    CMemory::Copy(output, packet, size);
    const unsigned int fragidx = header->fragmented ? fragment->idx : 0;
    packets.FindOrCreate(PairKey(header->frame, fragidx)) = (unsigned int)idx;
}
}

namespace NRadEngine {
void SBroadcasterData::ReceiveFragment(SBroadcastPeer &peer, char *packet, unsigned __int64 size) {
    const SPacketHeader *header = reinterpret_cast<const SPacketHeader *>(packet);
    const SPacketFragment *fragment = reinterpret_cast<const SPacketFragment *>(header + 1);
    CHashTable<unsigned int, unsigned __int64, &CastHashKey<unsigned __int64>> &packets = header->reliable ? peer.incomingreli : peer.incomingmail;
    for (unsigned int i = 0; i < fragment->maxidx + 1u; ++i) {
        if (i == fragment->idx)
            continue;
        if (!packets.Exists(PairKey(header->frame, i))) {
            SavePacket(peer, packet, size);
            return;
        }
    }
    if (header->frame == (header->reliable ? peer.reliableidxrcvd : peer.mailboxidxrcvd)) {
        if (Decode(peer, packet, size))
            ReceivePending(peer, header->reliable);
    } else {
        SavePacket(peer, packet, size);
    }
}
}

namespace NRadEngine {
unsigned int SBroadcasterData::ReceiveFromPeer(SBroadcastPeer &peer, char *packet, unsigned __int64 size) {
    if (!packet || !size)
        return 0;
    const SPacketHeader *header = reinterpret_cast<const SPacketHeader *>(packet);
    if (header->dstid != 255 && header->dstid != peer.intid)
        return 0;
    if (peer.extid == 255)
        peer.extid = header->srcid;
    else if (peer.extid != header->srcid)
        return 0;
    if (!peer.disconnectsent)
        peer.lastrcvdtime = lastrcvdtime;
    const SPacketFragment *fragment = reinterpret_cast<const SPacketFragment *>(header + 1);
    StatsRecordReceivedPacket(peer.key, header->reliable, size);
    RAD_ASSERT(header->reliack != kNeverFrame);
    if (peer.pingmsg != kNeverFrame) {
        if (peer.pingrel ? CMath::ModGT<unsigned int>(header->reliack, peer.pingmsg, kNeverFrame)
                         : header->mailack != kNeverFrame && CMath::ModGE<unsigned int>(header->mailack, peer.pingmsg, kNeverFrame)) {
            const float s = (float)(timer.DeltaMicroSeconds() - peer.pingtime) * 0.001f;
            peer.ping = CMath::Lerp(pingspring, peer.ping, s);
            peer.pingmsg = kNeverFrame;
        }
    }
    if (peer.disconnectmsg != kNeverFrame) {
        RAD_ASSERT(peer.disconnectsent);
        if (CMath::ModGT<unsigned int>(header->reliack, peer.disconnectmsg, kNeverFrame))
            peer.disconnectacknowledged = 1;
    }
    if (peer.reliableack == kNeverFrame || CMath::ModGT<unsigned int>(header->reliack, (unsigned int)peer.reliableack, kNeverFrame))
        peer.reliableack = header->reliack;
    if (header->frame == kNeverFrame || size == sizeof(SPacketHeader))
        return 1;
    if (peer.disconnectpending || peer.disconnectreceived)
        return 1;
    const unsigned int fragidx = header->fragmented ? fragment->idx : 0;
    const unsigned __int64 key = PairKey(header->frame, fragidx);
    const CHashTable<unsigned int, unsigned __int64, &CastHashKey<unsigned __int64>> &packets = header->reliable ? peer.incomingreli : peer.incomingmail;
    if (packets.Exists(key))
        return 1;
    if (CMath::ModLT<unsigned __int64>(header->frame, header->reliable ? peer.reliableidxrcvd : peer.mailboxidxrcvd, kNeverFrame))
        return 1;
    decodepeer = peer.key;
    decodeframe = header->frame;
    if (header->fragmented) {
        ReceiveFragment(peer, packet, size);
    } else if (header->frame == (header->reliable ? peer.reliableidxrcvd : peer.mailboxidxrcvd)) {
        if (Decode(peer, packet, size))
            ReceivePending(peer, header->reliable);
    } else if (CMath::ModGT<unsigned __int64>(header->frame, header->reliable ? peer.reliableidxrcvd : peer.mailboxidxrcvd, kNeverFrame)) {
        SavePacket(peer, packet, size);
    }
    if (!header->reliable) {
        while (CMath::ModGT<unsigned __int64>(decodeframe, peer.mailboxidxrcvd + kBroadcasterMailboxMaxDelay, kNeverFrame)) {
            if (infologgingenabled)
                Log(MakeTStrPrintF<512>("Lost mailbox message %u", peer.mailboxidxrcvd).Ascii());
            peer.mailboxackcnt = 0;
            peer.mailboxidxrcvd = CMath::ModAdd<unsigned __int64>(peer.mailboxidxrcvd, 1, kNeverFrame);
            ReceivePending(peer, 0);
        }
    }
    return 1;
}
}

namespace NRadEngine {
void SBroadcasterData::InvokeListeners(CSymbol64 type, unsigned __int64 dst, SPeer peer, const void *buf, unsigned __int64 size) {
    if (peer != SPeer::kSelf) {
        const SBroadcastPeer *p = peers.Resolve(peer.idx);
        if (!p)
            return;
        if (p->connected ? type == SBroadcasterConnectEvent::TypeId()
                         : type != SBroadcasterConnectEvent::TypeId() && type != SBroadcasterConnectFailedEvent::TypeId() && type != SBroadcasterDisconnectEvent::TypeId())
            return;
    }
    const unsigned __int64 idx = listenidx.Find(type);
    if (idx == (unsigned __int64)-1)
        return;
    if (MsgReliable(type) ? reliableloggingenabled : mailboxloggingenabled) {
        const char *str;
        const char *msgname = MsgName(type, str) ? str : MakeTStrPrintF<512>("0x%llx", type).Ascii();
        Log(MakeTStrPrintF<512>("%s: Receive %s (%llu bytes) from Peer %llu %s", name.Ascii(), msgname, size, peer, owner->PeerDisplayName(peer)).Ascii());
    }
    CTempArray<char, 0> data(size);
    CMemory::Copy(data.Get(), buf, size);
    CProfileTimer proftimer;
    proftimer.Save();
    unsigned short i = listenidx.ItemAtIndex(idx);
    const unsigned int prev = ineventdispatch;
    ineventdispatch = 1;
    for (; i != 0xffff; i = listeners[i].next) {
        SBroadcastListener &listener = listeners[i];
        if (!listener.removepending)
            listener.px(data.Get(), size, dst, peer);
    }
    ineventdispatch = prev;
    const unsigned __int64 elapsed = proftimer.DeltaAsMicroSeconds();
    perflisten += elapsed;
    perfreceive -= elapsed;
}
}

namespace NRadEngine {
inline void SBroadcasterData::CleanupListeners() {
    RAD_ASSERT(ineventdispatch == false);
    for (unsigned short i = 0; i < listeners.Used(); ++i) {
        if (listeners[i].removepending)
            owner->Unlisten(i);
    }
}
}

namespace NRadEngine {
void SBroadcasterData::DispatchSelfEvents() {
    unsigned __int64 offset = 0;
    while (offset < pendingdata.Used()) {
        do {
            SBroadcastMessage *msg = reinterpret_cast<SBroadcastMessage *>(pendingdata.Get() + offset);
            const unsigned __int64 size = msg->size + sizeof(SBroadcastMessage);
            if (msg->peer == SPeer::kSelf) {
                const unsigned int reliable = msg->dst == (unsigned __int64)-1;
                if (owner->StatisticsEnabled())
                    StatsRecordSent(SPeer::kSelf, reliable, 1, msg->size, msg->size);
                if (reliable) {
                    const CSymbol64 type = msg->type;
                    msg->type = kEmptySymbol;
                    InvokeListeners(type, msg->dst, msg->peer, msg + 1, msg->size);
                } else {
                    SBroadcastHeapItem item;
                    item.idx = (unsigned int)offset;
                    item.pri = msg->pri;
                    item.tpri = msg->tpri;
                    selfmsgpri.Enqueue(item);
                }
            }
            offset += size;
        } while (offset < pendingdata.Used());
        while (selfmsgpri.HasEntries()) {
            const SBroadcastHeapItem item = selfmsgpri.Dequeue();
            SBroadcastMessage *msg = reinterpret_cast<SBroadcastMessage *>(pendingdata.Get() + item.idx);
            const CSymbol64 type = msg->type;
            msg->type = kEmptySymbol;
            InvokeListeners(type, msg->dst, msg->peer, msg + 1, msg->size);
        }
    }
    selfmailboxes.DiscardAll();
}
}

namespace NRadEngine {
void SBroadcasterData::DispatchEvents(SBroadcastPeer &peer) {
    const char *cursor = peer.decodedmessages.Get();
    const char *end = cursor + peer.decodedmessages.Used();
    while (cursor < end) {
        const SDecodedHeader *header = reinterpret_cast<const SDecodedHeader *>(cursor);
        cursor += sizeof(SDecodedHeader) + header->size;
        if (header->frame != 0x3ff) {
            InvokeListeners(header->type, header->dst, peer.key, header + 1, header->size);
        }
    }
    peer.decodedmessages.RemoveAll();
    peer.decodedmailitems.DiscardAll();
}
}

namespace NRadEngine {
void SBroadcasterData::DefragmentIncoming(SBroadcastPeer &peer) {
    if (!peer.incomingpackets.Used())
        return;
    peer.incomingreli.DiscardAll();
    peer.incomingmail.DiscardAll();
    char *begin = peer.incomingpackets.GetString();
    char *end = begin + peer.incomingpackets.Used();
    char *read = begin;
    char *write = begin;
    while (read < end) {
        const SPacketInfo *info = reinterpret_cast<const SPacketInfo *>(read);
        const SPacketHeader *header = reinterpret_cast<const SPacketHeader *>(info + 1);
        const SPacketFragment *fragment = reinterpret_cast<const SPacketFragment *>(header + 1);
        const unsigned __int64 size = info->size;
        CHashTable<unsigned int, unsigned __int64, &CastHashKey<unsigned __int64>> &packets = header->reliable ? peer.incomingreli : peer.incomingmail;
        const unsigned __int64 key = PairKey(header->frame, header->fragmented ? fragment->idx : 0);
        if (header->frame != kNeverFrame &&
            CMath::ModGE<unsigned __int64>(header->frame, header->reliable ? peer.reliableidxrcvd : peer.mailboxidxrcvd, kNeverFrame)) {
            if (write != read)
                CMemory::Move(write, read, size);
            packets.FindOrCreate(key) = (unsigned int)(write - begin);
            write += size;
        }
        read += size;
    }
    peer.incomingpackets.SetUsed(write - begin, 0);
}
}
namespace NRadEngine {
inline SBroadcasterData::SDefragmentTask::SDefragmentTask(SBroadcasterData *data, CMsgHistory **h, unsigned int encoders) : group(), hist(h), index(0) {
    if (h) {
        unsigned __int64 count = 0;
        for (SBroadcastPeer &peer : data->peers) {
            h[count++] = encoders ? static_cast<CMsgHistory *>(peer.reliencode) : peer.relidecode;
            h[count++] = encoders ? static_cast<CMsgHistory *>(peer.mailencode) : peer.maildecode;
        }
        CGlobal<CTaskScheduler>::Instance()->MapAsync(*this, &group, &index, (unsigned int)count, 1, encoders ? "Defragment Encoders" : "Defragment Decoders", 0x8000ffff);
    }
}
}

namespace NRadEngine {
inline SBroadcasterData::SDefragmentTask::~SDefragmentTask() {
    if (hist) {
        CThreadData<CTaskKernel, 0> kernel;
        kernel->SyncOnGroup(&group, eTaskGroupSyncGroupOnly, "Defragment Sync");
    }
}
}
inline void NRadEngine::SBroadcasterData::SDefragmentTask::Main(unsigned __int64 i) { hist[i]->Defragment(); }

namespace NRadEngine {
void SBroadcasterData::Receive() {
    unsigned __int64 packetsize;
    CSysNet::SAddress addr(CSysNet::SAddress::eInvalid);
    char *packet;
    while (bcastport.Receive(addr, packet, packetsize)) {
        unsigned int handled = 0;
        if (packetsize == sizeof(SRawEvent)) {
            SRawEvent *evt = reinterpret_cast<SRawEvent *>(packet);
            if (evt->evt == RAD_SYM("raw_ping_request")) {
                evt->evt = RAD_SYM("raw_ping_acknowledge");
                bcastport.Send(addr, evt, sizeof(SRawEvent));
                handled = 1;
            } else if (evt->evt == RAD_SYM("raw_ping_acknowledge")) {
                for (unsigned __int64 i = 0; i < rawpings.Used(); ++i) {
                    if (rawpings[i].uniqueid == evt->dat) {
                        SPendingPing pendingping = rawpings[i];
                        rawpings.Remove(i, 1);
                        const unsigned int prev = ineventdispatch;
                        ineventdispatch = 1;
                        pendingping.Success();
                        ineventdispatch = prev;
                        handled = 1;
                        break;
                    }
                }
            }
        }
        if (handled)
            continue;
        unsigned int createnew = config.True(1);
        for (SBroadcastPeer &peer : peers) {
            if (peer.addr == addr) {
                if (!packet) {
                    peer.addr = CSysNet::SAddress::kInvalid;
                    continue;
                }
            } else if (!packet || peer.addr != CSysNet::SAddress::kUnknown) {
                continue;
            }
            unsigned __int64 decodedsize = kBroadcasterMTU;
            CTempArray<char, 0> decoded(kBroadcasterMTU);
            if (peer.encoder.Initialized()) {
                if (!peer.decoder.Decode(decoded.Get(), decodedsize, packet, packetsize))
                    continue;
                if (peer.addr == CSysNet::SAddress::kUnknown)
                    CSysNet::HostNamePort(peer.addr = addr, peer.displayname.Ascii(), peer.displayname.Size(), config.False(2));
                packet = decoded.Get();
                packetsize = decodedsize;
            }
            if (ReceiveFromPeer(peer, packet, packetsize))
                createnew = 0;
        }
        if (createnew && packet) {
            SPeer newpeer = CreatePeer(addr);
            if (SBroadcastPeer *p = peers.Resolve(newpeer.idx)) {
                if (ReceiveFromPeer(*p, packet, packetsize)) {
                    const unsigned int prev = ineventdispatch;
                    ineventdispatch = 1;
                    DispatchEvents(*p);
                    ineventdispatch = prev;
                    CleanupListeners();
                } else {
                    DestroyPeer(*p);
                }
            }
        }
    }
    for (SBroadcastPeer &p : peers)
        DefragmentIncoming(p);
}
}

namespace NRadEngine {
void SBroadcasterData::DispatchEvents() {
    if (suspendevents)
        return;
    const unsigned int prev = ineventdispatch;
    ineventdispatch = 1;
    DispatchSelfEvents();
    for (SBroadcastPeer &peer : peers)
        DispatchEvents(peer);
    ineventdispatch = prev;
    CleanupListeners();
}
}

namespace NRadEngine {
void SBroadcasterData::DestroyPeer(SBroadcastPeer &peer) {
    dstrenc.Grow(peer.reliencode);
    dstrenc.Grow(peer.mailencode);
    dstrdec.Grow(peer.relidecode);
    dstrdec.Grow(peer.maildecode);
    peers.Destroy(peer.key);
}
}

namespace NRadEngine {
void SBroadcasterData::DestroyPeer(unsigned __int64 idx) {
    SBroadcastPeer &peer = peers.ItemAtIndex(idx);
    if (peer.connectpending || peer.introducepending) {
        SBroadcasterConnectFailedEvent evt;
        InvokeListeners(SBroadcasterConnectFailedEvent::TypeId(), (unsigned __int64)-1, peer.key, &evt, sizeof(evt));
    } else if (peer.connected && !peer.disconnectreceived) {
        SBroadcasterDisconnectEvent evt;
        InvokeListeners(SBroadcasterDisconnectEvent::TypeId(), (unsigned __int64)-1, peer.key, &evt, sizeof(evt));
    }
    DestroyPeer(peer);
}
}

namespace NRadEngine {
void SBroadcasterData::DestroyExpiredStreams() {
    CAllocatorSelect memsel(alloc);
    for (CMessageDecoder *decoder : dstrdec)
        RAD_DELETE(decoder);
    for (CMessageEncoder *encoder : dstrenc)
        RAD_DELETE(encoder);
    dstrdec.RemoveAll();
    dstrenc.RemoveAll();
}
}

namespace NRadEngine {
void SBroadcasterData::CleanupPings() {
    const unsigned __int64 tick = CSysTime::GetTick();
    for (unsigned __int64 i = 0; i < rawpings.Used(); ++i) {
        const unsigned __int64 timesent = rawpings[i].timesent;
        if (tick < timesent || tick >= timesent + rawpings[i].timeout) {
            SPendingPing ping(rawpings[i]);
            rawpings.Remove(i--, 1);
            const unsigned int prev = ineventdispatch;
            ineventdispatch = 1;
            ping.TimeOut();
            ineventdispatch = prev;
        }
    }
}
}

namespace NRadEngine {
void SBroadcasterData::CleanupPeers() {
    unsigned __int64 next;
    for (unsigned __int64 i = peers.Next((unsigned __int64)-1); i != (unsigned __int64)-1; i = next) {
        next = peers.Next(i);
        SBroadcastPeer &peer = peers.ItemAtIndex(i);
        const unsigned __int64 elapsed = lastrcvdtime - peer.lastrcvdtime;
        if (peer.addr == CSysNet::SAddress::kInvalid) {
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s: Destroy Peer %llu %s", name.Ascii(), peer.key.idx, peer.displayname.Ascii()); } while (0);
            DestroyPeer(i);
        } else if (peer.disconnectreceived && !peer.forcesendack) {
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s: Destroy Peer %llu %s (disconnect received)", name.Ascii(), peer.key.idx, peer.displayname.Ascii()); } while (0);
            DestroyPeer(i);
        } else if (!peer.connected && !peer.connectpending && !peer.introducepending) {
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s: Destroy Peer %llu %s (no connect received)", name.Ascii(), peer.key.idx, peer.displayname.Ascii()); } while (0);
            DestroyPeer(i);
        } else if (peer.disconnectsent && (peer.disconnectacknowledged || elapsed >= disconnecttimeout)) {
            if (peer.disconnectacknowledged)
                do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s: Destroy Peer %llu %s (disconnect acknowledged)", name.Ascii(), peer.key.idx, peer.displayname.Ascii()); } while (0);
            else
                do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s: Destroy Peer %llu %s (disconnect timeout)", name.Ascii(), peer.key.idx, peer.displayname.Ascii()); } while (0);
            DestroyPeer(i);
        } else if ((peer.connectpending || peer.introducepending) && elapsed >= connecttimeout) {
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s: Destroy Peer %llu %s (connect timeout)", name.Ascii(), peer.key.idx, peer.displayname.Ascii()); } while (0);
            DestroyPeer(i);
        } else if (peer.maildecode->RecovWaiting() >= (float)decodefailtimeout * 0.000001f) {
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s: Disconnect Peer %llu %s (decode recovery timeout)", name.Ascii(), peer.key.idx, peer.displayname.Ascii()); } while (0);
            owner->Disconnect(peer.key);
        } else if (elapsed >= timeout) {
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s: Destroy Peer %llu %s (communication timeout)", name.Ascii(), peer.key.idx, peer.displayname.Ascii()); } while (0);
            DestroyPeer(i);
        } else {
            peer.maildecode->UpdateHealth();
            DefragmentIncoming(peer);
            const float elapsedms = (float)elapsed * 0.001f;
            if (peer.pingmsg != kNeverFrame && peer.ping < elapsedms)
                peer.ping = CMath::Lerp(pingspring, peer.ping, elapsedms);
            if (peer.pingmsg != kNeverFrame && !peer.pingrel) {
                if (timer.DeltaMicroSeconds() - peer.pingtime > kBroadcasterPingWaitTimeout ||
                    CMath::ModLT<unsigned int>((unsigned int)peer.mailboxidxsend, peer.pingmsg, kNeverFrame)) {
                    if (infologgingenabled)
                        Log(MakeTStrPrintF<512>("Ping message expired (was message index %llu, currently on index %llu)", (unsigned __int64)peer.pingmsg, peer.mailboxidxsend).Ascii());
                    peer.pingmsg = kNeverFrame;
                }
            }
        }
    }
}
}

namespace NRadEngine {
SBroadcasterStats *SBroadcasterData::ResolveStats(SPeer peer) {
    if (peer == SPeer::kSelf)
        return &selfstats;
    if (peer == SPeer::kAllPeers)
        return &allpeerstats;
    if (peer == SPeer::kSelfAndAllPeers)
        return &totalstats;
    if (SBroadcastPeer *p = peers.Resolve(peer.idx))
        return &p->stats;
    return 0;
}
}

namespace NRadEngine {
void SBroadcasterData::StatsRecordEnqueue(SPeer peer, unsigned __int64 id, unsigned __int64 bytes) {
    SBroadcasterStats *stats = ResolveStats(peer);
    if (stats) {
        if (id == 0xffffffffffffffff) {
            ++stats->enqueued.reliable;
            stats->enqueued.reliablebytes += bytes;
        } else {
            ++stats->enqueued.mailbox;
            stats->enqueued.mailboxbytes += bytes;
        }
        ++stats->enqueued.totalmsg;
        stats->enqueued.totalbytes += bytes;
    }
    if (peer == SPeer::kSelf) {
        StatsRecordEnqueue(SPeer::kSelfAndAllPeers, id, bytes);
    } else if (peer == SPeer::kAllPeers) {
        StatsRecordEnqueue(SPeer::kSelfAndAllPeers, id, bytes);
    } else if (peer != SPeer::kSelfAndAllPeers) {
        StatsRecordEnqueue(SPeer::kAllPeers, id, bytes);
    }
}
}

namespace NRadEngine {
void SBroadcasterData::StatsRecordSent(SPeer peer, unsigned int reliable, unsigned __int64 messages, unsigned __int64 size, unsigned __int64 msgsize) {
    if (SBroadcasterStats *stats = ResolveStats(peer)) {
        if (reliable) {
            stats->sent.reliable += messages;
            stats->sent.msgreliablebytes += msgsize;
            stats->sent.reliablebytes += size;
            ++stats->sent.reliablepackets;
        } else {
            stats->sent.mailbox += messages;
            stats->sent.msgmailboxbytes += msgsize;
            stats->sent.mailboxbytes += size;
            ++stats->sent.mailboxpackets;
        }
        stats->sent.totalmsg += messages;
        stats->sent.msgtotalbytes += msgsize;
        stats->sent.totalbytes += size;
        ++stats->sent.totalpackets;
    }
    if (peer == SPeer::kSelf)
        StatsRecordSent(SPeer::kSelfAndAllPeers, reliable, messages, size, msgsize);
    else if (peer == SPeer::kAllPeers)
        StatsRecordSent(SPeer::kSelfAndAllPeers, reliable, messages, size, msgsize);
    else if (peer != SPeer::kSelfAndAllPeers)
        StatsRecordSent(SPeer::kAllPeers, reliable, messages, size, msgsize);
}
}

namespace NRadEngine {
void SBroadcasterData::StatsRecordReceivedPacket(SPeer peer, unsigned int reliable, unsigned __int64 size) {
    SBroadcasterStats *stats = ResolveStats(peer);
    if (stats) {
        stats->received.totalbytes += size;
        ++stats->received.totalpackets;
        if (reliable) {
            stats->received.reliablebytes += size;
            ++stats->received.reliablepackets;
        } else {
            stats->received.mailboxbytes += size;
            ++stats->received.mailboxpackets;
        }
    }
    if (peer == SPeer::kSelf) {
        StatsRecordReceivedPacket(SPeer::kSelfAndAllPeers, reliable, size);
    } else if (peer == SPeer::kAllPeers) {
        StatsRecordReceivedPacket(SPeer::kSelfAndAllPeers, reliable, size);
    } else if (peer != SPeer::kSelfAndAllPeers) {
        StatsRecordReceivedPacket(SPeer::kAllPeers, reliable, size);
    }
}
}

namespace NRadEngine {
void SBroadcasterData::StatsRecordReceivedHeader(SPeer peer, unsigned int reliable, unsigned __int64 size) {
    SBroadcasterStats *stats = ResolveStats(peer);
    if (stats) {
        stats->received.msgtotalbytes += size;
        if (reliable) {
            stats->received.msgreliablebytes += size;
        } else {
            stats->received.msgmailboxbytes += size;
        }
    }
    if (peer == SPeer::kSelf) {
        StatsRecordReceivedHeader(SPeer::kSelfAndAllPeers, reliable, size);
    } else if (peer == SPeer::kAllPeers) {
        StatsRecordReceivedHeader(SPeer::kSelfAndAllPeers, reliable, size);
    } else if (peer != SPeer::kSelfAndAllPeers) {
        StatsRecordReceivedHeader(SPeer::kAllPeers, reliable, size);
    }
}
}

namespace NRadEngine {
void SBroadcasterData::StatsRecordReceived(SPeer peer, unsigned __int64 id, unsigned __int64 bytes) {
    SBroadcasterStats *stats = ResolveStats(peer);
    if (stats) {
        if (id == 0xffffffffffffffff) {
            stats->received.msgreliablebytes += bytes;
            ++stats->received.reliable;
        } else {
            stats->received.msgmailboxbytes += bytes;
            ++stats->received.mailbox;
        }
        stats->received.msgtotalbytes += bytes;
        ++stats->received.totalmsg;
    }
    if (peer == SPeer::kSelf) {
        StatsRecordReceived(SPeer::kSelfAndAllPeers, id, bytes);
    } else if (peer == SPeer::kAllPeers) {
        StatsRecordReceived(SPeer::kSelfAndAllPeers, id, bytes);
    } else if (peer != SPeer::kSelfAndAllPeers) {
        StatsRecordReceived(SPeer::kAllPeers, id, bytes);
    }
}
}

namespace NRadEngine {
inline void SBroadcasterData::StatsRecordDecodeFailure(SPeer peer) {
    if (SBroadcasterStats *s = ResolveStats(peer))
        ++s->failcount;
}
}

namespace NRadEngine {
void CBroadcaster::Send(CSymbol64 type, int tpri, const void *item, unsigned __int64 size, const void *buf, unsigned __int64 bsize, SPeer peer, unsigned __int64 dst,
                        float priority, CSymbol64 bwpool) {
    const unsigned int masked = (peer.idx & 0x8000000000000000ull) ? 1 : 0;
    const unsigned int mask = (unsigned int)peer.idx;
    if (peer == SPeer::kInvalidPeer)
        return;
    if (peer == SPeer::kSelfAndAllPeers) {
        Send(type, tpri, item, size, buf, bsize, SPeer::kSelf, dst, priority, bwpool);
        Send(type, tpri, item, size, buf, bsize, SPeer::kAllPeers, dst, priority, bwpool);
        return;
    }
    if (peer == SPeer::kAllPeers) {
        for (unsigned __int64 idx = data->peers.Next((unsigned __int64)-1); idx != (unsigned __int64)-1; idx = data->peers.Next(idx))
            Send(type, tpri, item, size, buf, bsize, SPeer(data->peers.KeyAtIndex(idx)), dst, priority, bwpool);
        return;
    }
    if (peer != SPeer::kSelf && masked) {
        if (PeerType(SPeer::kSelf).True(mask))
            Send(type, tpri, item, size, buf, bsize, SPeer::kSelf, dst, priority, bwpool);
        for (unsigned __int64 idx = data->peers.Next((unsigned __int64)-1); idx != (unsigned __int64)-1; idx = data->peers.Next(idx)) {
            const SPeer key(data->peers.KeyAtIndex(idx));
            if (PeerType(key).True(mask))
                Send(type, tpri, item, size, buf, bsize, key, dst, priority, bwpool);
        }
        return;
    }
    CProfileTimer timer;
    timer.Save();
    CAllocatorSelect memsel(data->alloc);
    if (peer != SPeer::kSelf) {
        if (SBroadcastPeer *p = data->peers.Resolve(peer.idx)) {
            p->forcesendack = 0;
            if (!p->connectpending && !p->connected && type != SBroadcasterConnectEvent::TypeId())
                return;
        }
    }
    const unsigned __int64 memreq = size + bsize + sizeof(SBroadcastMessage);
    const unsigned __int64 idx = data->pendingdata.Used();
    data->pendingdata.Grow((const char *)0, memreq);
    char *begin = data->pendingdata.GetString();
    SBroadcastMessage *msg = reinterpret_cast<SBroadcastMessage *>(begin + idx);
    if (peer == SPeer::kSelf && dst != (unsigned __int64)-1) {
        unsigned int existed = 0;
        unsigned int &mb = data->selfmailboxes.FindOrCreate(dst, &existed);
        if (existed) {
            SBroadcastMessage *cur = reinterpret_cast<SBroadcastMessage *>(begin + mb);
            RAD_ASSERT(cur->dst == dst && cur->peer == SPeer::kSelf);
            cur->type = kEmptySymbol;
        }
        mb = (unsigned int)idx;
    }
    msg->peer = peer;
    msg->time = data->lastsendtime;
    msg->dst = dst;
    msg->type = type;
    msg->size = (unsigned int)(size + bsize);
    msg->frame = data->frame;
    msg->pri = priority;
    msg->tpri = tpri;
    msg->pool = bwpool;
    RAD_ASSERT(msg->frame != kNeverFrame);
    char *pitem = reinterpret_cast<char *>(msg + 1);
    char *pbuf = pitem + size;
    CMemory::Copy(pitem, item, size);
    if (buf && bsize)
        CMemory::Copy(pbuf, buf, bsize);
    if (StatisticsEnabled())
        data->StatsRecordEnqueue(peer, dst, memreq);
    data->perfbroadcast += timer.DeltaAsMicroSeconds();
    if (MsgReliable(type) ? data->reliableloggingenabled : data->mailboxloggingenabled) {
        const char *name;
        data->Log(MakeTStrPrintF<512>("%s: Send %s to Peer %llu %s", data->name.Ascii(),
                                      MsgName(type, name) ? name : MakeTStrPrintF<512>("0x%llx", static_cast<__int64>(type)).Ascii(), peer, PeerDisplayName(peer)).Ascii());
    }
}
}

namespace NRadEngine {
void CBroadcaster::Batch(CSymbol64 type, const void *header, unsigned __int64 headersize, const void *payload, unsigned __int64 payloadsize) {
    ++data->batchcount;
    unsigned __int64 offset = data->batchdata.Used();
    data->batchdata.Grow(static_cast<const char *>(0), headersize + payloadsize + 12);
    char *cursor = data->batchdata.Get() + offset;
    CMemory::Copy(cursor, &type, 8);
    cursor += 8;
    *reinterpret_cast<unsigned int *>(cursor) = static_cast<unsigned int>(headersize + payloadsize);
    cursor += 4;
    CMemory::Copy(cursor, header, headersize);
    cursor += headersize;
    CMemory::Copy(cursor, payload, payloadsize);
}
}

namespace NRadEngine {
unsigned short CBroadcaster::Listen(CSymbol64 type, unsigned int reliable, const CDelegateProxy<void, const void *, unsigned __int64, unsigned __int64, SPeer> &px,
                                    unsigned int prepend) {
    CAllocatorSelect memsel(data->alloc);
    unsigned short at = 0xffff;
    unsigned short *idx = data->listenidx.Resolve(kDeadlist);
    if (idx && *idx != 0xffff) {
        at = *idx;
        *idx = data->listeners[at].next;
    } else {
        at = (unsigned short)data->listeners.Used();
        if (at == 0xffff) {
            RAD_ASSERT(false);
            return 0xffff;
        }
        data->listeners.Grow();
    }
    SBroadcastListener &item = data->listeners[at];
    item.next = 0xffff;
    idx = data->listenidx.Resolve(type);
    if (!idx) {
        idx = &data->listenidx.FindOrCreate(type);
    } else if (prepend) {
        item.next = *idx;
    } else {
        while (*idx != 0xffff)
            idx = &data->listeners[*idx].next;
    }
    *idx = at;
    item.reliable = (unsigned short)reliable;
    item.removepending = 0;
    item.type = type;
    item.px = px;
    return at;
}
}

namespace NRadEngine {
void CBroadcaster::ReceiveLocalEvent(CSymbol64 type, const char *name, const void *buf, unsigned __int64 size) {
    if (data->infologgingenabled)
        data->Log(MakeTStrPrintF<512>("%s: Local event %s", data->name.Ascii(), name).Ascii());
    const unsigned __int64 idx = data->listenidx.Find(type);
    if (idx == (unsigned __int64)-1)
        return;
    const unsigned int prev = data->ineventdispatch;
    data->ineventdispatch = 1;
    for (unsigned short i = data->listenidx.ItemAtIndex(idx); i != 0xffff; i = data->listeners[i].next) {
        SBroadcastListener &listener = data->listeners[i];
        if (!listener.removepending)
            listener.px(buf, size, (unsigned __int64)-1, SPeer::kSelf);
    }
    data->ineventdispatch = prev;
}
}

namespace NRadEngine {
CBroadcaster::CBroadcaster() : data(0) {
    CAllocatorSelect select(&CMemoryContext::System());
    data = RAD_NEW(SBroadcasterData)();
    data->alloc = CMemoryContext::CurrentPtr();
    data->owner = this;
    data->AddInternalListeners();
}
}

namespace NRadEngine {
CBroadcaster::~CBroadcaster() {
    CAllocatorSelect memsel(data->alloc);
    DisconnectAll(0);
    Send((unsigned int)0);
    for (SBroadcastPeer &p : data->peers)
        data->DestroyPeer(p);
    data->DestroyExpiredStreams();
    RAD_DELETE(data);
}
}

namespace NRadEngine {
unsigned int CBroadcaster::Initialize(const char *name, unsigned short port, CFlagsT<unsigned __int64, 1> config, unsigned __int64 retries, unsigned __int64 sendbufsize,
                                      unsigned __int64 recvbufsize, unsigned __int64 relihistsend, unsigned __int64 relihistrecv, unsigned __int64 mailhistsend,
                                      unsigned __int64 mailhistrecv) {
    CAllocatorSelect memsel(data->alloc);
    if (sendbufsize == (unsigned __int64)-1 || sendbufsize == 0)
        sendbufsize = kBroadcasterSendBuffer;
    if (recvbufsize == (unsigned __int64)-1 || recvbufsize == 0)
        recvbufsize = kBroadcasterRecvBuffer;
    if (!data->bcastport.Initialize(port, retries, sendbufsize, recvbufsize)) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "%s: Broadcaster port (%d) initialization failed", name, port); } while (0);
        return 0;
    }
    data->addr = CSysNet::LocalHost(data->bcastport.Port());
    CSysNet::HostNamePort(data->addr, data->displayname.Ascii(), data->displayname.Size(), config.False(2));
    data->name = name;
    data->config = config;
    data->lastrcvdtime = data->lastsendtime = data->timer.DeltaMicroSeconds();
    if (relihistsend)
        data->relihistsend = relihistsend;
    if (relihistrecv)
        data->relihistrecv = relihistrecv;
    if (mailhistsend)
        data->mailhistsend = mailhistsend;
    if (mailhistrecv)
        data->mailhistrecv = mailhistrecv;
    return 1;
}
}

namespace NRadEngine {
unsigned int CBroadcaster::Initialize(const CJson &json, CSymbol64 path) {
    CFlagsT<unsigned __int64, 1> config(0);
    config.SetTo(0x1, json.Boolean(TmpSym(path, "|allow_incoming"), 0));
    config.SetTo(0x2, json.Boolean(TmpSym(path, "|hostname_lookup"), 0));
    config.SetTo(0x4, json.Boolean(TmpSym(path, "|compression|reliable|rel"), 0));
    config.SetTo(0x8, json.Boolean(TmpSym(path, "|compression|reliable|prt"), 0));
    config.SetTo(0x10, json.Boolean(TmpSym(path, "|compression|reliable|xor"), 0));
    config.SetTo(0x20, json.Boolean(TmpSym(path, "|compression|reliable|sub"), 0));
    config.SetTo(0x40, json.Boolean(TmpSym(path, "|compression|reliable|mix"), 0));
    config.SetTo(0x80, json.Boolean(TmpSym(path, "|compression|mailbox|rel"), 0));
    config.SetTo(0x100, json.Boolean(TmpSym(path, "|compression|mailbox|prt"), 0));
    config.SetTo(0x200, json.Boolean(TmpSym(path, "|compression|mailbox|xor"), 0));
    config.SetTo(0x400, json.Boolean(TmpSym(path, "|compression|mailbox|sub"), 0));
    config.SetTo(0x800, json.Boolean(TmpSym(path, "|compression|mailbox|mix"), 0));
    return Initialize(json.TString(TmpSym(path, "|name"), ""), (unsigned short)json.Int(TmpSym(path, "|port"), 0), config, json.Int(TmpSym(path, "|retries"), 0),
                      json.Int(TmpSym(path, "|sendbufsize"), 0), json.Int(TmpSym(path, "|recvbufsize"), 0), json.Int(TmpSym(path, "|history|reliable|outgoing"), 0),
                      json.Int(TmpSym(path, "|history|reliable|incoming"), 0), json.Int(TmpSym(path, "|history|mailbox|outgoing"), 0),
                      json.Int(TmpSym(path, "|history|mailbox|incoming"), 0));
}
}

namespace NRadEngine {
const unsigned __int64 CBroadcaster::kReliable = 0xffffffffffffffffULL;
const SPeer SPeer::kSelf((unsigned __int64)-4);
const SPeer SPeer::kAllPeers((unsigned __int64)-3);
const SPeer SPeer::kSelfAndAllPeers((unsigned __int64)-2);
const SPeer SPeer::kInvalidPeer((unsigned __int64)-1);
}

namespace NRadEngine {
unsigned int CBroadcaster::Initialized() { return CSysNet::ValidAddress(data->addr); }
}

namespace NRadEngine {
SPeer CBroadcaster::Connect(const CSysNet::SAddress &addr, const SPacketEncoderConfig *sendconfig, const SPacketEncoderConfig *recvconfig) {
    SPeer peer = Peer(addr);
    if (peer == SPeer::kSelf)
        return SPeer::kSelf;
    if (addr == CSysNet::SAddress::kUnknown) {
        if (!recvconfig)
            return SPeer::kInvalidPeer;
        SPeer newpeer = data->CreatePeer(addr);
        if (SBroadcastPeer *p = data->peers.Resolve(newpeer.idx)) {
            p->decoder.Initialize(*recvconfig, 1);
            if (sendconfig)
                p->encoder.Initialize(*sendconfig, 0);
            p->connectpending = 1;
            SBroadcasterConnectEvent evt;
            evt.srcaddr = data->addr;
            evt.dstaddr = CSysNet::SXosIpv4SockAddr(addr);
            Broadcast(evt, newpeer, (unsigned __int64)-1, INFINITY, kEmptySymbol);
        }
        return newpeer;
    }
    if (Peer(addr) != SPeer::kInvalidPeer) {
        if (SBroadcastPeer *p = data->peers.Resolve(peer.idx)) {
            if (p->disconnectpending || p->disconnectreceived) {
                p->addr = CSysNet::SAddress::kInvalid;
            } else {
                do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "%s: Connecting to existing peer %s", data->name.Ascii(), p->displayname.Ascii()); } while (0);
                if (sendconfig)
                    p->encoder.Initialize(*sendconfig, 0);
                if (recvconfig)
                    p->decoder.Initialize(*recvconfig, 1);
                return peer;
            }
        }
    }
    CAllocatorSelect memsel(data->alloc);
    SPeer newpeer = SPeer::kInvalidPeer;
    if (CSysNet::ValidAddress(addr)) {
        newpeer = data->CreatePeer(addr);
        if (SBroadcastPeer *p = data->peers.Resolve(newpeer.idx)) {
            if (sendconfig)
                p->encoder.Initialize(*sendconfig, 0);
            if (recvconfig)
                p->decoder.Initialize(*recvconfig, 1);
            p->connectpending = 1;
            SBroadcasterConnectEvent evt;
            evt.srcaddr = data->addr;
            evt.dstaddr = CSysNet::SXosIpv4SockAddr(addr);
            Broadcast(evt, newpeer, (unsigned __int64)-1, INFINITY, kEmptySymbol);
        }
    }
    return newpeer;
}
}

namespace NRadEngine {
void CBroadcaster::Disconnect(SPeer peer) {
    CAllocatorSelect memsel(data->alloc);
    SBroadcastPeer *p = data->peers.Resolve(peer.idx);
    if (!p || p->disconnectpending)
        return;
    if (p->connectpending) {
        DestroyPeer(peer);
        return;
    }
    if (!p->connected)
        return;
    SBroadcasterDisconnectEvent evt;
    Broadcast(evt, peer, (unsigned __int64)-1, 1.0f, kEmptySymbol);
    p->disconnectpending = 1;
}
}

namespace NRadEngine {
void CBroadcaster::DisconnectAll(unsigned int mask) {
    CAllocatorSelect memsel(data->alloc);
    for (unsigned __int64 i = data->peers.Next((unsigned __int64)-1); i != (unsigned __int64)-1; i = data->peers.Next(i)) {
        const SPeer peer(data->peers.KeyAtIndex(i));
        if (!mask || PeerType(peer).True(mask))
            Disconnect(peer);
    }
}
}

namespace NRadEngine {
void CBroadcaster::DestroyPeer(SPeer peer) {
    CAllocatorSelect memsel(data->alloc);
    if (SBroadcastPeer *p = data->peers.Resolve(peer.idx))
        p->addr = CSysNet::SAddress::kInvalid;
}
}

namespace NRadEngine {
unsigned int CBroadcaster::Connected(SPeer peer) const {
    if (peer == SPeer::kSelf || peer == SPeer::kAllPeers || peer == SPeer::kSelfAndAllPeers)
        return 1;
    const SBroadcastPeer *p = data->peers.Resolve(peer.idx);
    return p && p->connected;
}
}

namespace NRadEngine {
SPeer CBroadcaster::NextPeer(SPeer peer) const {
    if (peer == SPeer::kInvalidPeer)
        return SPeer::kSelf;
    const unsigned __int64 idx = data->peers.Next(data->peers.Find(peer.idx));
    return idx == (unsigned __int64)-1 ? SPeer::kInvalidPeer : SPeer(data->peers.KeyAtIndex(idx));
}
}

namespace NRadEngine {
const char *CBroadcaster::PeerDisplayName(SPeer peer) const {
    if (peer == SPeer::kInvalidPeer)
        return "[INVALID PEER ID]";
    if (peer == SPeer::kSelfAndAllPeers)
        return "[EVERYONE]";
    if (peer == SPeer::kAllPeers)
        return "[ALL PEERS]";
    if (peer == SPeer::kSelf)
        return data->displayname.Ascii();
    if (const SBroadcastPeer *p = data->peers.Resolve(peer.idx))
        return p->displayname.Ascii();
    return "[DISCONNECTED ID]";
}
}

namespace NRadEngine {
CSysNet::SAddress CBroadcaster::Address(SPeer peer) const {
    if (peer == SPeer::kSelf)
        return data->addr;
    if (const SBroadcastPeer *p = data->peers.Resolve(peer.idx))
        return p->addr;
    return CSysNet::SAddress::kInvalid;
}
}

namespace NRadEngine {
SPeer CBroadcaster::Peer(const CSysNet::SAddress &addr) const {
    for (SPeer peer = NextPeer(SPeer::kInvalidPeer); peer != SPeer::kInvalidPeer; peer = NextPeer(peer)) {
        const SBroadcastPeer *p = data->peers.Resolve(peer.idx);
        if (p && p->addr == addr)
            return peer;
    }
    return data->addr == addr ? SPeer::kSelf : SPeer::kInvalidPeer;
}
}

namespace NRadEngine {
void CBroadcaster::BroadcastBatch(SPeer peer, float priority, CSymbol64 bwpool) {
    if (data->batchcount == 0)
        return;
    SBroadcasterBatchEvent evt;
    evt.count = data->batchcount;
    Broadcast(evt, data->batchdata.Get(), data->batchdata.Used(), peer, (unsigned __int64)-1, priority, bwpool);
    data->batchcount = 0;
    data->batchdata.RemoveAll();
}
}

namespace NRadEngine {
void CBroadcaster::SendLocalEvent(CSymbol64 type, unsigned int flags, const void *payload, unsigned __int64 size) {
    const char *name;
    ReceiveLocalEvent(type, MsgName(type, name) ? name : MakeTStrPrintF<512>("0x%llx", static_cast<__int64>(type)).Ascii(), payload, size);
}
}

namespace NRadEngine {
void CBroadcaster::Unlisten(unsigned short idx) {
    CAllocatorSelect memsel(data->alloc);
    SBroadcastListener &listener = data->listeners[idx];
    if (data->ineventdispatch) {
        listener.removepending = 1;
        return;
    }
    unsigned short *cur = data->listenidx.Resolve(listener.type);
    if (!cur)
        return;
    while (*cur != idx)
        cur = &data->listeners[*cur].next;
    *cur = listener.next;
    cur = data->listenidx.Resolve(kDeadlist);
    if (!cur) {
        data->listenidx.FindOrCreate(kDeadlist) = idx;
        listener.next = 0xffff;
    } else {
        listener.next = *cur;
        *cur = idx;
    }
    listener.reliable = 0;
    listener.removepending = 0;
    listener.type = kEmptySymbol;
    listener.px = nullptr;
}
}

namespace NRadEngine {
void CBroadcaster::UnlistenAll(void *object) {
    CAllocatorSelect memsel(data->alloc);
    for (unsigned short i = 0; i < data->listeners.Used(); ++i) {
        if (data->listeners[i].px.Instance() == object || (!object && data->listeners[i].px.Instance() != this))
            Unlisten(i);
    }
}
}

namespace NRadEngine {
void CBroadcaster::Send(unsigned int defragment) {
    const unsigned __int64 timestamp = data->timer.DeltaMicroSeconds();
    if ((float)(timestamp - data->lastsendtime) * 0.000001f < data->sendintv)
        return;
    CProfileTimer timer;
    timer.Save();
    CAllocatorSelect memsel(data->alloc);
    CTempArray<CMsgHistory *, 0> hist(data->peers.LiveCount() << 1);
    SBroadcasterData::SDefragmentTask task(data, defragment ? hist.Get() : 0, 0);
    data->frame = data->frame + 1;
    if (data->frame == kNeverFrame)
        data->frame = 0;
    data->sendelapsed = timestamp - data->lastsendtime;
    data->lastsendtime = timestamp;
    data->Prioritize();
    data->Send();
    data->DefragmentOutgoing();
    data->perfsend += timer.DeltaAsMicroSeconds();
}
}

namespace NRadEngine {
void CBroadcaster::Receive(unsigned int defragment) {
    const unsigned __int64 timestamp = data->timer.DeltaMicroSeconds();
    if ((float)(timestamp - data->lastrcvdtime) * 0.000001f < data->recvintv)
        return;
    CProfileTimer timer;
    timer.Save();
    CAllocatorSelect memsel(data->alloc);
    {
        CTempArray<CMsgHistory *, 0> hist(data->peers.LiveCount() << 1);
        SBroadcasterData::SDefragmentTask task(data, defragment ? hist.Get() : 0, 1);
        data->lastrcvdtime = timestamp;
        data->Receive();
    }
    data->DispatchEvents();
    data->CleanupPings();
    data->CleanupPeers();
    data->perfreceive += timer.DeltaAsMicroSeconds();
}
}

namespace NRadEngine {
void CBroadcaster::Update() {
    if (data->bwtimer.DeltaMicroSeconds() > 1000000) ResetStats();
    data->bcastport.Update(INFINITY);
    Receive(1);
    Send(1);
    data->bcastport.Defragment();
    data->DestroyExpiredStreams();
}
}

namespace NRadEngine {
CFlagsT<unsigned int, 1> &CBroadcaster::PeerType(SPeer peer) {
    if (peer == SPeer::kSelf)
        return data->selftype;
    if (SBroadcastPeer *p = data->peers.Resolve(peer.idx))
        return p->type;
    return data->dummytype;
}
}

namespace NRadEngine {
inline unsigned int CBroadcaster::StatisticsEnabled() const { return data->statsenabled; }
}

namespace NRadEngine {
void CBroadcaster::ResetStats() {
    for (unsigned __int64 i = data->peers.Next((unsigned __int64)-1); i != (unsigned __int64)-1; i = data->peers.Next(i))
        data->peers.ItemAtIndex(i).stats = SBroadcasterStats();
    data->selfstats = SBroadcasterStats();
    data->allpeerstats = SBroadcasterStats();
    data->totalstats = SBroadcasterStats();
    data->perfbroadcast = data->perflisten = data->perfsend = data->perfreceive = data->perfencode = data->perfdecode = 0;
    data->bwdelta = data->bwtimer.DeltaMicroSeconds();
    data->bwtimer.RememberMicroSeconds();
}
}

namespace NRadEngine {
unsigned __int64 CBroadcaster::Ping(const CSysNet::SAddress &addr, const CDelegate<void, const SPingResult &> &resultcb, unsigned int timeoutms) {
    if (!kBroadcasterMaxRawPings)
        return (unsigned __int64)-1;
    if (timeoutms == (unsigned int)-1)
        timeoutms = (unsigned int)kBroadcasterRawPingTimeoutMs;
    if (data->rawpings.Used() == kBroadcasterMaxRawPings) {
        SPendingPing oldest(data->rawpings[0]);
        data->rawpings.Remove(0, 1);
        const unsigned int prev = data->ineventdispatch;
        data->ineventdispatch = 1;
        oldest.Replace();
        data->ineventdispatch = prev;
    }
    SPendingPing ping;
    ping.resultcb = resultcb;
    ping.addr = addr;
    ping.uniqueid = data->nextpingid++;
    ping.timesent = CSysTime::GetTick();
    ping.timeout = timeoutms * CSysTime::GetTicksPerSecond() / 1000;
    data->rawpings.Grow(ping);
    SRawEvent evt;
    evt.evt = RAD_SYM("raw_ping_request");
    evt.dat = ping.uniqueid;
    data->bcastport.Send(addr, &evt, sizeof(evt));
    return ping.uniqueid;
}
}

namespace NRadEngine {
unsigned int CBroadcaster::CancelPing(unsigned __int64 pingid) {
    for (unsigned __int64 i = 0; i < data->rawpings.Used(); ++i) {
        if (data->rawpings[i].uniqueid == pingid) {
            SPendingPing ping(data->rawpings[i]);
            data->rawpings.Remove(i, 1);
            const unsigned int prev = data->ineventdispatch;
            data->ineventdispatch = 1;
            ping.AbortOp();
            data->ineventdispatch = prev;
            return 1;
        }
    }
    return 0;
}
}

namespace NRadEngine {
float CBroadcaster::Ping(SPeer peer) const {
    const SBroadcastPeer *entry = data->peers.Resolve(peer);
    return entry ? entry->ping : 0.0f;
}
}

namespace NRadEngine {
void CBroadcaster::Introduce(SPeer p0, SPeer p1) {
    if (p0 == p1)
        return;
    SBroadcastPeer *peer0 = data->peers.Resolve(p0.idx);
    SBroadcastPeer *peer1 = data->peers.Resolve(p1.idx);
    if (peer0 && peer1) {
        SIntroduction intro;
        intro.p0int = p0;
        intro.p1int = p1;
        intro.p0ext = SPeer::kInvalidPeer;
        intro.p1ext = SPeer::kInvalidPeer;
        data->introductions.Grow(&intro);
        unsigned int local = peer0->addr.Ipv4Addr() == peer1->addr.Ipv4Addr();
        if (data->infologgingenabled)
            data->Log(MakeTStrPrintF<512>("%s: Introducing %s to %s using %s addresses", data->name.Ascii(), peer0->displayname.Ascii(), peer1->displayname.Ascii(), local ? "local" : "public").Ascii());
        SBroadcasterIntroduceReqEvent evt;
        evt.peerid = p0;
        evt.addr = local ? peer0->selfaddr : peer0->addr;
        Broadcast(evt, p1, (unsigned __int64)-1, INFINITY, kEmptySymbol);
        evt.peerid = p1;
        evt.addr = local ? peer1->selfaddr : peer1->addr;
        Broadcast(evt, p0, (unsigned __int64)-1, INFINITY, kEmptySymbol);
    }
}
}

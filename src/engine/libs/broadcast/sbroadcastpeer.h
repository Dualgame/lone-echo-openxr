#pragma once

#include "engine/libs/broadcast/cbroadcaster_internal.h"
#include "engine/libs/broadcast/cpacketencoder.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/chashtable.h"
#include "engine/libs/containers/cpriorityq.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/os/network/csysnet.h"
#include <stddef.h>
namespace NRadEngine { struct SBroadcastHeapItem; }
namespace NRadEngine { struct SMailboxHeapItem; }
namespace NRadEngine { class CMessageEncoder; }
namespace NRadEngine { class CMessageDecoder; }
namespace NRadEngine {
struct SBroadcastHeapItem {
public:
    unsigned int idx;
    float pri;
    int tpri;
    ::NRadEngine::SPad<4> pad0;
    static unsigned int HasHigherPriority(const ::NRadEngine::SBroadcastHeapItem &, const ::NRadEngine::SBroadcastHeapItem &);
};
}
static_assert(sizeof(::NRadEngine::SBroadcastHeapItem) == 16, "sizeof NRadEngine::SBroadcastHeapItem");
static_assert(offsetof(::NRadEngine::SBroadcastHeapItem, idx) == 0, "offsetof NRadEngine::SBroadcastHeapItem::idx");
static_assert(offsetof(::NRadEngine::SBroadcastHeapItem, pri) == 4, "offsetof NRadEngine::SBroadcastHeapItem::pri");
static_assert(offsetof(::NRadEngine::SBroadcastHeapItem, tpri) == 8, "offsetof NRadEngine::SBroadcastHeapItem::tpri");
static_assert(offsetof(::NRadEngine::SBroadcastHeapItem, pad0) == 12, "offsetof NRadEngine::SBroadcastHeapItem::pad0");
namespace NRadEngine {
struct SMailboxHeapItem {
public:
    ::NRadEngine::SPad<4> pad0;
    unsigned int idx;
    unsigned __int64 mb;
    static unsigned int HasHigherPriority(const ::NRadEngine::SMailboxHeapItem &, const ::NRadEngine::SMailboxHeapItem &);
};
}
static_assert(sizeof(::NRadEngine::SMailboxHeapItem) == 16, "sizeof NRadEngine::SMailboxHeapItem");
static_assert(offsetof(::NRadEngine::SMailboxHeapItem, pad0) == 0, "offsetof NRadEngine::SMailboxHeapItem::pad0");
static_assert(offsetof(::NRadEngine::SMailboxHeapItem, idx) == 4, "offsetof NRadEngine::SMailboxHeapItem::idx");
static_assert(offsetof(::NRadEngine::SMailboxHeapItem, mb) == 8, "offsetof NRadEngine::SMailboxHeapItem::mb");
namespace NRadEngine {
struct SBroadcasterTypeStats {
public:
    unsigned __int64 reliable;
    unsigned __int64 mailbox;
    unsigned __int64 totalmsg;
    unsigned __int64 reliablebytes;
    unsigned __int64 mailboxbytes;
    unsigned __int64 totalbytes;
    unsigned __int64 msgreliablebytes;
    unsigned __int64 msgmailboxbytes;
    unsigned __int64 msgtotalbytes;
    unsigned __int64 reliablepackets;
    unsigned __int64 mailboxpackets;
    unsigned __int64 totalpackets;
};
}
static_assert(sizeof(::NRadEngine::SBroadcasterTypeStats) == 96, "sizeof NRadEngine::SBroadcasterTypeStats");
static_assert(offsetof(::NRadEngine::SBroadcasterTypeStats, reliable) == 0, "offsetof NRadEngine::SBroadcasterTypeStats::reliable");
static_assert(offsetof(::NRadEngine::SBroadcasterTypeStats, mailbox) == 8, "offsetof NRadEngine::SBroadcasterTypeStats::mailbox");
static_assert(offsetof(::NRadEngine::SBroadcasterTypeStats, totalmsg) == 16, "offsetof NRadEngine::SBroadcasterTypeStats::totalmsg");
static_assert(offsetof(::NRadEngine::SBroadcasterTypeStats, reliablebytes) == 24, "offsetof NRadEngine::SBroadcasterTypeStats::reliablebytes");
static_assert(offsetof(::NRadEngine::SBroadcasterTypeStats, mailboxbytes) == 32, "offsetof NRadEngine::SBroadcasterTypeStats::mailboxbytes");
static_assert(offsetof(::NRadEngine::SBroadcasterTypeStats, totalbytes) == 40, "offsetof NRadEngine::SBroadcasterTypeStats::totalbytes");
static_assert(offsetof(::NRadEngine::SBroadcasterTypeStats, msgreliablebytes) == 48, "offsetof NRadEngine::SBroadcasterTypeStats::msgreliablebytes");
static_assert(offsetof(::NRadEngine::SBroadcasterTypeStats, msgmailboxbytes) == 56, "offsetof NRadEngine::SBroadcasterTypeStats::msgmailboxbytes");
static_assert(offsetof(::NRadEngine::SBroadcasterTypeStats, msgtotalbytes) == 64, "offsetof NRadEngine::SBroadcasterTypeStats::msgtotalbytes");
static_assert(offsetof(::NRadEngine::SBroadcasterTypeStats, reliablepackets) == 72, "offsetof NRadEngine::SBroadcasterTypeStats::reliablepackets");
static_assert(offsetof(::NRadEngine::SBroadcasterTypeStats, mailboxpackets) == 80, "offsetof NRadEngine::SBroadcasterTypeStats::mailboxpackets");
static_assert(offsetof(::NRadEngine::SBroadcasterTypeStats, totalpackets) == 88, "offsetof NRadEngine::SBroadcasterTypeStats::totalpackets");
namespace NRadEngine {
struct SBroadcasterStats {
public:
    ::NRadEngine::SBroadcasterTypeStats enqueued;
    ::NRadEngine::SBroadcasterTypeStats sent;
    ::NRadEngine::SBroadcasterTypeStats received;
    unsigned __int64 failcount;
    SBroadcasterStats();
};
}
static_assert(sizeof(::NRadEngine::SBroadcasterStats) == 296, "sizeof NRadEngine::SBroadcasterStats");
static_assert(offsetof(::NRadEngine::SBroadcasterStats, enqueued) == 0, "offsetof NRadEngine::SBroadcasterStats::enqueued");
static_assert(offsetof(::NRadEngine::SBroadcasterStats, sent) == 96, "offsetof NRadEngine::SBroadcasterStats::sent");
static_assert(offsetof(::NRadEngine::SBroadcasterStats, received) == 192, "offsetof NRadEngine::SBroadcasterStats::received");
static_assert(offsetof(::NRadEngine::SBroadcasterStats, failcount) == 288, "offsetof NRadEngine::SBroadcasterStats::failcount");
namespace NRadEngine {
struct SBandwidthPool {
public:
    float kbps;
    float pool;
};
}
static_assert(sizeof(::NRadEngine::SBandwidthPool) == 8, "sizeof NRadEngine::SBandwidthPool");
static_assert(offsetof(::NRadEngine::SBandwidthPool, kbps) == 0, "offsetof NRadEngine::SBandwidthPool::kbps");
static_assert(offsetof(::NRadEngine::SBandwidthPool, pool) == 4, "offsetof NRadEngine::SBandwidthPool::pool");
namespace NRadEngine {
struct SBroadcastPeer {
public:
    ::NRadEngine::CSysNet::SAddress addr;
    ::NRadEngine::CSysNet::SAddress selfaddr;
    ::NRadEngine::CSysNet::SAddress connaddr;
    ::NRadEngine::SPeer key;
    ::NRadEngine::CFixedStringT<128> displayname;
    unsigned __int64 lastsendtime;
    unsigned __int64 lastrcvdtime;
    unsigned __int64 reliableidxsend : 10;
    unsigned __int64 reliableidxrcvd : 10;
    unsigned __int64 reliableack : 10;
    unsigned __int64 mailboxidxsend : 10;
    unsigned __int64 mailboxidxrcvd : 10;
    unsigned __int64 mailboxackcnt : 4;
    unsigned __int64 unused0 : 10;
    unsigned short mailrecovcounter;
    unsigned char intid;
    unsigned char extid;
    unsigned int introducepending : 1;
    unsigned int connectpending : 1;
    unsigned int connected : 1;
    unsigned int disconnectpending : 1;
    unsigned int disconnectsent : 1;
    unsigned int disconnectmsg : 10;
    unsigned int disconnectacknowledged : 1;
    unsigned int disconnectreceived : 1;
    unsigned int pingmsg : 10;
    unsigned int pingrel : 1;
    unsigned int forcesendack : 1;
    unsigned int mailrecovsupport : 1;
    unsigned int unused1 : 2;
    float ping;
    ::NRadEngine::CFlagsT<unsigned int,1> type;
    unsigned __int64 pingtime;
    ::NRadEngine::CMessageEncoder * reliencode;
    ::NRadEngine::CMessageDecoder * relidecode;
    ::NRadEngine::CMessageEncoder * mailencode;
    ::NRadEngine::CMessageDecoder * maildecode;
    ::NRadEngine::CPacketEncoder encoder;
    ::NRadEngine::CPacketEncoder decoder;
    ::NRadEngine::CTable<char> reliablepackets;
    ::NRadEngine::CPriorityQ<::NRadEngine::SBroadcastHeapItem,::NRadEngine::SBroadcastHeapItem> reliableheap;
    ::NRadEngine::CPriorityQ<::NRadEngine::SBroadcastHeapItem,::NRadEngine::SBroadcastHeapItem> mailboxheap;
    ::NRadEngine::CPriorityQ<::NRadEngine::SMailboxHeapItem,::NRadEngine::SMailboxHeapItem> sortmailheap;
    ::NRadEngine::CHashTable<unsigned int,unsigned __int64,&::NRadEngine::CastHashKey<unsigned __int64> > mailboxes;
    ::NRadEngine::CTable<char> incomingpackets;
    ::NRadEngine::CHashTable<unsigned int,unsigned __int64,&::NRadEngine::CastHashKey<unsigned __int64> > incomingreli;
    ::NRadEngine::CHashTable<unsigned int,unsigned __int64,&::NRadEngine::CastHashKey<unsigned __int64> > incomingmail;
    ::NRadEngine::CTable<char> decodedmessages;
    ::NRadEngine::CHashTable<unsigned int,unsigned __int64,&::NRadEngine::CastHashKey<unsigned __int64> > decodedmailitems;
    ::NRadEngine::CHashTable<::NRadEngine::SBandwidthPool,unsigned __int64,&::NRadEngine::CastHashKey<unsigned __int64> > bandwidth;
    ::NRadEngine::SBroadcasterStats stats;
    void ResetNeverRelative();
    SBroadcastPeer();
};
}
static_assert(sizeof(::NRadEngine::SBroadcastPeer) == 2464, "sizeof NRadEngine::SBroadcastPeer");
static_assert(offsetof(::NRadEngine::SBroadcastPeer, addr) == 0, "offsetof NRadEngine::SBroadcastPeer::addr");
static_assert(offsetof(::NRadEngine::SBroadcastPeer, selfaddr) == 128, "offsetof NRadEngine::SBroadcastPeer::selfaddr");
static_assert(offsetof(::NRadEngine::SBroadcastPeer, connaddr) == 256, "offsetof NRadEngine::SBroadcastPeer::connaddr");
static_assert(offsetof(::NRadEngine::SBroadcastPeer, key) == 384, "offsetof NRadEngine::SBroadcastPeer::key");
static_assert(offsetof(::NRadEngine::SBroadcastPeer, displayname) == 392, "offsetof NRadEngine::SBroadcastPeer::displayname");
static_assert(offsetof(::NRadEngine::SBroadcastPeer, lastsendtime) == 520, "offsetof NRadEngine::SBroadcastPeer::lastsendtime");
static_assert(offsetof(::NRadEngine::SBroadcastPeer, lastrcvdtime) == 528, "offsetof NRadEngine::SBroadcastPeer::lastrcvdtime");
static_assert(offsetof(::NRadEngine::SBroadcastPeer, mailrecovcounter) == 544, "offsetof NRadEngine::SBroadcastPeer::mailrecovcounter");
static_assert(offsetof(::NRadEngine::SBroadcastPeer, intid) == 546, "offsetof NRadEngine::SBroadcastPeer::intid");
static_assert(offsetof(::NRadEngine::SBroadcastPeer, extid) == 547, "offsetof NRadEngine::SBroadcastPeer::extid");
static_assert(offsetof(::NRadEngine::SBroadcastPeer, ping) == 552, "offsetof NRadEngine::SBroadcastPeer::ping");
static_assert(offsetof(::NRadEngine::SBroadcastPeer, type) == 556, "offsetof NRadEngine::SBroadcastPeer::type");
static_assert(offsetof(::NRadEngine::SBroadcastPeer, pingtime) == 560, "offsetof NRadEngine::SBroadcastPeer::pingtime");
static_assert(offsetof(::NRadEngine::SBroadcastPeer, reliencode) == 568, "offsetof NRadEngine::SBroadcastPeer::reliencode");
static_assert(offsetof(::NRadEngine::SBroadcastPeer, relidecode) == 576, "offsetof NRadEngine::SBroadcastPeer::relidecode");
static_assert(offsetof(::NRadEngine::SBroadcastPeer, mailencode) == 584, "offsetof NRadEngine::SBroadcastPeer::mailencode");
static_assert(offsetof(::NRadEngine::SBroadcastPeer, maildecode) == 592, "offsetof NRadEngine::SBroadcastPeer::maildecode");
static_assert(offsetof(::NRadEngine::SBroadcastPeer, encoder) == 600, "offsetof NRadEngine::SBroadcastPeer::encoder");
static_assert(offsetof(::NRadEngine::SBroadcastPeer, decoder) == 896, "offsetof NRadEngine::SBroadcastPeer::decoder");
static_assert(offsetof(::NRadEngine::SBroadcastPeer, reliablepackets) == 1192, "offsetof NRadEngine::SBroadcastPeer::reliablepackets");
static_assert(offsetof(::NRadEngine::SBroadcastPeer, reliableheap) == 1248, "offsetof NRadEngine::SBroadcastPeer::reliableheap");
static_assert(offsetof(::NRadEngine::SBroadcastPeer, mailboxheap) == 1304, "offsetof NRadEngine::SBroadcastPeer::mailboxheap");
static_assert(offsetof(::NRadEngine::SBroadcastPeer, sortmailheap) == 1360, "offsetof NRadEngine::SBroadcastPeer::sortmailheap");
static_assert(offsetof(::NRadEngine::SBroadcastPeer, mailboxes) == 1416, "offsetof NRadEngine::SBroadcastPeer::mailboxes");
static_assert(offsetof(::NRadEngine::SBroadcastPeer, incomingpackets) == 1544, "offsetof NRadEngine::SBroadcastPeer::incomingpackets");
static_assert(offsetof(::NRadEngine::SBroadcastPeer, incomingreli) == 1600, "offsetof NRadEngine::SBroadcastPeer::incomingreli");
static_assert(offsetof(::NRadEngine::SBroadcastPeer, incomingmail) == 1728, "offsetof NRadEngine::SBroadcastPeer::incomingmail");
static_assert(offsetof(::NRadEngine::SBroadcastPeer, decodedmessages) == 1856, "offsetof NRadEngine::SBroadcastPeer::decodedmessages");
static_assert(offsetof(::NRadEngine::SBroadcastPeer, decodedmailitems) == 1912, "offsetof NRadEngine::SBroadcastPeer::decodedmailitems");
static_assert(offsetof(::NRadEngine::SBroadcastPeer, bandwidth) == 2040, "offsetof NRadEngine::SBroadcastPeer::bandwidth");
static_assert(offsetof(::NRadEngine::SBroadcastPeer, stats) == 2168, "offsetof NRadEngine::SBroadcastPeer::stats");

namespace NRadEngine {
inline SBroadcasterStats::SBroadcasterStats()
{
    CMemory::Fill(this, 0, sizeof(*this));
}

template <> inline CPriorityQ<SBroadcastHeapItem, SBroadcastHeapItem>::CPriorityQ(const CMemParmsT<unsigned __int64> &p)
    : CTable<SBroadcastHeapItem>(p)
{
    Grow();
}

template <> inline CPriorityQ<SMailboxHeapItem, SMailboxHeapItem>::CPriorityQ(const CMemParmsT<unsigned __int64> &p)
    : CTable<SMailboxHeapItem>(p)
{
    Grow();
}

inline SBroadcastPeer::SBroadcastPeer()
    : addr(CSysNet::SAddress::eInvalid),
      selfaddr(CSysNet::SAddress::eInvalid),
      connaddr(CSysNet::SAddress::eInvalid),
      key(0xffffffffffffffffull),
      displayname("[UNKNOWN]"),
      lastsendtime(0),
      lastrcvdtime(0),
      reliableidxsend(0),
      reliableidxrcvd(0),
      reliableack(0x3ff),
      mailboxidxsend(0),
      mailboxidxrcvd(0),
      mailboxackcnt(0),
      mailrecovcounter(0),
      intid(0xff),
      extid(0xff),
      introducepending(0),
      connectpending(0),
      connected(0),
      disconnectpending(0),
      disconnectsent(0),
      disconnectmsg(0x3ff),
      disconnectacknowledged(0),
      disconnectreceived(0),
      pingmsg(0x3ff),
      pingrel(0),
      forcesendack(0),
      mailrecovsupport(0),
      ping(0.0f),
      type(0),
      pingtime(0xffffffffffffffffull),
      reliencode(0),
      relidecode(0),
      mailencode(0),
      maildecode(0),
      encoder(),
      decoder(),
      reliablepackets(CMemParmsT<unsigned __int64>(0, 0x20)),
      reliableheap(CMemParmsT<unsigned __int64>(0x20, 0x20)),
      mailboxheap(CMemParmsT<unsigned __int64>(0x20, 0x20)),
      sortmailheap(CMemParmsT<unsigned __int64>(0x20, 0x20)),
      mailboxes(CMemParmsT<unsigned __int64>(0, 0x100)),
      incomingpackets(CMemParmsT<unsigned __int64>(0, 0x20)),
      incomingreli(CMemParmsT<unsigned __int64>(0, 0x100)),
      incomingmail(CMemParmsT<unsigned __int64>(0, 0x100)),
      decodedmessages(CMemParmsT<unsigned __int64>(0, 0x20)),
      decodedmailitems(CMemParmsT<unsigned __int64>(0, 0x100)),
      bandwidth(CMemParmsT<unsigned __int64>(0, 0x100)),
      stats()
{
}
}

inline unsigned int NRadEngine::SBroadcastHeapItem::HasHigherPriority(const SBroadcastHeapItem &a, const SBroadcastHeapItem &b) {
    return a.tpri > b.tpri || (a.tpri == b.tpri && (a.pri > b.pri || (a.pri == b.pri && a.idx < b.idx)));
}
inline unsigned int NRadEngine::SMailboxHeapItem::HasHigherPriority(const SMailboxHeapItem &a, const SMailboxHeapItem &b) { return a.mb < b.mb; }

#ifdef LEQ_ANDROID
#include "leq_platform.h"
#endif
#include "engine/libs/essentials/csymbol64.h"

#include "physics/cphpairs.h"
#include "physics/cphid.h"

namespace NRadEngine {
unsigned short CPhPairs::Hash(const CPhTarget &a, const CPhTarget &b, unsigned short ssb) {
    const unsigned int bid = b.Id();
    unsigned short h = (unsigned short)(ssb << 5);
    h ^= (unsigned short)bid;
    h = (unsigned short)(h << 6);
    h ^= (unsigned short)(bid >> 6);
    h ^= (unsigned short)(ssb >> 11);
    h ^= (unsigned short)a.Id();
    return h;
}
}

namespace NRadEngine {
unsigned short CPhPairs::FindRecord(const CPhTarget &a, const CPhTarget &b, unsigned short ssb) const {
    unsigned int bid = b.Id();
    unsigned short h = (unsigned short)((((ssb << 5) ^ bid) << 6) ^ (bid >> 6) ^ (ssb >> 11) ^ a.Id());

    unsigned short rec = htable[h];
    while (rec != 0xffff) {
        SPhPairRecord &r = records[rec];
        if (r.a == a && r.b == b && r.ssb == ssb)
            break;
        rec = r.next;
    }
    return rec;
}
}

namespace NRadEngine {
CPhPairs::CPhPairs()
    : dead(0xffff), deadc(0),
      records(CMemParmsT<unsigned __int64>(0, 0x200)),
      htable(CMemParmsT<unsigned __int64>(0, 0x20)),
      mutex() {
#ifdef LEQ_ANDROID
    PairReaders(*this) = 0;
#endif
}
}

namespace NRadEngine {
void CPhPairs::Reset() {
    records.Reset();
    dead = 0xffff;
    deadc = 0;
    unsigned __int64 nentries = 0x10000;
    htable.Reset(nentries, 0);
    for (unsigned __int64 i = 0; i < nentries; ++i)
        htable[i] = 0xffff;
}
}

namespace NRadEngine {
void CPhPairs::Destruct_() {
    records.Reset();
    htable.Reset();
}
}

namespace NRadEngine {

void CPhPairs::AddPair(const CPhTarget &a, const CPhTarget &b, unsigned short ssb, float dist) {
    if (a.Id() > b.Id()) {
        AddPair(b, a, ssb, dist);
        return;
    }
#ifdef LEQ_ANDROID
    for (unsigned int tries = 0; !mutex.Lock();)
        ::NLeq::WaitABit(tries);
#else
    while (!mutex.Lock()) {
    }
#endif
#ifdef LEQ_ANDROID
    WaitForPairReaders(*this);
#endif
    const unsigned short hash = Hash(a, b, ssb);
    unsigned short r = FindRecord(a, b, ssb);
    if (r == 0xffff) {
        SPhPairRecord rec;
        rec.dist = dist;
        rec.a = a;
        rec.b = b;
        rec.ssb = ssb;
        rec.count = 1;
        rec.next = htable[hash];
        if (dead == 0xffff) {
            records.Grow(rec);
            htable[hash] = (unsigned short)records.Last();
        } else {
            SPhPairRecord &newrec = records[dead];
            htable[hash] = dead;
            dead = newrec.next;
            newrec = rec;
            --deadc;
        }
    } else {
        ++records[r].count;
    }
    mutex.Unlock();
}
}

namespace NRadEngine {
void CPhPairs::RemovePair(const CPhTarget &a, const CPhTarget &b, unsigned short ssb) {
    if (a.Id() > b.Id()) {
        RemovePair(b, a, ssb);
        return;
    }
#ifdef LEQ_ANDROID
    for (unsigned int tries = 0; !mutex.Lock();)
        ::NLeq::WaitABit(tries);
#else
    while (!mutex.Lock()) {
    }
#endif
#ifdef LEQ_ANDROID
    WaitForPairReaders(*this);
#endif
    unsigned int bid = b.Id();
    unsigned short h = (unsigned short)(ssb << 5);
    h ^= (unsigned short)bid;
    h = (unsigned short)(h << 6);
    h ^= (unsigned short)(bid >> 6);
    h ^= (unsigned short)(ssb >> 11);
    h ^= (unsigned short)a.Id();
    unsigned short *prev = &htable[h];
    unsigned short r = *prev;
    while (r != 0xffff) {
        SPhPairRecord &rec = records[r];
        if (rec.a == a && rec.b == b && rec.ssb == ssb) {
            if (--rec.count == 0) {
                *prev = rec.next;
                if (r < records.Last()) {
                    rec.next = dead;
                    dead = r;
                    deadc++;
                } else {
                    records.RemoveLast();
                }
            }
            break;
        }
        prev = &rec.next;
        r = records[r].next;
    }
    mutex.Unlock();
}
}

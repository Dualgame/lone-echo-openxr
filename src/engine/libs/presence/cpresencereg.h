#pragma once

#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/threading/cspinlockptr.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceTagged; }
namespace NRadEngine {
class CPresenceReg {
public:
    struct SPresenceEntry {
    public:
        ::NRadEngine::CPresenceTagged * presence;
        unsigned int next;
        unsigned int _pad;
    };
    ::NRadEngine::CTable<::NRadEngine::CPresenceReg::SPresenceEntry> reg;
    unsigned int deadt;
    unsigned int livec;
    RAD_LONG btags;
    ::NRadEngine::SPad<4> _pad;
    ::NRadEngine::CSpinLockPtr lock;
    static ::NRadEngine::CSymbol64 ID();
    CPresenceReg(const CMemParmsT<unsigned __int64> &parms)
        : reg(parms), deadt((unsigned int)-1), livec(0), btags(0), _pad(0), lock(CMemoryContext::Current())
    {
        RAD_ASSERT(reg.IsValid());
    }
    ~CPresenceReg();
    unsigned int LiveTags() const;
    unsigned int DeadTags() const;
    const ::NRadEngine::CTable<::NRadEngine::CPresenceReg::SPresenceEntry> & Registry() const;
    void AssociateTag(::NRadEngine::CPresenceTagged *);
    void ReleaseTag(unsigned int, ::NRadEngine::CPresenceTagged *);
    unsigned int GenerateBirthTag();
    ::NRadEngine::CPresenceTagged * Presence(unsigned int) const;
};
}
static_assert(sizeof(::NRadEngine::CPresenceReg) == 88, "sizeof NRadEngine::CPresenceReg");
static_assert(offsetof(::NRadEngine::CPresenceReg, reg) == 0, "offsetof NRadEngine::CPresenceReg::reg");
static_assert(offsetof(::NRadEngine::CPresenceReg, deadt) == 56, "offsetof NRadEngine::CPresenceReg::deadt");
static_assert(offsetof(::NRadEngine::CPresenceReg, livec) == 60, "offsetof NRadEngine::CPresenceReg::livec");
static_assert(offsetof(::NRadEngine::CPresenceReg, btags) == 64, "offsetof NRadEngine::CPresenceReg::btags");
static_assert(offsetof(::NRadEngine::CPresenceReg, _pad) == 68, "offsetof NRadEngine::CPresenceReg::_pad");
static_assert(offsetof(::NRadEngine::CPresenceReg, lock) == 72, "offsetof NRadEngine::CPresenceReg::lock");
static_assert(sizeof(::NRadEngine::CPresenceReg::SPresenceEntry) == 16, "sizeof NRadEngine::CPresenceReg::SPresenceEntry");
static_assert(offsetof(::NRadEngine::CPresenceReg::SPresenceEntry, presence) == 0, "offsetof NRadEngine::CPresenceReg::SPresenceEntry::presence");
static_assert(offsetof(::NRadEngine::CPresenceReg::SPresenceEntry, next) == 8, "offsetof NRadEngine::CPresenceReg::SPresenceEntry::next");
static_assert(offsetof(::NRadEngine::CPresenceReg::SPresenceEntry, _pad) == 12, "offsetof NRadEngine::CPresenceReg::SPresenceEntry::_pad");
namespace NRadEngine {
inline CSymbol64 CPresenceReg::ID() { return RAD_SYM("CPresenceReg"); }
}

#include "engine/libs/environment/cenvdata.h"
#include "engine/libs/presence/cpresencetagged.h"
#include "engine/libs/threading/cspinlocker.h"
#include "engine/libs/threading/cspinlockptr.h"
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
namespace NRadEngine {
inline CPresenceTagged *CPresenceReg::Presence(unsigned int tag) const {
    CSpinLocker locker(const_cast<CSpinLockPtr &>(lock), 0, 1);
    RAD_ASSERT(tag > 0);
    RAD_ASSERT(tag - 1 < reg.Used());
    CPresenceTagged *presence = reg[tag - 1].presence;
    return presence;
}
inline CPresenceTagged *CPresenceTagged::TagsToPresence(unsigned int tag, unsigned int btag) {
    CPresenceTagged *presence = CEnvData<CPresenceReg, 0>::Instance_().Presence(tag);
    return presence && presence->BirthTag() == btag ? presence : 0;
}
}

namespace NRadEngine {
}
namespace NRadEngine {
template <> inline CPresenceReg *CEnvData<CPresenceReg, 0>::CreateData() { return RAD_NEW(CPresenceReg)(CMemParmsT<unsigned __int64>(0, 0x800)); }
}

namespace NRadEngine {
inline CPresenceReg::~CPresenceReg() {}
}

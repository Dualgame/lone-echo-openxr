#include "engine/libs/dyndata/cdynlist.h"
#include "engine/libs/dyndata/cdyndataroot.h"
#include "engine/libs/dyndata/cdynitemblock.h"

namespace NRadEngine {
template <> class CDynTarget<CDynList> : public CDynTargetT {
public:
    CDynTarget(const void *target, CDynData *dyndata) : CDynTargetT(target, dyndata) {}
    CDynList *operator->() const { return (CDynList *)Pointer(); }
};

#ifndef LEQ_ANDROID  // the PC linker dropped it: no user, and it calls functions that src/ does not have
char *CDynList::AddItem(CDynList *list, unsigned __int64 index, unsigned __int64 size, const CDynBase::CDef &def) {
    CDynTarget<CDynList> self(list, 0);
    CDynData *data = CDynData::Active();
    if (index == (unsigned __int64)-1)
        index = self->itemblock.Count();
    RAD_ASSERT(index <= self->itemblock.Count());
    return data->InsertDynamic(&self->itemblock, index, size, def);
}
#endif

unsigned int CDynList::Valid(unsigned __int64 index) const { return itemblock.Item(index) != 0; }

#ifndef LEQ_ANDROID  // the PC linker dropped it: no user, and it calls functions that src/ does not have
unsigned int CDynList::IndexIsA(unsigned __int64 index, CSymbol64 type) const { return itemblock.ItemType(index)->IsA(type); }
#endif
}

namespace NRadEngine {
char *CDynList::GetPointer(unsigned __int64 index, CSymbol64 vartype) const { return itemblock.Item(index); }
}

namespace NRadEngine {
CSymbol64 CDynList::TypeOf(unsigned __int64 idx) const {
    const CDynTypeName *type = itemblock.ItemType(idx);
    if (type)
        return type->id;
    else
        return kEmptySymbol;
}
}

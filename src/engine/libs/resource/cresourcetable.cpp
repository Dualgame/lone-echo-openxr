#include "engine/libs/resource/cresourcetable.h"
#include "engine/libs/containers/cmemblock.h"
#include "engine/libs/containers/cpair.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/cdeleter.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/presence/cpresencefactory.h"
#include "engine/libs/resource/cresource.h"

namespace NRadEngine {
CResource *CResourceTable::CreateResource(const CPair<CSymbol64, CSymbol64> &id, const char **mem, const unsigned __int64 *sizes, CPresenceInit *init, CResourceTable *table)
{
    SResourceLoadContext context;
    for (unsigned __int64 i = 0; i < 2; ++i) {
        RAD_ASSERT(mem[i] != 0 || i > 0);
        if (mem[i]) {
            context.data[i].SetReadOnlyMemory(mem[i], sizes[i]);
            context.data[i].SetPersistent();
        }
    }
    return CreateResource(id, context, init, table);
}
}

namespace NRadEngine {
CResource *CResourceTable::CreateResource(const CPair<CSymbol64, CSymbol64> &id, SResourceLoadContext &context, CPresenceInit *init, CResourceTable *table)
{
    CResource *resource = CreatePresence<CResource>(id.first, init);
    CDeleter<CResource *, CDeleterPolicyDelete> deleter_(resource, CMemoryContext::Current());
    if (!resource) {
        RAD_ASSERT(0);
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Presence factory not found for resource type: '%s'", id.first.String()); } while (0);
        return 0;
    }
    unsigned int result = CreateResource(id, context, resource, table);
    if (!result)
        return 0;
    deleter_.Disable();
    return resource;
}
}

namespace NRadEngine {
unsigned int CResourceTable::CreateResource(const CPair<CSymbol64, CSymbol64> &id, SResourceLoadContext &context, CResource *resource, CResourceTable *table)
{
    resource->SetName(id.second);
    resource->SetResourceTable(table);
#ifdef LEQ_ANDROID
    LEQ_ZONE_FUNCTION(nullptr, MethodAddress(TMethod<int (CResource::*)(SResourceLoadContext &)>(&CResource::Load), resource));
#endif
    int err = resource->Load(context);
    if (err) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Failed to serialize resource (type: '%s', name: '%s')", id.first.String(), id.second.String()); } while (0);
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Reason for failure: "); } while (0);
        OutputError(err, NWriteLog::eError);
        RAD_ASSERT(0);
        return 0;
    }
    do { if (err != 0) ProxyHandleError(err); } while (0);
    resource->AddDebugTweaks();
    return 1;
}
}

#include "engine/libs/resource/cresourcetable.h"
namespace NRadEngine {
void CResourceTable::DestroyResource(CResource &resource) {
    resource.Reset();
    RAD_DELETE(&resource);
}
}

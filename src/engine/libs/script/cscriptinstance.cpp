#ifdef LEQ_BOTH
#include "engine/libs/script/leq_menu.h"
#endif
#include "engine/libs/events/ceventdb_impl.h"
#include "os/csysstring.h"
#include "resource/cresource.h"
#include "resource/cresourceinstance.h"
#include "runtime/cpassthroughresource.h"
#include "animation/cskeletonresource.h"
#include "gs/cgtexturestreamingresource.h"
#include "gs/cgstandaloneshader.h"
#include "gs/cgfseffectsresource.h"
#include "gs/cgmeshlistresource.h"
#include "gs/cgvisibilityresource.h"
#include "engine/libs/containers/cstring.h"
#include "engine/libs/containers/cstringtable.h"
#include "engine/libs/audio/symbols/csoundsymbol.h"
#include "engine/libs/numerics/c44matrix.h"
#include "engine/libs/simd/intrin_x86.h"
#include "engine/libs/numerics/cimvector.h"
#include "engine/libs/presence/cpresencefactory.h"
#include "engine/libs/essentials/ccomputesizestream.h"
#include "engine/libs/numerics/c3lvector.h"
#include "engine/libs/numerics/c3ivector.h"
#include "engine/libs/io/serializers.h"
#include "animation/canimsetresource.h"
#include "runtime/cquantizerresource.h"
#include "archive/carchiveresource.h"
#include "numerics/c2vector.h"
#include "numerics/c3vector.h"
#include "numerics/c4vector.h"
#include "essentials/callocator.h"
#include "simulation/cclock.h"
#include "essentials/cglobal.h"
#include "threading/clockreadwrite.h"
#include "essentials/cmemorycontext.h"
#include "presence/cpresence.h"
#include "resource/cresourceloader.h"
#include "script/cscriptinstance.h"
#include "essentials/csymbol64.h"
#include "components/sactor.h"
#include "containers/cmemparms.h"
#include "script/resource/cscriptresource.h"
#include "events/ceventdb.h"
#include "numerics/crandom.h"
#include "error/errormacros.h"
#include "os/thread/csysthread.h"
#include "threading/cthreaddata.h"
#include "essentials/csymbol.h"

namespace NRadEngine {
inline const __int64 *ScriptSymbolAddress(const char *s) { return (const __int64 *)(((size_t)s + 7) & ~(size_t)7); }
inline __int64 ScriptSymbolValue(const char *s) { return *ScriptSymbolAddress(s); }
inline CSymbol64 ScriptNameSymbol(const char *s) { return CSymbol64(CSymbol64::CalculateSymbolValue(s, -1, 1, (unsigned __int64)-1, 1)); }
}
#ifdef LEQ_ANDROID
#define RAD_SYM_V(s) ::NRadEngine::CSymbol64(LEQ_SYM64(s))
#else
#define RAD_SYM_V(s) ::NRadEngine::CSymbol64(::NRadEngine::ScriptSymbolValue("\0\0\0\0\0\0\0\0" "OlPrEfIx" s))
#endif

namespace NRadEngine {

static void *ScriptAllocate(void *, unsigned __int64 size) { return CMemoryContext::System().Alloc(size); }
}

namespace NRadEngine {
static void ScriptFree(void *, void *p) { CMemoryContext::System().Free(p); }
}

namespace NRadEngine {
unsigned int CScriptInstance::NamedEvent(const SComponentEvent &event) {
    SendEvent(event.name, event.actor, event.nodeid, event.poolidx, event.component, event.userdata);
    return 0;
}
}
namespace NRadEngine {
CScriptInstance::CScriptInstance() : events(CMemParmsT<unsigned __int64>()) {
    context.alloc = ScriptAllocate;
    context.free = ScriptFree;
    clock = CGlobal<CClock>::Instance();
    initstage = eUninitialized;
}
}

namespace NRadEngine {

CScriptInstance::~CScriptInstance() {}
}
namespace NRadEngine {
int CScriptInstance::Load(CSymbol64 name, unsigned int loadflags) {
    RAD_CHECK_RETURN(LoadResource<CScriptResource>(name, 0));
    return CResourceInstance::Load(name, loadflags);
}
}
namespace NRadEngine {
int CScriptInstance::Unload(unsigned int unloadflags) { return CResourceInstance::Unload(unloadflags); }
C2Vector CScriptInstance::Real2(CSymbol64 name) const {
    if (initstage < eAllocated) return C2Vector(0.0f, 0.0f);
    return Resource()->Real2(context, name);
}
C3Vector CScriptInstance::Real3(CSymbol64 name) const {
    if (initstage < eAllocated) return C3Vector(0.0f, 0.0f, 0.0f);
    return Resource()->Real3(context, name);
}
C4Vector CScriptInstance::Real4(CSymbol64 name) const {
    if (initstage < eAllocated) return C4Vector(0.0f, 0.0f, 0.0f, 0.0f);
    return Resource()->Real4(context, name);
}

}
namespace NRadEngine {
int CScriptInstance::Initialize() {
    int r = CResourceInstance::Initialize();
    if (r) return r;
    AllocateScript();
    Resource()->Initialize(context);
    initstage = eRanInitializationNodes;
    flags.Set(0x10);
    RunCheckpointNodes(kEmptySymbol);
    StartAutorunNodes();
    return 0;
}
}
namespace NRadEngine {
int CScriptInstance::Shutdown() {
    initstage = eUninitialized;
    Resource()->Shutdown(context);
    return CResourceInstance::Shutdown();
}
}

namespace NRadEngine {
void CScriptInstance::SaveScript(void *buffer, int &offset) {
    Resource()->SaveScript(context, buffer, offset);
    bool *p = reinterpret_cast<bool *>(static_cast<char *>(buffer) + offset);
    p[0] = ((flags.flags[0] >> 2) & 1) != 0;
    p[1] = ((flags.flags[0] >> 3) & 1) != 0;
    offset += 2;
}
}

namespace NRadEngine {
void CScriptInstance::LoadScript(void *data, int &offset) {
    Resource()->LoadScript(context, data, offset);
    const char *p = (const char *)data + offset;
    flags.SetTo(4, p[0] != 0, 0);
    flags.SetTo(8, p[1] != 0, 0);
    offset += 2;
    flags.SetTo(0x10, initstage >= eAllocated && Resource()->ActiveThreads(context) != 0, 0);
}
}

namespace NRadEngine {
void CScriptInstance::RebindFunctionCalls()
{
    Resource()->RebindFunctionCalls(context);
}
}
namespace NRadEngine {

void CScriptInstance::AllocateScript() {
    if (!Initialized())
        RAD_CHECK_NOBREAK(CResourceInstance::Initialize());
    context.name = AssetID();
    if (flags.True(8)) {
        context.deltatime = clock->RealTimeDeltaUs();
        context.starttime = context.gametime = clock->TotalTime();
    } else {
        context.deltatime = clock->TimeDeltaUs();
        context.starttime = context.gametime = clock->TotalUnpausedTime();
    }
    CThreadData<CRandom, 0> rand;
    context.seed = rand->int32_();
    Resource()->Allocate(context);
    events.Setup(CMemParmsT<unsigned __int64>(Resource()->NumEvents(), 0, CMemoryContext::CurrentPtr()));
    flags.Set(0x10);
    initstage = eAllocated;
}

}

namespace NRadEngine {
void CScriptInstance::RunInitializeNodes() {
    Resource()->Initialize(context);
    initstage = eRanInitializationNodes;
    flags.flags[0] |= 0x10;
}
}

namespace NRadEngine {
void CScriptInstance::RunCheckpointNodes(CSymbol64 name) {
    Resource()->Checkpoint(context, name);
    if (initstage == eRanInitializationNodes) initstage = eRanCheckpointNodes;
    flags.flags[0] |= 0x10;
}
}

namespace NRadEngine {
void CScriptInstance::StartAutorunNodes() {
    Resource()->AutoRun(context);
    initstage = eInitialized;
    flags.flags[0] |= 0x10;
}
}

namespace NRadEngine {
void CScriptInstance::StartRunNodes() {
    if (flags.True(4, 0)) return;
    flags.Set(4, 0);
    Resource()->Run(context);
    flags.Set(0x10, 0);
}
}

namespace NRadEngine {
void CScriptInstance::Stop(unsigned int force) {
    if (flags.False_(2) && !force) return;
    Resource()->Stop(context);
    flags.Clear(4, 0);
    flags.Set(0x10, 0);
}
}
namespace NRadEngine {
void CScriptInstance::RegisterEvents(CEventDB &db) {
    CCallback<const SComponentEvent &, unsigned int> cb = CCallback<const SComponentEvent &, unsigned int>::Create<CScriptInstance, &CScriptInstance::NamedEvent>(this);
    for (int i = 0, n = Resource()->NumEvents(); i < n; ++i)
        events.Grow(db.RegisterListener<SComponentEvent>(CSymbol64(CSymbol64::CalculateSymbolValue(Resource()->EventName(i), -1, 1, -1, 1)), cb));
}
}

namespace NRadEngine {
void CScriptInstance::SetUseRealTime(unsigned int on) {
    if (on) flags.flags[0] |= 8;
    else flags.flags[0] &= ~8u;
}
}
namespace NRadEngine {
void CScriptInstance::UnregisterEvents(CEventDB &db) {
    for (unsigned __int64 i = 0, n = events.Used(); i < n; ++i)
        db.UnregisterListener<SComponentEvent>(events[i]);
    events.RemoveAll();
}
}

namespace NRadEngine {
unsigned int CScriptInstance::Update() {
    if (flags.False_(4)) return 0;
    if (flags.True(8, 0)) { context.deltatime = clock->RealTimeDeltaUs(); context.gametime = clock->TotalTime(); }
    else { context.deltatime = clock->TimeDeltaUs(); context.gametime = clock->TotalUnpausedTime(); }
    unsigned int r = Resource()->Update(context);
    flags.SetTo(0x10, r, 0);
    return r;
}
}

namespace NRadEngine {
void CScriptInstance::SetLookupCallback(void *ctx, CPresence *(*fn)(void *, CSymbol64, CSymbol64)) {
    context.lookupcontext = ctx;
    context.lookup = reinterpret_cast<void *(*)(void *, CSymbol64, CSymbol64)>(fn);
}
}

namespace NRadEngine {
unsigned __int64 CScriptInstance::ActiveThreads() const {
    if (initstage < eAllocated) return 0;
    return Resource()->ActiveThreads(context);
}
}

namespace NRadEngine {
void CScriptInstance::SetReal(CSymbol64 name, float v) {
    if (initstage >= eAllocated) Resource()->SetReal(context, name, v);
}
}

namespace NRadEngine {
void CScriptInstance::SetReal2(CSymbol64 name, const C2Vector &v) {
    if (initstage >= eAllocated) Resource()->SetReal2(context, name, v);
}
}

namespace NRadEngine {
void CScriptInstance::SetReal3(CSymbol64 name, const C3Vector &v) {
    if (initstage >= eAllocated) Resource()->SetReal3(context, name, v);
}
}

namespace NRadEngine {
void CScriptInstance::SetReal4(CSymbol64 name, const C4Vector &v) {
    if (initstage >= eAllocated) Resource()->SetReal4(context, name, v);
}
}

namespace NRadEngine {
void CScriptInstance::SetInteger(CSymbol64 name, int v) {
    if (initstage >= eAllocated) Resource()->SetInteger(context, name, v);
}
}

namespace NRadEngine {
void CScriptInstance::SetSymbol(CSymbol64 name, CSymbol64 v) {
    if (initstage >= eAllocated) Resource()->SetSymbol(context, name, v);
}
}

namespace NRadEngine {
void CScriptInstance::SetFlag(CSymbol64 name, bool v) {
    if (initstage >= eAllocated) Resource()->SetFlag(context, name, v);
}
}

namespace NRadEngine {
void CScriptInstance::SetString(CSymbol64 name, const char *v) {
    if (initstage >= eAllocated) Resource()->SetString(context, name, v);
}
}

namespace NRadEngine {
void CScriptInstance::SendEvent(CSymbol64 name, CSymbol64 actor, CSymbol64 nodeid, unsigned short poolidx, CSymbol64 component, unsigned __int64 userdata) {
#ifdef LEQ_BOTH
    if (context.name == ::NLeq::kMenuScript)
        ::NLeq::MenuEvent(*this, name, actor, nodeid, poolidx);
#endif
    Resource()->SendEvent(context, name, actor, nodeid, poolidx, component, userdata);
    flags.Set(0x10);
}
}

namespace NRadEngine {
float CScriptInstance::Real(CSymbol64 name) const {
    if (initstage < eAllocated) return 0.0f;
    return Resource()->Real(context, name);
}
}

namespace NRadEngine {
int CScriptInstance::Integer(CSymbol64 name) const {
    if (initstage < eAllocated) return 0;
    return Resource()->Integer(context, name);
}
}

namespace NRadEngine {

CSymbol64 CScriptInstance::Symbol(CSymbol64 name) const {
    if (initstage < eAllocated) return kEmptySymbol;
    return Resource()->Symbol(context, name);
}

void ProxyHandleError(const int &);

}

namespace NRadEngine {
bool CScriptInstance::Flag(CSymbol64 name) const {
    if (initstage < eAllocated) return false;
    return Resource()->Flag(context, name);
}
}

namespace NRadEngine {
const char *CScriptInstance::String(CSymbol64 name) const {
    if (initstage < eAllocated) return "";
    return Resource()->String(context, name);
}
}

namespace NRadEngine {
unsigned int CScriptInstance::FunctionExists(CSymbol64 name) {
    return Resource()->FunctionExists(context, name);
}
}

namespace NRadEngine {
void CScriptInstance::FunctionSetParam(CSymbol64 fn, CSymbol64 param, const void *a, void *b) {
    flags.flags[0] |= 0x10;
    Resource()->FunctionSetParam(context, fn, param, a, b);
}
}

namespace NRadEngine {
void CScriptInstance::FunctionCall(CSymbol64 functionname, void *sentinel, void *parammem, CSymbol64 callernodeid, CSymbol64 callercomponent, __int64 callerthread)
{
    flags.Set(0x10);
    Resource()->FunctionCall(context, functionname, sentinel, parammem, callernodeid, callercomponent, callerthread);
}
}

namespace NRadEngine {
void CScriptInstance::FunctionRebind(void *sentinel, void *parammem, CSymbol64 callernodeid, CSymbol64 callercomponent, __int64 callerthread)
{
    flags.Set(0x10);
    Resource()->FunctionRebind(context, sentinel, parammem, callernodeid, callercomponent, callerthread);
}
}

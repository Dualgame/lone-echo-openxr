#ifdef LEQ_BOTH
#include "engine/libs/script/leq_menu.h"
#endif
#ifdef LEQ_ANDROID
#include "leq_x64.h"
#endif
#include "script/resource/cscriptresource.h"
#include "essentials/cmemorycontext.h"
#include "essentials/csymbol64.h"
#include "script/scriptutils.h"
#include <new>
#include "engine/libs/os/csysmodule.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/resource/cresourceloader.h"
#include "engine/libs/os/csysfile.h"
#include "engine/libs/os/csysos.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c4vector.h"

namespace NRadEngine {
static __int64 NullFunctionBinding(SScriptThread &)
{
    return 0;
}

__int64 (*CScriptResource::LookupBinding(CSymbol64 name))(SScriptThread &)
{
    RAD_ASSERT(bindings != 0);
    unsigned __int64 index = bindings->FindKey(name);
    if (index != -1)
        return bindings->GetValue(index);
    do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Failed to find script binding for %s", name.String()); } while (0);
    return NullFunctionBinding;
}
}

namespace NRadEngine {
static void NullExpressionBinding(SScriptThread &, void *, void (*)(void *, __int64, int, void *), void (*)(void *, __int64, int, void *))
{
}

void (*CScriptResource::LookupExpression(CSymbol64 name))(SScriptThread &, void *, void (*)(void *, __int64, int, void *), void (*)(void *, __int64, int, void *))
{
    RAD_ASSERT(expbindings != 0);
    unsigned __int64 index = expbindings->FindKey(name);
    if (index != -1)
        return expbindings->GetValue(index);
    do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Failed to find expression binding for %s", name.String()); } while (0);
    return NullExpressionBinding;
}
}

namespace NRadEngine {
int CScriptResource::Count(CSymbol64 type) const
{
    if (!scriptbindings.debugnames)
        return 0;
    char **names;
    int count;
    scriptbindings.debugnames(type, &names, &count);
    return count;
}
}

namespace NRadEngine {
const char *CScriptResource::Name(CSymbol64 type, int idx) const
{
    if (!scriptbindings.debugnames)
        return 0;
    char **names;
    int count;
    scriptbindings.debugnames(type, &names, &count);
    return names[idx];
}
}
namespace NRadEngine {
static void NullSetNodeData(void *, int, void *)
{
}
}

namespace NRadEngine {
static void ScriptError(const char *msg)
{
    do { NWriteLog::WriteLog(NWriteLog::eError, 0, "%s", msg); } while (0);
}
}

namespace NRadEngine {

void CScriptResource::LookupDataBinding(CSymbol64 nodename, const char *varname, int vartype, int *offset, void (**callback)(void *, int, void *))
{
    RAD_ASSERT(setdatabindings != 0);
    RAD_ASSERT(callback != 0);
    RAD_ASSERT(offset != 0);
    *callback = NullSetNodeData;
    *offset = 0;
    unsigned __int64 index = setdatabindings->FindKey(nodename);
    if (index == -1) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "WARNING: Failed to find script setdata binding for %s", nodename.String()); } while (0);
        return;
    }
    setdatabindings->GetValue(index)(nodename, varname, vartype, offset, callback);
}
}

namespace NRadEngine {
void CScriptResource::Reset()
{
    if (handle) {
        CSysModule::Unload(handle, 0);
    }
    handle = 0;
}
}

namespace NRadEngine {
int WriteFileFromSizedMemory(char *, unsigned __int64, const CFixedStringT<512> &);
int CScriptResource::Load(SResourceLoadContext &context)
{
    CSymbol64 assettype = RAD_SYM("StreamingScriptWin7");
    const char *ext = "dll";
    CFixedStringT<512> srcpath;
    CGlobal<CResourceLoader> loader(nullptr);
    RAD_RETURN_ON_ERROR(loader->GetPathForResource(assettype, name, srcpath));

    char *filedata = 0;
    unsigned __int64 filesize = 0;
    unsigned int assetserver = 0;
    handle = 0;
    if (assetserver || CSysFile::FileExists(srcpath, 0)) {
        for (unsigned __int64 i = 0; i < 20; i++) {
            CFixedStringT<512> dstpath;
            CSysOS::TempFileDirectory(dstpath);
            CFixedStringT<512> pname;
            pname.SPrintF("scripts/%llu_%llu.%s", (unsigned __int64)name, i, ext);
            dstpath.Append(CSysFile::kPathSeparator);
            dstpath.Append(pname.Ascii());
            int eres = CSysFile::EnsureParentDirsExist(dstpath);
            do { if (eres != 0) ProxyHandleError(eres); } while (0);
            if (eres != 0)
                continue;
            if (assetserver) {
                CSuppressErrorBreakSelect s_(1);
                int cres = WriteFileFromSizedMemory(filedata, filesize, dstpath);
                do { if (cres != 0) ProxyHandleError(cres); } while (0);
                if (cres != 0)
                    continue;
            } else {
                CSuppressErrorBreakSelect s_(1);
                int cres = CSysFile::CopySourceFile(srcpath, dstpath);
                do { if (cres != 0) ProxyHandleError(cres); } while (0);
                if (cres != 0)
                    continue;
            }
            handle = CSysModule::Load(dstpath, 0, 0, 0);
            if (handle != 0)
                break;
        }
        if (handle == 0)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/script/resource/cscriptresource.cpp", 232, RAD_SYM("RAD:DATA ERROR"), "Failed to load script, too many instances open.");
    } else {
        srcpath.Append(".");
        srcpath.Append(ext);
        handle = CSysModule::Load(srcpath, 0, 0, 0);
        if (handle == 0)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/script/resource/cscriptresource.cpp", 240, RAD_SYM("RAD:CODE ERROR"), "Failed to load script module");
    }

#ifdef LEQ_BOTH
    ::NLeq::MenuScript(name, (void *)handle);
#endif
    void (*setup)(SScriptBindings *) = (void (*)(SScriptBindings *))CSysModule::FindMethod(handle, "setup_bindings");
    if (setup == 0)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/script/resource/cscriptresource.cpp", 246, RAD_SYM("RAD:CODE ERROR"), "Failed to find script bindings setup");

    scriptbindings.errormsg = ScriptError;
    scriptbindings.lookup = (void *(*)(CSymbol64))LookupBinding;
    scriptbindings.lookupdata = (void (*)(CSymbol64, const char *, int, int *, char *))LookupDataBinding;
    scriptbindings.lookupexp = (void *(*)(CSymbol64))LookupExpression;
    scriptbindings.externalfunctionexists = (bool (*)(void *, CSymbol64, CSymbol64, CSymbol64))SScriptBindings::ExternalFunctionExists;
    scriptbindings.externalfunctionsetparam = (void (*)(void *, CSymbol64, CSymbol64, CSymbol64, CSymbol64, void *, void *))SScriptBindings::ExternalFunctionSetParam;
    scriptbindings.externalfunctioncall = (void (*)(void *, CSymbol64, CSymbol64, CSymbol64, void *, void *, __int64))SScriptBindings::ExternalFunctionCall;
    scriptbindings.externalfunctionrebind = (void (*)(void *, CSymbol64, CSymbol64, void *, void *, __int64))SScriptBindings::ExternalFunctionRebind;
    setup(&scriptbindings);
#ifdef LEQ_ANDROID
    // setup_bindings of an x86-64 script stores x86-64 addresses
    for (void **slot = (void **)&scriptbindings; slot < (void **)(&scriptbindings + 1); ++slot)
        *slot = NLeq::X64Native(*slot);
#endif
    return 0;
}
}

namespace NRadEngine {
::NRadEngine::CMap<::NRadEngine::CSymbol64,__int64(__cdecl *)(::NRadEngine::SScriptThread &)> * CScriptResource::bindings;
::NRadEngine::CMap<::NRadEngine::CSymbol64,void(__cdecl *)(__int64,char const *,int,int *,void(__cdecl **)(void *,int,void *))> * CScriptResource::setdatabindings;
::NRadEngine::CMap<::NRadEngine::CSymbol64,void(__cdecl *)(::NRadEngine::SScriptThread &,void *,void(__cdecl *)(void *,__int64,int,void *),void(__cdecl *)(void *,__int64,int,void *))> * CScriptResource::expbindings;
}

namespace NRadEngine {
unsigned int CScriptResource::Allocate(SScriptContext &context)
{
    scriptbindings.alloc(&context);
    return 1;
}
}

namespace NRadEngine {
unsigned int CScriptResource::Initialize(SScriptContext &context)
{
    scriptbindings.init(&context);
    return 1;
}
}

namespace NRadEngine {
unsigned int CScriptResource::Checkpoint(SScriptContext &context, CSymbol64 name)
{
    scriptbindings.checkpoint(&context, name);
    return 1;
}
}

namespace NRadEngine {
unsigned int CScriptResource::AutoRun(SScriptContext &context)
{
    scriptbindings.autorun(&context);
    return 1;
}
}

namespace NRadEngine {
unsigned int CScriptResource::Run(SScriptContext &context)
{
    scriptbindings.run(&context);
    return 1;
}
}

namespace NRadEngine {
unsigned int CScriptResource::Stop(SScriptContext &context)
{
    scriptbindings.stop(&context);
    return 1;
}
}

namespace NRadEngine {
unsigned int CScriptResource::Update(SScriptContext &context)
{
    return scriptbindings.update(&context) > 0;
}
}

namespace NRadEngine {
unsigned int CScriptResource::Shutdown(SScriptContext &context)
{
    scriptbindings.shutdown(&context);
    return 1;
}
}

namespace NRadEngine {
void CScriptResource::SaveScript(SScriptContext &context, void *data, int &size)
{
    scriptbindings.save(&context, (char *)data, &size);
}
}

namespace NRadEngine {
void CScriptResource::LoadScript(SScriptContext &context, void *data, int &size)
{
    scriptbindings.load(&context, (char *)data, &size);
}
}

namespace NRadEngine {
void CScriptResource::RebindFunctionCalls(SScriptContext &context) { RAD_ASSERT(scriptbindings.rebindfunctioncalls); scriptbindings.rebindfunctioncalls(&context); }
}

namespace NRadEngine {
inline int CScriptResource::ThreadCount() const { return scriptbindings.threadcount(); }

unsigned __int64 CScriptResource::ActiveThreads(const SScriptContext &context) const {
    unsigned __int64 count = 0;
    for (int i = 0, iused = ThreadCount(); i < iused; i++) {
        if (context.threads[i].currentnode != -1)
            count++;
    }
    return count;
}
}

namespace NRadEngine {
C2Vector CScriptResource::Real2(const SScriptContext &context, CSymbol64 name) const {
    if (!scriptbindings.get)
        return C2Vector::zero;
    C2Vector v(0.0f);
    scriptbindings.get(const_cast<SScriptContext *>(&context), name, RAD_SYM("real2"), (char *)&v);
    return v;
}
}

namespace NRadEngine {
C3Vector CScriptResource::Real3(const SScriptContext &context, CSymbol64 name) const {
    if (!scriptbindings.get)
        return C3Vector::zero;
    C3Vector v(0.0f);
    scriptbindings.get(const_cast<SScriptContext *>(&context), name, RAD_SYM("real3"), (char *)&v);
    return v;
}
}

namespace NRadEngine {
C4Vector CScriptResource::Real4(const SScriptContext &context, CSymbol64 name) const {
    if (!scriptbindings.get)
        return C4Vector::zero;
    C4Vector v(0.0f);
    scriptbindings.get(const_cast<SScriptContext *>(&context), name, RAD_SYM("real4"), (char *)&v);
    return v;
}
}

namespace NRadEngine {
void CScriptResource::SetReal(SScriptContext &context, CSymbol64 name, float value)
{
    if (scriptbindings.set)
        scriptbindings.set(&context, name, RAD_SYM("REAL"), (char *)&value);
}
}

namespace NRadEngine {
void CScriptResource::SetReal2(SScriptContext &context, CSymbol64 name, const C2Vector &value)
{
    if (scriptbindings.set)
        scriptbindings.set(&context, name, RAD_SYM("REAL2"), (char *)&value);
}
}

namespace NRadEngine {
void CScriptResource::SetReal3(SScriptContext &context, CSymbol64 name, const C3Vector &value)
{
    if (scriptbindings.set)
        scriptbindings.set(&context, name, RAD_SYM("REAL3"), (char *)&value);
}
}

namespace NRadEngine {
void CScriptResource::SetReal4(SScriptContext &context, CSymbol64 name, const C4Vector &value)
{
    if (scriptbindings.set)
        scriptbindings.set(&context, name, RAD_SYM("REAL4"), (char *)&value);
}
}

namespace NRadEngine {
void CScriptResource::SetInteger(SScriptContext &context, CSymbol64 name, int value)
{
    if (scriptbindings.set)
        scriptbindings.set(&context, name, RAD_SYM("INT"), (char *)&value);
}
}

namespace NRadEngine {
void CScriptResource::SetSymbol(SScriptContext &context, CSymbol64 name, CSymbol64 value)
{
    if (scriptbindings.set)
        scriptbindings.set(&context, name, RAD_SYM("SYMBOL"), (char *)&value);
}
}

namespace NRadEngine {
void CScriptResource::SetFlag(SScriptContext &context, CSymbol64 name, bool value)
{
    if (scriptbindings.set)
        scriptbindings.set(&context, name, RAD_SYM("FLAG"), (char *)&value);
}
}

namespace NRadEngine {
void CScriptResource::SetString(SScriptContext &context, CSymbol64 name, const char *value)
{
    if (scriptbindings.set)
        scriptbindings.set(&context, name, RAD_SYM("STRING"), (char *)&value);
}
}

namespace NRadEngine {
void CScriptResource::SendEvent(SScriptContext &context, CSymbol64 name, CSymbol64 actor, CSymbol64 nodeid, unsigned short poolidx, CSymbol64 component, unsigned __int64 userdata)
{
    SScriptEvent event;
    event.name = name;
    event.actor = actor;
    event.nodeid = nodeid;
    event.poolidx = poolidx;
    event.component = component;
    event.userdata = userdata;
    scriptbindings.sendevent(&context, &event);
}
}

namespace NRadEngine {
unsigned int CScriptResource::FunctionExists(SScriptContext &context, CSymbol64 name)
{
    if (scriptbindings.functionexists) return scriptbindings.functionexists(&context, name);
    return 0;
}
}

namespace NRadEngine {
void CScriptResource::FunctionSetParam(SScriptContext &context, CSymbol64 functionname, CSymbol64 paramname, const void *val, void *parammem)
{
    if (scriptbindings.functionsetparam)
        scriptbindings.functionsetparam(&context, functionname, paramname, val, parammem);
}
}

namespace NRadEngine {
void CScriptResource::FunctionCall(SScriptContext &context, CSymbol64 functionname, void *sentinel, void *parammem, CSymbol64 callernodeid, CSymbol64 callercomponent, __int64 callerthread) {
    if (scriptbindings.functioncall)
        scriptbindings.functioncall(&context, functionname, sentinel, parammem, callernodeid, callercomponent, callerthread);
}
}

namespace NRadEngine {
void CScriptResource::FunctionRebind(SScriptContext &context, void *sentinel, void *parammem, CSymbol64 callernodeid, CSymbol64 callercomponent, __int64 callerthread) {
    if (scriptbindings.functioncall)
        scriptbindings.functionrebind(&context, sentinel, parammem, callernodeid, callercomponent, callerthread);
}
}

namespace NRadEngine {
float CScriptResource::Real(const SScriptContext &context, CSymbol64 name) const
{
    if (!scriptbindings.get)
        return 0.0f;
    float value;
    scriptbindings.get(const_cast<SScriptContext *>(&context), name, RAD_SYM("REAL"), (char *)&value);
    return value;
}
}

namespace NRadEngine {
int CScriptResource::Integer(const SScriptContext &context, CSymbol64 name) const
{
    if (!scriptbindings.get)
        return 0;
    int value;
    scriptbindings.get(const_cast<SScriptContext *>(&context), name, RAD_SYM("INT"), (char *)&value);
    return value;
}
}

namespace NRadEngine {
CSymbol64 CScriptResource::Symbol(const SScriptContext &context, CSymbol64 name) const
{
    if (!scriptbindings.get)
        return kEmptySymbol;
    CSymbol64 value;
    scriptbindings.get(const_cast<SScriptContext *>(&context), name, RAD_SYM("SYMBOL"), (char *)&value);
    return value;
}
}

namespace NRadEngine {
bool CScriptResource::Flag(const SScriptContext &context, CSymbol64 name) const
{
    if (!scriptbindings.get)
        return false;
    bool value;
    scriptbindings.get(const_cast<SScriptContext *>(&context), name, RAD_SYM("FLAG"), (char *)&value);
    return value;
}
}

namespace NRadEngine {
const char *CScriptResource::String(const SScriptContext &context, CSymbol64 name) const
{
    if (!scriptbindings.get)
        return "";
    const char *value;
    scriptbindings.get(const_cast<SScriptContext *>(&context), name, RAD_SYM("STRING"), (char *)&value);
    return value;
}
}

namespace NRadEngine {
void CScriptResource::InitializeBindings()
{
    bindings = new (CMemoryContext::Current().Alloc(sizeof(CMap<CSymbol64, __int64 (__cdecl *)(SScriptThread &)>))) CMap<CSymbol64, __int64 (__cdecl *)(SScriptThread &)>();
    setdatabindings = new (CMemoryContext::Current().Alloc(sizeof(CMap<CSymbol64, void (__cdecl *)(__int64, char const *, int, int *, void (__cdecl **)(void *, int, void *))>))) CMap<CSymbol64, void (__cdecl *)(__int64, char const *, int, int *, void (__cdecl **)(void *, int, void *))>();
    expbindings = new (CMemoryContext::Current().Alloc(sizeof(CMap<CSymbol64, void (__cdecl *)(SScriptThread &, void *, void (__cdecl *)(void *, __int64, int, void *), void (__cdecl *)(void *, __int64, int, void *))>))) CMap<CSymbol64, void (__cdecl *)(SScriptThread &, void *, void (__cdecl *)(void *, __int64, int, void *), void (__cdecl *)(void *, __int64, int, void *))>();
}
}

namespace NRadEngine {
void CScriptResource::ShutdownBindings()
{
    if (bindings) {
        RAD_DELETE(bindings);
    }
    bindings = 0;
    if (setdatabindings) {
        RAD_DELETE(setdatabindings);
    }
    setdatabindings = 0;
    if (expbindings) {
        RAD_DELETE(expbindings);
    }
    expbindings = 0;
}
}

namespace NRadEngine {
void CScriptResource::BindFunction(CSymbol64 name, __int64 (*callback)(SScriptThread &), void (*setdata)(__int64, const char *, int, int *, void (**)(void *, int, void *)))
{
    bindings->AddKey(name, callback);
    setdatabindings->AddKey(name, setdata);
}
}

namespace NRadEngine {
void CScriptResource::BindExpression(CSymbol64 name, void (*callback)(SScriptThread &, void *, void (*)(void *, __int64, int, void *), void (*)(void *, __int64, int, void *)))
{
    expbindings->AddKey(name, callback);
}
}

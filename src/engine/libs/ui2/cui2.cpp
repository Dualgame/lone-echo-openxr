#include "ui2/cui2.h"
#include "essentials/cmemorycontext.h"
#include "essentials/callocatorselect.h"
#include "error/errormacros.h"
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/json/json.h"
#include "containers/cfixedstring.h"
#include "engine/libs/ui2/cuicanvasinstance.h"
#include "engine/libs/gui/gui.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/multicore/ctaskscheduler.h"
#include "engine/libs/multicore/parallelmap.h"
#include "engine/libs/gs/cgrenderer.h"
#include "engine/libs/gs/cguirenderer.h"

namespace NRadEngine {
NRadEngine::CUI2::CUI2()
    : instances(NRadEngine::CMemParmsT<unsigned __int64>(0, 0x20, NRadEngine::CMemoryContext::CurrentPtr()))
{
}
}

namespace NRadEngine {
CUI2::~CUI2()
{
}
}

namespace NRadEngine {
void CUI2::Initialize() { methodqueue.Initialize(0x100, 0x4000, CMemoryContext::Current()); }
}

namespace NRadEngine {
void CUI2::Shutdown()
{
    methodqueue.Shutdown();
    CAllocatorSelect as_(&CMemoryContext::System());
    OutputError(fontcache.Shutdown(), NWriteLog::eError);
}
}

namespace NRadEngine {
void CUI2::Update() {
    RAD_ASSERT(Initialized());
    methodqueue.InvokeMethods();
    const NRadGui::RadGuiState state = NRadGui::GetRadGuiState();
    for (CUICanvasInstance *instance : instances)
        instance->Update();
    NRadGui::RadGuiSetState(state);
}
}

namespace NRadEngine {
extern const unsigned __int64 kUIRenderMT;
void CUI2::Render() {
    RAD_ASSERT(Initialized());
    if (kUIRenderMT) {
        CGlobal<CTaskScheduler> scheduler(0);
        if (instances.Used() > 0)
            scheduler->ForceWakeAutoSleepKernels();
    }
    CGlobal<CGRenderer> renderer(0);
    renderer->UI().BeginFrame();
    if (kUIRenderMT) {
        ParallelMap(instances, [](CUICanvasInstance *&instance) { instance->Render(); });
    } else {
        for (CUICanvasInstance *instance : instances)
            instance->Render();
    }
    renderer->UI().EndFrame();
}
}

namespace NRadEngine {
void CUI2::AddInstance(CUICanvasInstance *instance) {
    instances.Grow(instance);
}
}

namespace NRadEngine {
void CUI2::RemoveInstance(CUICanvasInstance *instance) {
    for (unsigned __int64 i = 0; i < instances.Used(); ++i) {
        if (instances[i] == instance) {
            instances.SwapEntries(i, instances.Used() - 1);
            instances.RemoveLast();
            break;
        }
    }
}
}

namespace NRadEngine {
int CUI2::AddFont(CSymbol64 assetname, CSymbol64 fontname, CSymbol64 stylename, unsigned __int64 languageid) {
    RAD_RETURN_ON_ERROR(fontcache.AddFont(assetname, fontname, stylename, languageid));
    return 0;
}
}
#ifdef LEQ_ANDROID
// see leq_font.h
namespace NRadEngine { unsigned __int64 ActiveLanguage(); }  // ctranslatetext.cpp
#define LEQ_FONT_NEEDED(language) && ActiveLanguage() == language
#else
#define LEQ_FONT_NEEDED(language)
#endif
namespace NRadEngine {
int CUI2::LoadFonts(const char *jsonpath) {
    CJson json;
    RAD_RETURN_ON_ERROR(CJson::LoadFromSourceDb(json, jsonpath));
    for (unsigned __int64 i = 0, iused = json.Count("fonts"); i < iused; ++i) {
        CSymbol64 assetname = json.Symbol(MakeTStrPrintF<512>("fonts[%llu]|assetname", i).Ascii(), kEmptySymbol, 0);
        CSymbol64 fontname = json.Symbol(MakeTStrPrintF<512>("fonts[%llu]|fontname", i).Ascii(), kEmptySymbol, 0);
        CSymbol64 stylename = json.Symbol(MakeTStrPrintF<512>("fonts[%llu]|stylename", i).Ascii(), kEmptySymbol, 0);
        RAD_RETURN_ON_ERROR(AddFont(assetname, fontname, stylename, 0));
        CSymbol64 japaneseasset = json.Symbol(MakeTStrPrintF<512>("fonts[%llu]|japaneseasset", i).Ascii(), kEmptySymbol, 0);
        if (japaneseasset != kEmptySymbol LEQ_FONT_NEEDED(0x12))
            RAD_RETURN_ON_ERROR(AddFont(japaneseasset, fontname, stylename, 0x12));
        CSymbol64 koreanasset = json.Symbol(MakeTStrPrintF<512>("fonts[%llu]|koreanasset", i).Ascii(), kEmptySymbol, 0);
        if (koreanasset != kEmptySymbol LEQ_FONT_NEEDED(0x13))
            RAD_RETURN_ON_ERROR(AddFont(koreanasset, fontname, stylename, 0x13));
        CSymbol64 chinesesimplified = json.Symbol(MakeTStrPrintF<512>("fonts[%llu]|chinesesimplifiedasset", i).Ascii(), kEmptySymbol, 0);
        if (chinesesimplified != kEmptySymbol LEQ_FONT_NEEDED(0x14))
            RAD_RETURN_ON_ERROR(AddFont(chinesesimplified, fontname, stylename, 0x14));
    }
    return 0;
}
}

#include "game/r14net/r14netgame/r14mpsettings.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { namespace R14MP { struct SR14SettingsKey; }}}
namespace NRadEngine { namespace NRadGame { namespace R14MP {
struct SR14SettingsKey {
public:
    ::NRadEngine::CSymbol64 namesym;
    ::NRadEngine::CFixedStringT<64> name;
    unsigned int operator<(const ::NRadEngine::NRadGame::R14MP::SR14SettingsKey &) const;
    unsigned int operator>(const ::NRadEngine::NRadGame::R14MP::SR14SettingsKey &) const;
};
}}}
static_assert(sizeof(::NRadEngine::NRadGame::R14MP::SR14SettingsKey) == 72, "sizeof NRadEngine::NRadGame::R14MP::SR14SettingsKey");
static_assert(offsetof(::NRadEngine::NRadGame::R14MP::SR14SettingsKey, namesym) == 0, "offsetof NRadEngine::NRadGame::R14MP::SR14SettingsKey::namesym");
static_assert(offsetof(::NRadEngine::NRadGame::R14MP::SR14SettingsKey, name) == 8, "offsetof NRadEngine::NRadGame::R14MP::SR14SettingsKey::name");
#include "engine/libs/error/errormacros.h"
#include "engine/libs/json/cjsoninspectorread.h"
#include "engine/libs/json/json.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/io/cfilesp.h"
#include "engine/libs/os/csysfile.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/io/cfiletypes.h"
#include "engine/libs/gui/gui.h"
#include "engine/libs/gui/cguiinspector.h"
namespace NRadEngine { namespace NRadGame { namespace R14MP {
inline unsigned int SR14SettingsKey::operator<(const SR14SettingsKey &k) const { return namesym < k.namesym; }
inline unsigned int SR14SettingsKey::operator>(const SR14SettingsKey &k) const { return namesym > k.namesym; }
}}}

namespace NRadEngine {
namespace NRadGame { namespace R14MP {
template <class T> static int LoadSettings(const char *path, const char *filename, T &settings, CJson *injson)
{
    CJson json;
    CJson &pjson = !injson ? json : *injson;
    CFixedStringT<512> jsonconfigmp;
    jsonconfigmp.SPrintF("%s|%s", path, filename);
    RAD_RETURN_ON_ERROR(CJson::LoadFromSourceDb(pjson, jsonconfigmp));
    CJsonInspectorRead read(pjson, 0, CMemoryContext::System());
    return settings.Inspect(read);
}
}}
}

namespace NRadEngine {
namespace NRadGame { namespace R14MP {
static void EnumerateSettings(const CFixedStringT<512> &path, CTableXT<CFixedStringT<64> > &levels)
{
    CTable<CFixedStringT<512> > files(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()));
    CTable<CFixedStringT<512> > dirs(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()));
    files.SetAllocator(CMemoryContext::System());
    dirs.SetAllocator(CMemoryContext::System());
    RAD_CHECK_NOBREAK(CSysFile::EnumerateDirectory(path, &files, &dirs, "*"));
    for (unsigned __int64 i = 0; i < files.Used(); ++i) {
        if (!files[i].EndsWith(".json", 0)) {
            files.Remove(i);
            --i;
            continue;
        }
        const unsigned __int64 sliceidx = files[i].LastIndexOf(CFileSp::PathSeparator());
        RAD_ASSERT(sliceidx != (unsigned __int64)-1);
        files[i] = files[i].SubString(sliceidx + 1, files[i].Length());
        levels.Grow(CFixedStringT<64>(files[i].Ascii()));
    }
}
}}
}

namespace NRadEngine {
namespace NRadGame { namespace R14MP {
static void EnumerateSettings(const char *path, CMapXT<SR14SettingsKey, SR14MPSettings> &settings)
{
    CFixedStringT<512> basepath(CGlobal<CFileTypes>(0)->GetSourceDbDirectory());
    CFixedStringT<512> loadoutpath(basepath + path);
    CFileSp::ResolvePathSeparator(loadoutpath, 0);
    CTableXT<CFixedStringT<64> > loadouts(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()));
    loadouts.SetAllocator(CMemoryContext::System());
    EnumerateSettings(loadoutpath, loadouts);
    for (unsigned __int64 i = 0, used = loadouts.Used(); i < used; ++i) {
        SR14SettingsKey key;
        key.name = loadouts[i];
        key.namesym = loadouts[i].ToSymbol(1, 0);
        settings.AddKey(key, SR14MPSettings());
    }
}
}}
}

namespace NRadEngine {
namespace NRadGame { namespace R14MP {
static CJson *kBaseJsonSettings;
static CJson *kBaseSpectatorSettings;
static SR14MPSettings *kBaseSettings;
static SR14MPSpectatorSettings *kSpectatorSettings;
static SR14MPSettings *kActiveSettings;
static CMapXT<SR14SettingsKey, SR14MPSettings> *kLoadoutSettings;
static int kCurrSetting = 0;

typedef CMapXT<SR14SettingsKey, SR14MPSettings> CLoadoutSettings;

int InitializeSettings(unsigned int isserver)
{
    kLoadoutSettings = RAD_NEW(CLoadoutSettings)(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()));
    kBaseJsonSettings = RAD_NEW(CJson)();
    kBaseSpectatorSettings = RAD_NEW(CJson)();
    const char *path = "/game/json/r14/config/";
    const char *loadoutpath = "/game/json/r14/config/loadouts/";
    kBaseSettings = RAD_NEW(SR14MPSettings)();
    kSpectatorSettings = RAD_NEW(SR14MPSpectatorSettings)();
    const char *basename = "mp_server_config.json";
    if (isserver)
        RAD_RETURN_ON_ERROR(LoadSettings(path, basename, *kBaseSettings, kBaseJsonSettings));
    kBaseJsonSettings->EnableCache();
    RAD_RETURN_ON_ERROR(LoadSettings(path, "mp_spectator_settings.json", *kSpectatorSettings, kBaseSpectatorSettings));
    SR14SettingsKey basekey;
    basekey.name = basename;
    basekey.namesym = basekey.name.ToSymbol(1, 0);
    kLoadoutSettings->AddKey(basekey, *kBaseSettings);
    if (isserver)
        EnumerateSettings(loadoutpath, *kLoadoutSettings);
    for (unsigned __int64 fileidx = 1, used = kLoadoutSettings->Used(); fileidx < used; ++fileidx) {
        SR14MPSettings &setting = kLoadoutSettings->GetValue(fileidx);
        const SR14SettingsKey &key = kLoadoutSettings->GetKeyID(fileidx);
        setting = *kBaseSettings;
        RAD_RETURN_ON_ERROR(LoadSettings(loadoutpath, key.name.Ascii(), setting, (CJson *)nullptr));
    }
    kLoadoutSettings->Prepare();
    kActiveSettings = RAD_NEW(SR14MPSettings)();
    *kActiveSettings = *kBaseSettings;
    SR14SettingsKey activekey;
    unsigned __int64 idx = 0;
    activekey.namesym = CSymbol64(CSymbol64::CalculateSymbolValue(basename, -1, 1, (unsigned __int64)-1, 1));
    if (kLoadoutSettings->FindKey(activekey, idx))
        kCurrSetting = (int)idx;
    return 0;
}
}}
}

namespace NRadEngine {
namespace NRadGame { namespace R14MP {
void ShutdownSettings()
{
    RAD_DELETE(kLoadoutSettings);
    RAD_DELETE(kBaseJsonSettings);
    RAD_DELETE(kActiveSettings);
    RAD_DELETE(kBaseSettings);
    RAD_DELETE(kSpectatorSettings);
    RAD_DELETE(kBaseSpectatorSettings);
}
}}
}

namespace NRadEngine { namespace NRadGame { namespace R14MP {
SR14MPSpectatorSettings &SpectatorSettings() { return *kSpectatorSettings; }
}}}

namespace NRadEngine { namespace NRadGame { namespace R14MP {
SR14MPSettings &Settings() { return *kActiveSettings; }
}}}

namespace NRadEngine {
namespace NRadGame { namespace R14MP {
float RealSetting(CSymbol64 path) { return kBaseJsonSettings->Real(path, 0.0f); }
} }
}

namespace NRadEngine { namespace NRadGame { namespace R14MP {
__int64 IntSetting(CSymbol64 path) { return kBaseJsonSettings->Int(path, 0); }
}}}

namespace NRadEngine { namespace NRadGame { namespace R14MP {
__int64 FlagSetting(CSymbol64 path) { return kBaseJsonSettings->Boolean(path, 0); }
}}}

namespace NRadEngine {
namespace NRadGame { namespace R14MP {
void ApplySettings(const SR14MPSettings &settings, CSymbol64 category)
{
    unsigned __int64 idx;
    SR14SettingsKey key;
    key.namesym = category;
    if (kLoadoutSettings->FindKey(key, idx)) {
        kLoadoutSettings->GetValue(idx) = settings;
        if (kLoadoutSettings->GetKeyID(idx).namesym == category)
            *kActiveSettings = settings;
    }
}
}}
}

namespace NRadEngine { namespace NRadGame {
namespace R14MP {
CSymbol64 ActiveSettingCategory() { return kLoadoutSettings->GetKeyID(kCurrSetting).namesym; }
}
}}

namespace NRadEngine {
namespace NRadGame { namespace R14MP {
void SetActiveSettingCategory(CSymbol64 category)
{
    unsigned __int64 idx;
    SR14SettingsKey key;
    key.namesym = category;
    if (kLoadoutSettings->FindKey(key, idx)) {
        kCurrSetting = (int)idx;
        *kActiveSettings = kLoadoutSettings->GetValue(kCurrSetting);
    }
}
}}
}

namespace NRadEngine { namespace NRadGame { namespace R14MP {
#ifndef LEQ_ANDROID  // the PC linker dropped it: no user, and it calls functions that src/ does not have
static bool LoadOutUI(SR14MPSettings &settings) {
    CGuiInspector inspector;
    return inspector.Output(settings);
}
#endif

unsigned int LoadoutLabels(CFixedTable<const char *, 64> &labels) {
    labels.RemoveAll();
    for (unsigned __int64 i = 0, used = kLoadoutSettings->Used(); i < used; ++i) {
        const char *label = kLoadoutSettings->GetKeyID(i).name.Ascii();
        labels.Grow(label);
    }
    return labels.Used() > 0;
}

#ifndef LEQ_ANDROID  // the PC linker dropped it: no user, and it calls functions that src/ does not have
void ServerSettingsUI() {
    bool changed = false;
    kActiveSettings->changed = 0;
    kActiveSettings->loadoutchanged = 0;
    NRadGui::Begin("Server Settings", NULL, CFlagsT<unsigned int, 1>(0));
    CFixedTable<const char *, 64> labels;
    for (unsigned __int64 i = 0, used = kLoadoutSettings->Used(); i < used; ++i) {
        const char *label = kLoadoutSettings->GetKeyID(i).name.Ascii();
        labels.Grow(label);
    }
    bool loadoutchanged = false;
    if (labels.Used()) {
        loadoutchanged = NRadGui::Combo_("Load out", &kCurrSetting, &labels[0], (unsigned int)labels.Used(), -1);
        do { } while (0);
        SR14MPSettings &setting = kLoadoutSettings->GetValue(kCurrSetting);
        changed = LoadOutUI(setting);
        NRadGui::Begin("Spectator Settings", NULL, CFlagsT<unsigned int, 1>(0));
        CGuiInspector inspector;
        changed = changed || inspector.Output(*kSpectatorSettings);
        NRadGui::End();
    }
    NRadGui::End();
    if (loadoutchanged || changed)
        *kActiveSettings = kLoadoutSettings->GetValue(kCurrSetting);
    kActiveSettings->loadoutchanged = loadoutchanged;
    kActiveSettings->changed = changed;
}
#endif
}}}

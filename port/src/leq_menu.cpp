#ifdef LEQ_BOTH
#include "engine/libs/script/leq_menu.h"
#include <windows.h>
#include <mutex>
#include <string.h>
#include "engine/libs/components/ccanvasuics.h"
#include "engine/libs/script/cscriptinstance.h"
#include "game/r14/r14game/cr14game.h"
#include "leq_os.h"
#include "leq_platform.h"

namespace NLeq {
using namespace ::NRadEngine;
NRadGame::CR14Game *Game();  // leq_game.cpp
const CSymbol64 kMenuScript = RAD_SYM("menu_central_region_settings");
static const int kPage = 6;  // GRAPHICS (3/3)

static std::mutex gLock;  // scripts run on several threads
static bool gRow;
static CCanvasUICS *gCanvas;
static SCompactPoolHandle gComponent;
static unsigned gShown;
static ULONGLONG gClicked;

void MenuScript(CSymbol64 script, void *module) {
    char value[kPropertySize];
    if (script != kMenuScript || (Property("debug.leq.menu", value) && value[0] == '0'))  // LEQ_MENU=0: the menu as it was, to compare
        return;
    // ShowButtons(count = 1) of page 6: mov dword ptr [rax + 4], 1
    static const unsigned char kWas[7] = {0xc7, 0x40, 0x04, 1, 0, 0, 0};
    const IMAGE_NT_HEADERS *pe = (const IMAGE_NT_HEADERS *)((const char *)module + ((const IMAGE_DOS_HEADER *)module)->e_lfanew);
    unsigned char *at = (unsigned char *)module + 0xe447;
    DWORD old;
    const bool known = pe->FileHeader.TimeDateStamp == 0x5c369bf2 && pe->OptionalHeader.SizeOfImage == 0x56000;
    if (!known || (memcmp(at, kWas, 3) || memcmp(at + 4, kWas + 4, 3)) || !VirtualProtect(at, sizeof(kWas), PAGE_EXECUTE_READWRITE, &old)) {
        Log("menu: another settings script, no line for the renderer");
        return;
    }
    at[3] = 2;
    VirtualProtect(at, sizeof(kWas), old, &old);
    FlushInstructionCache(GetCurrentProcess(), at, sizeof(kWas));
    std::lock_guard<std::mutex> l(gLock);
    gRow = true;
}

static void Show(CCanvasUICS *canvas, SCompactPoolHandle component, unsigned renderer) {
    canvas->SetText(component, RAD_SYM("settings2b"), renderer == 1 ? "Vulkan" : "DirectX 11");
}

void MenuText(CSymbol64 script, CCanvasUICS *canvas, SCompactPoolHandle component, CSymbol64 element, const char *text) {
    if (script != kMenuScript || element != RAD_SYM("settings1a") || strcmp(text, "Sharpening") || !Game())  // only page 6 writes that
        return;
    std::lock_guard<std::mutex> l(gLock);
    if (!gRow)
        return;
    gCanvas = canvas, gComponent = component, gShown = Game()->gfxsettings.renderer;
    canvas->SetText(component, RAD_SYM("settings2a"), "Renderer (after restart)");
    Show(canvas, component, gShown);
}

void MenuEvent(CScriptInstance &script, CSymbol64 event, CSymbol64 actor, CSymbol64 node, unsigned short poolidx) {
    if (script.context.name != kMenuScript || (event != RAD_SYM("activate_left2") && event != RAD_SYM("activate_right2")) || script.Integer(RAD_SYM("page")) != kPage)
        return;
    const CSymbol64 self = script.Symbol(RAD_SYM("self"));  // the script's own test: an event for this copy of it
    if ((actor != self && node != self) || (int)poolidx != script.Integer(RAD_SYM("self_poolidx")))
        return;
    std::lock_guard<std::mutex> l(gLock);
    const ULONGLONG now = GetTickCount64();
    if (!gRow || !gCanvas || !Game() || now - gClicked < 150)
        return;
    gClicked = now, gShown = gShown != 1;
    Game()->gfxsettings.renderer = gShown;  // only read at the start
    Game()->LeqSaveSettings();  // at once, from the script's thread like the menu's own R14SaveSettingsNode: the next thing the player does is to end the game
    Show(gCanvas, gComponent, gShown);
    Log("menu: renderer %s, from the next start", gShown ? "Vulkan" : "Direct3D 11");
}
}
#endif

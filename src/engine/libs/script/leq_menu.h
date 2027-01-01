#pragma once
// The line "Renderer (after restart): DirectX 11 / Vulkan" on the page GRAPHICS (3/3) of the game's menu, PC exe with both renderers only.
// The page is a script of the game, compiled to a DLL: menu_central_region_settings. Its five lines are texts of a canvas, and page 6 (GRAPHICS 3/3) uses the first one only ("Sharpening"); the
// script clears all lines before each page and does nothing for a click on lines 2 to 5 there. So the second line is ours: no data of the game changes, one number of the loaded script does (in memory).
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/containers/ccompactpool.h"
namespace NRadEngine {
class CCanvasUICS;
class CScriptInstance;
}
namespace NLeq {
void MenuScript(::NRadEngine::CSymbol64 script, void *module);  // after the script's DLL is loaded: shows the arrows of two lines, not of one
void MenuText(::NRadEngine::CSymbol64 script, ::NRadEngine::CCanvasUICS *canvas, ::NRadEngine::SCompactPoolHandle component, ::NRadEngine::CSymbol64 element, const char *text);  // after a script wrote a text
void MenuEvent(::NRadEngine::CScriptInstance &script, ::NRadEngine::CSymbol64 event, ::NRadEngine::CSymbol64 actor, ::NRadEngine::CSymbol64 node, unsigned short poolidx);         // before a script gets an event
extern const ::NRadEngine::CSymbol64 kMenuScript;
}

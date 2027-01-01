#include "containers/cfixedstring.h"
#include "engine/libs/containers/cmainargs.h"
#include "engine/libs/crt/crt0.h"
#include "engine/libs/os/csysfile.h"
#include "engine/libs/os/csysinfo.h"
#include "engine/libs/os/csyswindow.h"
#include "engine/libs/simd/intrin.h"
#include "essentials/cmemory.h"
#include "essentials/cmemorycontext.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/broadcast/cbroadcaster.h"
#include "engine/libs/netservice/cnsprovider.h"
#include "game/r14/r14game/cr14game.h"

extern "C" const int gMemoryConstructor = 0;
extern "C" const int gBugSplatShowDialog = 1;
namespace NRadEngine {
using namespace NRadGame;
__int64 Main_(const char *argv)
{
    CMainArgs args(argv);
    const char *title = "Lone Echo/Echo Arena";
#ifdef LEQ_ANDROID
    const unsigned int extensions = eSSE4_1 | eSSE4_2;
#else
    const unsigned int extensions = eSSE4_1 | eSSE4_2 | eAVX;
#endif
    if ((QueryCPUExtensions() & extensions) != extensions) {
        CSysWindow::ShowMessageBox(nullptr, "CPU doesn't meet the minimum spec. The game needs the SSE4.1/SSE4.2/AVX instruction sets to run. You'll need to upgrade your CPU to Oculus' minimum spec to play.", title);
        CRT0::Exit(-40);
    }
    do {
        NWriteLog::WriteLog(NWriteLog::eInfo, 0, "==========================================================\n R14\n==========================================================");
    } while (0);
    CR14Game *game = RAD_NEW(CR14Game)(args);
    game->SetAppName("Lone Echo");
    CFixedStringT<512> fullpath;
    CSysInfo::GetExecutableFile(fullpath);
    CFixedStringT<512> basename;
    CSysFile::GetBaseName(basename, fullpath);
    if (basename.ToLower() == "echoarena.exe")
        game->SetMultiplayerApp();
    game->Run();
    const __int64 returncode = game->ReturnCode();
    RAD_DELETE(game);
    return returncode;
}
}

#include "engine/libs/debug/logging/cdebugcrashreport.h"
#include "engine/libs/os/csysos.h"
#ifndef LEQ_ANDROID
#include <windows.h>
#endif
namespace NRadEngine {
__int64 Main(const char *argv) {
    __int64 retval = 0;
    __try {
        retval = Main_(argv);
    } __except (CDebugCrashReport::ExceptionHandler("RADStudios-RAD14Programmers", "RAD Studios - RAD14 Programmers", GetExceptionInformation())) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Crash detected while running the game, a programmer has been emailed"); } while (0);
        CSysOS::HardExit(1);
    }
    return retval;
}
}

namespace NRadEngine {
template CTableA<char, 0>::CTableA(const CMemParmsT<unsigned __int64> &);
}

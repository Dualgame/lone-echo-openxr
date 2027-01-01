// Android twin of csysmodule_win.cpp
#ifndef __ANDROID__
#error "only for the Quest: on PC pnsovr.dll checks whether the account owns the game"
#endif
#include "containers/cfixedstring.h"
#include "error/errormacros.h"
#include "io/cfilesp.h"
#include "os/csysmodule.h"
#include "plugin/cmodulemethods.h"
#include "leq_platform.h"
#include "leq_x64.h"
#include "os/csysfile.h"
#include <dlfcn.h>

namespace NRadEngine {
// pnsovr.dll is the client of the Oculus PC service (user, friends, and the check that the account owns the game); the headset has no such service.
// In its place stands an empty provider: every method exists and returns 0 (no friends, no microphone). Single player asks for no more. Nothing here
// checks the ownership.
static const unsigned __int64 kLocalProvider = 2;
static __int64 LocalProviderMethod() { return 0; }

unsigned __int64 CSysModule::Load(const CFixedStringT<512> &module, void *data, unsigned int main, unsigned int findfirst) {
    unsigned __int64 library = findfirst ? FindModule(module.data) : 0;
    if (library)
        return library;
    // The level scripts are x86-64 DLLs: port/src/leq_x64.h runs them. Bit 0 marks such a handle.
    CFixedStringT<512> path = module;
    if (CSysFile::FileExists(path, 0)) {
        library = (unsigned __int64)NLeq::X64LoadFile(path.data);
        return library ? library | 1 : 0;
    }
    const CFixedStringT<512> filename(CFileSp::PathFileName(path));
    if (filename.Equal("pnsovr.dll", 0)) {
        NLeq::Log("platform provider: none, local stand-in");
        return kLocalProvider;
    }
    library = (unsigned __int64)::dlopen(module.data, RTLD_NOW);
    if (library && main) {
        CModuleMethod<int (*)(const void *), CRadPluginMainName> pluginmain(library);
        if (pluginmain.Valid()) {
            const int err = pluginmain(data);
            if (err != 0)
                ProxyHandleError(err);
        }
    }
    return library;
}
void CSysModule::Unload(unsigned __int64 module, unsigned int shutdown) {
    if (!module || module == kLocalProvider)
        return;
    if (module & 1)
        return NLeq::X64Unload((NLeq::SX64Image *)(module - 1));
    if (shutdown) {
        CModuleMethod<int (*)(), CRadPluginShutdownName> pluginshutdown(module);
        if (pluginshutdown.Valid())
            pluginshutdown();
    }
    ::dlclose((void *)module);
}
char *CSysModule::FindMethod(unsigned __int64 module, const char *name) {
    if (module == kLocalProvider)
        return (char *)LocalProviderMethod;
    if (module & 1)
        return name ? (char *)NLeq::X64Native(NLeq::X64Export((NLeq::SX64Image *)(module - 1), name)) : 0;
    return name && module ? (char *)::dlsym((void *)module, name) : 0;
}
unsigned __int64 CSysModule::FindModule(const char *name) { return (unsigned __int64)::dlopen(name, RTLD_NOW | RTLD_NOLOAD); }
// The engine derives the project folder from the folder of the exe (<project>\bin\win7)
void CSysModule::GetModuleFile(unsigned __int64, CFixedStringT<512> &path) {
    path = NLeq::DataRoot();
    path.ReplaceAll('/', '\\');
    path.Append("\\bin\\win7\\loneecho.exe");
}
void CSysModule::GetModuleDirectory(unsigned __int64 module, CFixedStringT<512> &path) {
    GetModuleFile(module, path);
    const unsigned __int64 idx = path.LastIndexOf('\\');
    if (idx != (unsigned __int64)-1)
        path.data[idx] = 0;
}
void CSysModule::GetModuleName(unsigned __int64 module, CFixedStringT<512> &filename) {
    GetModuleFile(module, filename);
    filename = CFileSp::PathFileName(filename);
}
static unsigned __int64 kInitialModuleHandle;
unsigned __int64 CSysModule::CurrentModuleHandle() { return kInitialModuleHandle; }
void CSysModule::SetCurrentModuleHandle(unsigned __int64 handle) { kInitialModuleHandle = handle; }
}  // namespace NRadEngine

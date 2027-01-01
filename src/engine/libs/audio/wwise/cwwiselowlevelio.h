#pragma once

#include <AK/SoundEngine/Common/AkStreamMgrModule.h>
#include <stddef.h>
#ifndef LEQ_ANDROID
enum AKRESULT : int;
struct AkDeviceSettings;
enum AkOpenMode : int;
struct AkFileSystemFlags;
struct AkFileDesc;
struct AkIoHeuristics;
struct AkAsyncIOTransferInfo;
struct AkDeviceDesc;
#endif
namespace NRadEngine {
class CWwiseLowLevelIO : public ::AK::StreamMgr::IAkFileLocationResolver, public ::AK::StreamMgr::IAkIOHookDeferred {
public:
    unsigned RAD_LONG deviceid;
    unsigned int asyncopen;
protected:
    static ::AKRESULT GetFullFilePath(unsigned RAD_LONG, AkOSChar *);
public:
    CWwiseLowLevelIO();
    virtual ~CWwiseLowLevelIO();
    ::AKRESULT Initialize(const ::AkDeviceSettings &, unsigned int);
    void Shutdown();
    virtual ::AKRESULT Open(const AkOSChar *, ::AkOpenMode, ::AkFileSystemFlags *, bool &, ::AkFileDesc &);
    virtual ::AKRESULT Open(unsigned RAD_LONG, ::AkOpenMode, ::AkFileSystemFlags *, bool &, ::AkFileDesc &);
    virtual ::AKRESULT Read(::AkFileDesc &, const ::AkIoHeuristics &, ::AkAsyncIOTransferInfo &);
    virtual ::AKRESULT Write(::AkFileDesc &, const ::AkIoHeuristics &, ::AkAsyncIOTransferInfo &);
    virtual void Cancel(::AkFileDesc &, ::AkAsyncIOTransferInfo &, bool &);
    virtual ::AKRESULT Close(::AkFileDesc &);
    virtual unsigned RAD_LONG GetBlockSize(::AkFileDesc &);
    virtual void GetDeviceDesc(::AkDeviceDesc &);
    virtual unsigned RAD_LONG GetDeviceData();
};
}
static_assert(sizeof(::NRadEngine::CWwiseLowLevelIO) == 24, "sizeof NRadEngine::CWwiseLowLevelIO");
static_assert(offsetof(::NRadEngine::CWwiseLowLevelIO, deviceid) == 16, "offsetof NRadEngine::CWwiseLowLevelIO::deviceid");
static_assert(offsetof(::NRadEngine::CWwiseLowLevelIO, asyncopen) == 20, "offsetof NRadEngine::CWwiseLowLevelIO::asyncopen");

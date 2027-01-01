#include "engine/libs/audio/wwise/cwwiselowlevelio.h"
#include "engine/libs/audio/wwise/cwwisesoundbankresource.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/resource/cresourceloader.h"
#include <windows.h>
#include "engine/libs/io/cstreamingioprocessor.h"
#include "engine/libs/threading/clockfreepool.h"

namespace NRadEngine {
CFixedLockFreePool<AkAsyncIOTransferInfo, 32> requestpool;

static void AsyncCallback(SStreamingRequestData &data) {
    AkAsyncIOTransferInfo *info = static_cast<AkAsyncIOTransferInfo *>(data.userdata);
    if (data.status != 2)
        requestpool.Free(info);
    else {
        info->pCallback(info, AK_Success);
        requestpool.Free(info);
    }
}
static void SyncCallback(SStreamingRequestData &) {}
}

namespace NRadEngine {
static AKRESULT OpenFile(const wchar_t *filename, AkOpenMode openmode, unsigned int overlapped, unsigned int unbuffered, void *&filehandle) {
    if (!filename)
        return AK_InvalidParameter;
    DWORD access;
    DWORD sharemode;
    DWORD disposition;
    switch (openmode) {
        case AK_OpenModeRead:
            sharemode = FILE_SHARE_READ;
            access = GENERIC_READ;
            disposition = OPEN_EXISTING;
            break;
        case AK_OpenModeWrite:
        case AK_OpenModeWriteOvrwr:
        case AK_OpenModeReadWrite:
            return AK_Fail;
        default:
            filehandle = 0;
            return AK_InvalidParameter;
    }
    DWORD flags = FILE_FLAG_SEQUENTIAL_SCAN;
    if (unbuffered && openmode == AK_OpenModeRead)
        flags |= FILE_FLAG_NO_BUFFERING;
    if (overlapped)
        flags |= FILE_FLAG_OVERLAPPED;
    filehandle = ::CreateFileW(filename, access, sharemode, 0, disposition, flags, 0);
    if (filehandle == INVALID_HANDLE_VALUE) {
        unsigned RAD_LONG err = ::GetLastError();
        if (err == ERROR_FILE_NOT_FOUND || err == ERROR_PATH_NOT_FOUND)
            return AK_FileNotFound;
        return AK_Fail;
    }
    return AK_Success;
}
}
namespace NRadEngine {
AKRESULT CWwiseLowLevelIO::GetFullFilePath(unsigned RAD_LONG fileid, wchar_t *fullfilepath) {
    CSymbol64 name((unsigned __int64)fileid);
    CSymbol64 type = CWWiseSoundBankResource::kStreamedFileResource;
    CFixedStringT<512> filepath;
    CGlobal<CResourceLoader> loader(0);
    int result = loader->GetPathForResource(type, name, filepath);
    if (result != 0)
        ProxyHandleError(result);
    if (result != 0)
        return AK_Fail;
    unsigned __int64 i, length;
    for (i = 0, length = filepath.Length(); i < length; ++i)
        fullfilepath[i] = filepath[i];
    fullfilepath[i] = 0;
    return AK_Success;
}
}
namespace NRadEngine {
::AKRESULT CWwiseLowLevelIO::Open(const wchar_t *, ::AkOpenMode, ::AkFileSystemFlags *, bool &, ::AkFileDesc &) { return (::AKRESULT)2; }

AKRESULT CWwiseLowLevelIO::Open(unsigned RAD_LONG fileid, AkOpenMode openmode, AkFileSystemFlags *flags, bool &syncopen, AkFileDesc &outfiledesc) {
    if (syncopen || !asyncopen) {
        syncopen = true;
        wchar_t fullfilepath[260];
        if (GetFullFilePath(fileid, fullfilepath) == AK_Success) {
            AKRESULT result = OpenFile(fullfilepath, openmode, 0, 0, outfiledesc.hFile);
            if (result == AK_Success) {
                LARGE_INTEGER temp = {};
                if (!::GetFileSizeEx(outfiledesc.hFile, &temp))
                    return AK_Fail;
                outfiledesc.iFileSize = temp.QuadPart - 4;
                outfiledesc.uSector = 0;
                outfiledesc.deviceID = deviceid;
                outfiledesc.pCustomParam = 0;
                outfiledesc.uCustomParamSize = 0;
            }
            return result;
        }
        return AK_Fail;
    } else {
        outfiledesc.iFileSize = 0;
        outfiledesc.uSector = 0;
        outfiledesc.deviceID = deviceid;
        outfiledesc.pCustomParam = 0;
        outfiledesc.uCustomParamSize = 0;
        return AK_Success;
    }
}
}
namespace NRadEngine {

AKRESULT CWwiseLowLevelIO::Read(AkFileDesc &filedesc, const AkIoHeuristics &heuristics, AkAsyncIOTransferInfo &transferinfo) {
    AkAsyncIOTransferInfo *userdata = requestpool.Alloc();
    if (!userdata)
        return AK_Fail;
    *userdata = transferinfo;
    SFileRequestData filereaddata(CFixedStringT<512>(), (__int64)filedesc.hFile, 1, transferinfo.uFilePosition + 4, transferinfo.uRequestedSize);
    SStreamingRequestData requestdata(userdata, 0, 0, (char *)transferinfo.pBuffer, transferinfo.uBufferSize, 16, 0);
    int err = CGlobal<CStreamingIOProcessor>::Instance()->ReadFileAsync(eStreamingAudio, filereaddata, requestdata, SyncCallback, AsyncCallback);
    if (err != 0)
        ProxyHandleError(err);
    if (err != 0)
        return AK_Fail;
    return AK_Success;
}
}

namespace NRadEngine {
::AKRESULT CWwiseLowLevelIO::Write(::AkFileDesc &, const ::AkIoHeuristics &, ::AkAsyncIOTransferInfo &) { return (::AKRESULT)2; }
void CWwiseLowLevelIO::Cancel(::AkFileDesc &, ::AkAsyncIOTransferInfo &, bool &) {}
}

namespace NRadEngine {
::AKRESULT CWwiseLowLevelIO::Close(::AkFileDesc &desc) { return CloseHandle(desc.hFile) ? AK_Success : AK_Fail; }
}

namespace NRadEngine {
unsigned RAD_LONG CWwiseLowLevelIO::GetBlockSize(::AkFileDesc &) { return 1; }
}
namespace NRadEngine {
void CWwiseLowLevelIO::GetDeviceDesc(::AkDeviceDesc &) {}
}

namespace NRadEngine {
unsigned RAD_LONG CWwiseLowLevelIO::GetDeviceData() { return asyncopen ? 1 : 0; }
}

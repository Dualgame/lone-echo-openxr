// Android twin of cwwiselowlevelio_win_xb1.cpp. The descriptor's hFile (FILE * in the Android SDK) holds the raw file descriptor that CSysFile uses,
// because the reads go through CStreamingIOProcessor and not through stdio.
#include "engine/libs/audio/wwise/cwwiselowlevelio.h"
#include "engine/libs/audio/wwise/cwwisesoundbankresource.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/io/cstreamingioprocessor.h"
#include "engine/libs/resource/cresourceloader.h"
#include "engine/libs/threading/clockfreepool.h"
#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

namespace NRadEngine {
CFixedLockFreePool<AkAsyncIOTransferInfo, 32> requestpool;

static void AsyncCallback(SStreamingRequestData &data) {
    AkAsyncIOTransferInfo *info = static_cast<AkAsyncIOTransferInfo *>(data.userdata);
    if (data.status == 2)
        info->pCallback(info, AK_Success);
    requestpool.Free(info);
}
static void SyncCallback(SStreamingRequestData &) {}

AKRESULT CWwiseLowLevelIO::Read(AkFileDesc &filedesc, const AkIoHeuristics &, AkAsyncIOTransferInfo &transferinfo) {
    AkAsyncIOTransferInfo *userdata = requestpool.Alloc();
    if (!userdata)
        return AK_Fail;
    *userdata = transferinfo;
    SFileRequestData filereaddata(CFixedStringT<512>(), (__int64)filedesc.hFile, 1, transferinfo.uFilePosition + 4, transferinfo.uRequestedSize);
    SStreamingRequestData requestdata(userdata, 0, 0, (char *)transferinfo.pBuffer, transferinfo.uBufferSize, 16, 0);
    int err = CGlobal<CStreamingIOProcessor>::Instance()->ReadFileAsync(eStreamingAudio, filereaddata, requestdata, SyncCallback, AsyncCallback);
    if (err != 0) {
        ProxyHandleError(err);
        return AK_Fail;
    }
    return AK_Success;
}

AKRESULT CWwiseLowLevelIO::Open(unsigned int fileid, AkOpenMode openmode, AkFileSystemFlags *, bool &syncopen, AkFileDesc &outfiledesc) {
    outfiledesc.iFileSize = 0;
    outfiledesc.uSector = 0;
    outfiledesc.deviceID = deviceid;
    outfiledesc.pCustomParam = 0;
    outfiledesc.uCustomParamSize = 0;
    if (!syncopen && asyncopen)
        return AK_Success;
    syncopen = true;
    char path[512];
    if (openmode != AK_OpenModeRead || GetFullFilePath(fileid, path) != AK_Success)
        return AK_Fail;
    const int fd = ::open(path, O_RDONLY | O_CLOEXEC);
    if (fd < 0)
        return errno == ENOENT ? AK_FileNotFound : AK_Fail;
    struct stat st;
    if (::fstat(fd, &st) != 0) {
        ::close(fd);
        return AK_Fail;
    }
    outfiledesc.hFile = (AkFileHandle)(__int64)fd;
    outfiledesc.iFileSize = st.st_size - 4;
    return AK_Success;
}

AKRESULT CWwiseLowLevelIO::GetFullFilePath(unsigned int fileid, AkOSChar *fullfilepath) {
    CFixedStringT<512> filepath;
    CGlobal<CResourceLoader> loader(0);
    const int result = loader->GetPathForResource(CWWiseSoundBankResource::kStreamedFileResource, CSymbol64((unsigned __int64)fileid), filepath);
    if (result != 0) {
        ProxyHandleError(result);
        return AK_Fail;
    }
    unsigned __int64 i, length;
    for (i = 0, length = filepath.Length(); i < length; ++i)
        fullfilepath[i] = filepath[i];
    fullfilepath[i] = 0;
    return AK_Success;
}

AKRESULT CWwiseLowLevelIO::Close(AkFileDesc &desc) { return ::close((int)(__int64)desc.hFile) == 0 ? AK_Success : AK_Fail; }
unsigned int CWwiseLowLevelIO::GetDeviceData() { return asyncopen ? 1 : 0; }
void CWwiseLowLevelIO::Cancel(AkFileDesc &, AkAsyncIOTransferInfo &, bool &) {}
void CWwiseLowLevelIO::GetDeviceDesc(AkDeviceDesc &) {}
AKRESULT CWwiseLowLevelIO::Open(const AkOSChar *, AkOpenMode, AkFileSystemFlags *, bool &, AkFileDesc &) { return AK_Fail; }
AKRESULT CWwiseLowLevelIO::Write(AkFileDesc &, const AkIoHeuristics &, AkAsyncIOTransferInfo &) { return AK_Fail; }
}  // namespace NRadEngine

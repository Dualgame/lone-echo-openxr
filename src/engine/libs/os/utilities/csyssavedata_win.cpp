#ifdef LEQ_ANDROID
#include "leq_platform.h"
#endif
#include "essentials/csymbol64.h"
#include "containers/cfixedstring.h"
#include "containers/ctable.h"
#include "essentials/cmemorycontext.h"
#include "essentials/callocatorselect.h"
#include "threading/cspinlockptr.h"
#include "io/cfiletypes.h"
#include "essentials/cglobal.h"
#include "io/cfilesp.h"
#include "os/csysfile.h"
#include "error/errormacros.h"
#include "error/cerrmsg.h"
#include "essentials/centity.h"
#include "essentials/cstream.h"
#include "io/cfile.h"
#include "containers/cflags.h"
#include "numerics/cmath.h"
#include "os/utilities/csyssavedata.h"
#include "os/csysstring.h"

namespace NRadEngine {

SaveLoad::Job *CSysSaveData::jobthread;
SaveLoad::CSave *CSysSaveData::save;
SaveLoad::CLoad *CSysSaveData::load;
CSysSaveData::Status CSysSaveData::status;
unsigned int CSysSaveData::savecomplete;
unsigned int CSysSaveData::loadcomplete;
CMemBlock *CSysSaveData::savebuffer;
unsigned int CSysSaveData::autosaves;
unsigned int CSysSaveData::usersaves;

static inline CFixedStringT<512> BaseSavePath() {
    CFixedStringT<512> path(CGlobal<CFileTypes>::Instance()->GetLocalDirectory());
    path.Append(CFileSp::PathSeparator());
#ifdef LEQ_ANDROID
    path.Append(::NLeq::gTestSaves ? "saves-test" : "saves");
#else
    path.Append("saves-openxr");  // not the folder of the original game, whose saves stay untouched
#endif
    path.Append(CFileSp::PathSeparator());
    return path;
}

static CFixedStringT<512> ComputeSavePath(const char *name) {
    CFixedStringT<512> path = BaseSavePath();
    if (name && CSysString::Length(name))
        path.Append(name);
    else
        path.Append("default");
    CSysFile::StripExtension(path, NULL);
    path.Append(".radsave");
    return path;
}

}

namespace NRadEngine {
void CSysSaveData::SaveStreamingCB(SStreamingRequestData &request) {
    savecomplete = 1;
}
}
namespace NRadEngine {
void CSysSaveData::LoadStreamingCB(SStreamingRequestData &request) {
    loadcomplete = 1;
    savebuffer->Resize(0, 0);
    savebuffer->Attach(request.resultaddr, request.resultdatasize, request.memspace);
}
}

namespace NRadEngine {
void CSysSaveData::Initialize() {
    status = eStatusIdle;
    savecomplete = 0;
    loadcomplete = 0;
}
}
namespace NRadEngine {

void CSysSaveData::Shutdown() {
}
}

namespace NRadEngine {
CSysSaveData::Status CSysSaveData::Update() {
    if (status == eStatusSaving) {
        if (savecomplete)
            status = eStatusIdle;
    } else if (status == eStatusLoading) {
        if (loadcomplete)
            status = eStatusIdle;
    } else
        status = eStatusIdle;
    return status;
}
}

namespace NRadEngine {
int CSysSaveData::StartNewGame(const CFixedStringT<512> &filename, const CMemBlock &savedata, const CFixedStringT<128> &title,
                               const CFixedStringT<128> &subtitle, const CFixedStringT<1024> &detail,
                               const CFixedStringT<128> &newsavetitle, const CMemBlock &icondata) {
    return SaveGameData(filename, savedata, title, subtitle, detail, 1, icondata);
}
}

namespace NRadEngine {
int CSysSaveData::ResumeGame(const CFixedStringT<512> &filename, CMemBlock &savedata) {
    return LoadGameData(filename, savedata, 1);
}
}

#include "engine/libs/io/cstreamingioprocessor.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/error/errormacros.h"
namespace NRadEngine {
int CSysSaveData::SaveGameData(const CFixedStringT<512> &filename, const CMemBlock &savedata, const CFixedStringT<128> &title,
                               const CFixedStringT<128> &subtitle, const CFixedStringT<1024> &detail, unsigned int autoOp,
                               const CMemBlock &icondata) {
    savecomplete = 0;
    CFixedStringT<512> path = ComputeSavePath(filename.data);
    SFileRequestData filedata(path, -1, 0, 0, 0);
    filedata.name = CSymbol64(CSymbol64::CalculateSymbolValue(filename.data, kEmptySymbol, 0, -1, 0));
    filedata.readuncompressed = 1;
    SStreamingRequestData requestdata(0, 0, 0, savedata.GetString(), savedata.Size(), 16, 0);
    int err = CGlobal<CStreamingIOProcessor>::Instance()->WriteFileAsync(eStreamingSave, filedata, requestdata, SaveStreamingCB, 0);
    status = eStatusSaving;
    if (OutputError(err, NWriteLog::eError)) {
        savecomplete = 1;
        status = eStatusSaveError;
    }
    return 0;
}
}

#include "engine/libs/io/cstreamingioprocessor.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/error/errormacros.h"
namespace NRadEngine {
int CSysSaveData::LoadGameData(const CFixedStringT<512> &filename, CMemBlock &savedata, unsigned int autoOp) {
    CSuppressErrorBreakSelect s_(1);
    loadcomplete = 0;
    savebuffer = &savedata;
    CFixedStringT<512> path = ComputeSavePath(filename.data);
    SFileRequestData filedata(path, -1, 0, 0, 0);
    filedata.name = CSymbol64(CSymbol64::CalculateSymbolValue(filename.data, kEmptySymbol, 0, -1, 0));
    filedata.readuncompressed = 1;
    SStreamingRequestData requestdata(0, 0, savedata.Allocator(), 0, 0, 16, 0);
    int err = CGlobal<CStreamingIOProcessor>::Instance()->ReadFileAsync(eStreamingSave, filedata, requestdata, LoadStreamingCB, 0);
    status = eStatusLoading;
    if (OutputError(err, NWriteLog::eError)) {
        loadcomplete = 1;
        status = eStatusLoadError;
    }
    return 0;
}
}
namespace NRadEngine {

int CSysSaveData::SaveProfileData(const CFixedStringT<512> &filename, const CMemBlock &savedata, const CFixedStringT<128> &title,
                                  const CFixedStringT<128> &subtitle, const CFixedStringT<1024> &detail,
                                  const CMemBlock &icondata) {
    CFixedStringT<512> path = ComputeSavePath(filename.data);
    const int res = WriteFileFromMemBlock(savedata, path, (unsigned __int64)-1);
    if (OutputError(res, NWriteLog::eError))
        status = eStatusSaving;
    return 0;
}
}

namespace NRadEngine {
int CSysSaveData::LoadProfileData(const CFixedStringT<512> &filename, CMemBlock &savedata) {
    CSuppressErrorBreakSelect s_(1);
    CFixedStringT<512> path = ComputeSavePath(filename.data);
    const int res = ReadFileIntoMemBlock(savedata, path, 1);
    if (OutputError(res, NWriteLog::eWarning))
        status = eStatusLoading;
    return 0;
}
}
namespace NRadEngine {

int CSysSaveData::RenameSaveData(const CFixedStringT<512> &filename, const CFixedStringT<512> &newfilename) {
    CFixedStringT<512> path = ComputeSavePath(filename.data);
    CFixedStringT<512> newpath = ComputeSavePath(newfilename.data);
    const int res = CSysFile::RenameFile(path, newpath);
    OutputError(res, NWriteLog::eError);
    return 0;
}

int CSysSaveData::DeleteSaveData(const CFixedStringT<512> &filename) {
    CFixedStringT<512> path = ComputeSavePath(filename.data);
    const int res = CSysFile::Delete(path);
    OutputError(res, NWriteLog::eError);
    return 0;
}

}
namespace NRadEngine {
int CSysSaveData::AutosaveCheck() {
    CFixedStringT<512> path = ComputeSavePath("autosave");
    autosaves = CSysFile::FileExists(path, NULL);
    return 0;
}
}
namespace NRadEngine {
int CSysSaveData::UsersaveCheck() {
    CFixedStringT<512> path = ComputeSavePath("userprofile");
    usersaves = CSysFile::FileExists(path, NULL);
    return 0;
}
}
namespace NRadEngine {

void CSysSaveData::EnumerateGameData(CTable<CFixedStringT<512> > &filenames) {
    CSystemAllocatorSelect as_;
    filenames.RemoveAll();
    CTable<CFixedStringT<512> > dirs;
    CTable<CFixedStringT<512> > curfiles;
    CTable<CFixedStringT<512> > curdirs;
    CFixedStringT<512> basepath = BaseSavePath();
    dirs.Grow(basepath);
    while (dirs.Used()) {
        curfiles.RemoveAll();
        curdirs.RemoveAll();
        if (CSysFile::DirectoryExists(dirs[0], NULL))
            RAD_CHECK_NOBREAK(CSysFile::EnumerateDirectory(dirs[0], &curfiles, &curdirs, "*"));
        for (unsigned __int64 i = 0; i < curfiles.Used(); ++i) {
            if (CSysFile::StripExtension(curfiles[i], "radsave"))
                curfiles[i].RemoveAll(basepath.data, 0);
            else {
                curfiles.Remove(i, 1);
                --i;
            }
        }
        filenames.Append(curfiles);
        dirs.Append(curdirs);
        dirs.Remove(0, 1);
    }
}

}
namespace NRadEngine {
void CSysSaveData::TimeStamp(const CFixedStringT<512> &path, __int64 &lastmodified) {
    const int err = CSysFile::TimeStamp(ComputeSavePath(path.data), lastmodified, NULL);
    if (err) {
        lastmodified = 0;
        ProxyHandleError(err);
    }
}
}

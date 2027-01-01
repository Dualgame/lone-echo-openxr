#include "essentials/csymbol64.h"
#include "containers/cmemparms.h"
#include "containers/ctable.h"
#include "containers/cfixedstring.h"
#include "os/thread/csysthread.h"
#include "environment/cenvironment.h"
#include "essentials/cglobal.h"
#include "environment/cenvdata.h"
#include "error/cerrordb.h"
#include "os/csysfile.h"
#include "os/csysstring.h"

namespace NRadEngine {

void RadErrorTrace(const int &erval);
#define RAD_CHECK(x) { int erval = (x); if (erval != 0) { if (0) ::NRadEngine::RadErrorTrace(erval); return erval; } }

int CSysFile::LoadFile(const char *path, char *&buffer, unsigned __int64 &nread, unsigned __int64 maxb, unsigned int addnewline) {
    RAD_ASSERT(path);
    unsigned __int64 fsize;
    __int64 file = -1;
    int err = 0;
    RAD_RETURN_ON_ERROR(Open(path, 1, &file));
    do {
        err = Size(file, &fsize);
        if (err != 0)
            break;
        RAD_HANDLE_ERROR(err);
        if (fsize >= (unsigned __int64)-1) {
            err = AddErrorImpl(CBasicErr(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/os/csysfile.cpp", 42, RAD_SYM("FS: File is too big")));
            break;
        }
        if (!maxb) {
            maxb = fsize;
            if (addnewline)
                maxb += 2;
            buffer = (char *)CMemoryContext::Current().Alloc(maxb);
        }
        RAD_ASSERT(fsize <= maxb);
        err = Read(file, buffer, maxb, &nread);
        if (err != 0) {
            nread = 0;
            break;
        }
        RAD_HANDLE_ERROR(err);
        RAD_ASSERT(fsize == nread);
    } while (0);
    int closeerr = Close(file);
    if (closeerr != 0) {
        CMemoryContext::Current().Free(buffer);
        buffer = nullptr;
        if (err == 0)
            return closeerr;
        CBaseErr *errobj = nullptr;
        CEnvData<CErrorDb, 0>::Instance()->ErrorData(errobj, closeerr);
        if (errobj)
            errobj->SetEmbeddedError(err);
        return closeerr;
    }
    if (addnewline) {
        buffer[nread] = '\n';
        ++nread;
        buffer[nread] = '\r';
        ++nread;
    }
    RAD_HANDLE_ERROR(err);
    RAD_HANDLE_ERROR(closeerr);
    return 0;
}

int CSysFile::EnsureParentDirsExist(const CFixedStringT<512> &dirname) {
    CFixedStringT<512> parentdirname;
    GetParentDirName(parentdirname, dirname);
    if (!DirectoryExists(parentdirname, nullptr))
        return EnsureDirsExist(parentdirname);
    return 0;
}

int CSysFile::EnsureDirsExist(const CFixedStringT<512> &dirname) {
    if (dirname.data[0] != 0 && dirname.Length() > 2) {
        RAD_CHECK(EnsureParentDirsExist(dirname));
        if (!DirectoryExists(dirname, nullptr))
            return CreateDir(dirname);
    }
    return 0;
}

void CSysFile::GetParentDirName(CFixedStringT<512> &result, const CFixedStringT<512> &path) {
    result.FillWithZeros();
    result.Append(path);
    result.ReplaceAll('/', kPathSeparator);
    result.ReplaceAll('\\', kPathSeparator);
    while (result.EndsWith(kPathSeparator))
        result.Last() = 0;
    const unsigned __int64 lastslash = result.LastIndexOf(kPathSeparator);
    if (lastslash == (unsigned __int64)-1)
        result.FillWithZeros();
    else
        result.data[lastslash] = 0;
}

void CSysFile::GetBaseName(CFixedStringT<512> &result, const CFixedStringT<512> &path) {
    result.FillWithZeros();
    result.Append(path);
    while (result.EndsWith(kPathSeparator))
        result.Last() = 0;
    unsigned __int64 lastslash = result.LastIndexOf(kPathSeparator);
    if (lastslash == (unsigned __int64)-1)
        lastslash = result.LastIndexOf('/');
    if (lastslash != (unsigned __int64)-1) {
        unsigned __int64 ctr = 0;
        for (unsigned __int64 i = lastslash + 1; i < result.Length(); ++i)
            result.data[ctr++] = result.data[i];
        result.data[ctr] = 0;
    }
}

unsigned int CSysFile::StripExtension(CFixedStringT<512> &path, const char *expectedext) {
    const unsigned __int64 length = path.RAD_CFIXEDSTRING_USED();
    if (length == 0)
        return 0;
    unsigned __int64 last = length - 1;
    unsigned __int64 lastdot = (unsigned __int64)-1;
    unsigned __int64 lastsep = (unsigned __int64)-1;
    for (__int64 i = last; i > 0; --i) {
        if (path.data[i] == '.')
            lastdot = i;
        else if (path.data[i] == '\\' || path.data[i] == '/')
            lastsep = i;
        if (lastdot != (unsigned __int64)-1 && lastsep != (unsigned __int64)-1)
            break;
    }
    if (lastdot == (unsigned __int64)-1 || lastdot == last ||
        (lastsep != (unsigned __int64)-1 && lastsep > lastdot))
        return 0;
    if (expectedext && CSysString::Compare(expectedext, path.data + lastdot + 1, 0, (unsigned __int64)-1) != 0)
        return 0;
    path.data[lastdot] = 0;
    return 1;
}

#ifndef LEQ_ANDROID  // the PC linker dropped it: no user, and it calls functions that src/ does not have
int CSysFile::DeleteTree(const CFixedStringT<512> &dirname) {
    CTable<CFixedStringT<512> > files((CMemParmsT<unsigned __int64>()));
    CTable<CFixedStringT<512> > dirs((CMemParmsT<unsigned __int64>()));
    RAD_RETURN_ON_ERROR(EnumerateDirectory(dirname, &files, &dirs, "*"));
    for (unsigned __int64 i = 0, count = files.Used(); i < count; ++i) {
        RAD_RETURN_ON_ERROR(Delete(files[i]));
    }
    for (unsigned __int64 i = 0, count = dirs.Used(); i < count; ++i) {
        const CFixedStringT<512> &dir = dirs[i];
        RAD_RETURN_ON_ERROR(DeleteTree(dir));
        RAD_RETURN_ON_ERROR(RemoveDir(dir));
    }
    return 0;
}
#endif

}

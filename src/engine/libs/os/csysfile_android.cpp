// Android twin of csysfile_win_xb1.cpp. Paths keep the '\' of the engine up to this file; the storage folders do not look at case (f2fs casefold).
// A file handle is the descriptor number.
#include "essentials/csymbol64.h"
#include "containers/ctable.h"
#include "containers/cfixedstring.h"
#include "error/cerrmsg.h"
#include "error/cerrordb.h"
#include "os/csysos.h"
#include "os/csysfile.h"
#include "os/csysstring.h"
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <fnmatch.h>
#include <sys/file.h>
#include <sys/stat.h>
#include <unistd.h>

#define RAD_SRC RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/os/csysfile_android.cpp"

namespace NRadEngine {
enum { kFileRead = 0x1, kFileWrite = 0x2, kFileCreate = 0x4, kFileExclusive = 0x8, kFileAppend = 0x10, kFileUnbuffered = 0x20 };

struct SNativePath {
    char data[1024];
    explicit SNativePath(const char *path) {
        unsigned __int64 n = 0;
        for (; *path && n + 1 < sizeof(data); ++path) {
            const char c = *path == '\\' ? '/' : *path;
            if (c == '/' && n && data[n - 1] == '/')
                continue;
            data[n++] = c;
        }
        if (n > 1 && data[n - 1] == '/')
            --n;
        data[n] = 0;
    }
};

static int FilesystemError(const char *filename, int err) {
    CSymbol64 errsymbol = RAD_SYM("FS: Unhandled system error");
    switch (err) {
    case ENOENT: case ENOTDIR: errsymbol = RAD_SYM("FS: Path not found"); break;
    case EACCES: case EPERM: case EROFS: errsymbol = RAD_SYM("FS: Access Denied"); break;
    case EBADF: errsymbol = RAD_SYM("FS: Invalid handle"); break;
    case ENOMEM: errsymbol = RAD_SYM("FS: Not enough memory"); break;
    case EWOULDBLOCK: errsymbol = RAD_SYM("FS: Sharing violation"); break;
    case EPIPE: errsymbol = RAD_SYM("FS: Broken pipe"); break;
    case EINVAL: errsymbol = RAD_SYM("FS: Negative seek"); break;
    case EEXIST: errsymbol = RAD_SYM("FS: File already exists"); break;
    }
    if (filename)
        return CErrMsg::CreateAndAddError(RAD_SRC, __LINE__, errsymbol, "While operating on file '%s'\n    Error (%d): %s", filename, err, strerror(err));
    return CErrMsg::CreateAndAddError(RAD_SRC, __LINE__, errsymbol, "Error (%d): '%s'", err, strerror(err));
}
static int EndOfFileError() { return CErrMsg::CreateAndAddError(RAD_SRC, __LINE__, RAD_SYM("FS: Handle past EOF"), "Read past the end of the file"); }

int CSysFile::Init() { return 0; }

static int OpenNative(const char *path, unsigned int flags) {
    int mode = O_CLOEXEC;
    const bool write = (flags & (kFileWrite | kFileAppend)) != 0;
    mode |= (flags & kFileRead) ? (write ? O_RDWR : O_RDONLY) : O_WRONLY;
    if ((flags & (kFileCreate | kFileAppend)) == (kFileCreate | kFileAppend))
        mode |= O_CREAT;
    else if (flags & kFileCreate)
        mode |= O_CREAT | ((flags & kFileExclusive) ? O_EXCL : O_TRUNC);
    else if (!(flags & kFileAppend) && (flags & kFileWrite))
        mode |= O_TRUNC;
    else if (flags & kFileExclusive)
        mode |= O_CREAT;
    return ::open(SNativePath(path).data, mode, 0660);
}

int CSysFile::Open(const char *path, unsigned int flags, __int64 *file) {
    *file = -1;
    if (!(flags & kFileRead))
        RAD_CHECK(EnsureParentDirsExist(CFixedStringT<512>(path)));
    const int fd = OpenNative(path, flags);
    if (fd < 0)
        return FilesystemError(path, errno);
    if (flags & kFileAppend)
        ::lseek64(fd, 0, SEEK_END);
    *file = fd;
    return 0;
}

int CSysFile::AttemptOpen(const char *path, unsigned int flags, __int64 *file, unsigned int *opened) {
    *opened = 0;
    RAD_RETURN_ON_ERROR(Open(path, flags, file));
    *opened = 1;
    return 0;
}

int CSysFile::OpenRead(const char *path, __int64 *file, unsigned int *exists, __int64 *time) {
    const int fd = OpenNative(path, kFileRead);
    if (fd < 0) {
        if (errno == ENOENT || errno == ENOTDIR) {
            *exists = 0;
            return 0;
        }
        *file = -1;
        return FilesystemError(path, errno);
    }
    *file = fd;
    *exists = 1;
    if (time)
        RAD_CHECK_RETURN(TimeStamp(CFixedStringT<512>(path), *time, NULL));
    return 0;
}

int CSysFile::Close(__int64 file) {
    if (!file)
        return CErrMsg::CreateAndAddError(RAD_SRC, __LINE__, RAD_SYM("RAD:CODE ERROR"), "Invalid file for close call.");
    return ::close((int)file) == 0 ? 0 : FilesystemError(NULL, errno);
}

int CSysFile::Size(__int64 file, unsigned __int64 *size) {
    struct stat st;
    *size = 0;
    if (::fstat((int)file, &st) != 0)
        return FilesystemError(NULL, errno);
    *size = st.st_size;
    return 0;
}

// offset < 0: at the file position
static int ReadAll(__int64 file, __int64 offset, void *dst, unsigned __int64 bytes, unsigned __int64 *nread) {
    unsigned __int64 total = 0;
    while (total < bytes) {
        const unsigned __int64 want = bytes - total < 0x40000000 ? bytes - total : 0x40000000;
        const ssize_t got = offset < 0 ? ::read((int)file, (char *)dst + total, want) : ::pread64((int)file, (char *)dst + total, want, offset + (__int64)total);
        if (got < 0 && errno == EINTR)
            continue;
        if (got < 0) {
            *nread = total;
            return FilesystemError(NULL, errno);
        }
        if (got == 0)
            break;
        total += got;
    }
    *nread = total;
    return total || !bytes ? 0 : EndOfFileError();
}
int CSysFile::Read(__int64 file, void *dst, unsigned __int64 bytes, unsigned __int64 *nread) { return ReadAll(file, -1, dst, bytes, nread); }
int CSysFile::Read(__int64 file, __int64 offset, void *dst, unsigned __int64 bytes, unsigned __int64 *nread) { return ReadAll(file, offset, dst, bytes, nread); }

int CSysFile::Write(__int64 file, const void *src, unsigned __int64 bytes) {
    const char *from = (const char *)src;
    while (bytes) {
        const ssize_t put = ::write((int)file, from, bytes < 0x40000000 ? bytes : 0x40000000);
        if (put < 0 && errno == EINTR)
            continue;
        if (put <= 0)
            return FilesystemError(NULL, errno);
        from += put;
        bytes -= put;
    }
    return 0;
}

int CSysFile::Seek(__int64 file, __int64 offset, EMoveMethods movemethod) {
    return ::lseek64((int)file, offset, movemethod) >= 0 ? 0 : FilesystemError(NULL, errno);  // eFileBegin.. = SEEK_SET, SEEK_CUR, SEEK_END
}
int CSysFile::CurPos(__int64 file, __int64 &pos) {
    pos = ::lseek64((int)file, 0, SEEK_CUR);
    return pos >= 0 ? 0 : FilesystemError(NULL, errno);
}
int CSysFile::SetSize(__int64 file, unsigned __int64 size) {
    __int64 curpos = 0;
    RAD_CHECK(CurPos(file, curpos));
    if (::ftruncate64((int)file, size) != 0)
        return FilesystemError(NULL, errno);
    return (unsigned __int64)curpos > size ? Seek(file, size, eFileBegin) : 0;
}
int CSysFile::Flush(__int64 file) { return ::fdatasync((int)file) == 0 ? 0 : FilesystemError(NULL, errno); }

unsigned int CSysFile::FileExists(const CFixedStringT<512> &filename, __int64 *) {
    struct stat st;
    return ::stat(SNativePath(filename.data).data, &st) == 0 && !S_ISDIR(st.st_mode);
}
unsigned int CSysFile::DirectoryExists(const CFixedStringT<512> &pathname, __int64 *) {
    struct stat st;
    return !pathname.Length() || (::stat(SNativePath(pathname.data).data, &st) == 0 && S_ISDIR(st.st_mode));
}
int CSysFile::CreateDir(const CFixedStringT<512> &path) {
    if (DirectoryExists(path, NULL))
        return 0;
    RAD_CHECK(EnsureParentDirsExist(path));
    return ::mkdir(SNativePath(path.data).data, 0770) == 0 || errno == EEXIST ? 0 : FilesystemError(path.data, errno);
}
int CSysFile::TimeStamp(const CFixedStringT<512> &path, __int64 &lastmodified, __int64 *) {
    struct stat st;
    if (::stat(SNativePath(path.data).data, &st) != 0)
        return FilesystemError(path.data, errno);
    lastmodified = (st.st_mtim.tv_sec + 11644473600ll) * 10000000 + st.st_mtim.tv_nsec / 100;  // FILETIME
    return 0;
}
int CSysFile::Delete(const CFixedStringT<512> &filename) { return ::unlink(SNativePath(filename.data).data) == 0 ? 0 : FilesystemError(filename.data, errno); }
int CSysFile::Resolve(CFixedStringT<512> &path) {
    path.ReplaceAll('|', '\\');
    return 0;
}

int CSysFile::EnumerateDirectory(const CFixedStringT<512> &path, CTable<CFixedStringT<512> > *files, CTable<CFixedStringT<512> > *directories, const char *wildcard) {
    CFixedStringT<512> fixedpath = path;
    Resolve(fixedpath);
    const SNativePath native(fixedpath.data);
    DIR *dir = ::opendir(native.data);
    if (!dir)
        return CErrMsg::CreateAndAddError(RAD_SRC, __LINE__, RAD_SYM("FS: Path not found"), "Path doesn't exist for %s", fixedpath.data);
    if (fixedpath.Last() != '\\')
        fixedpath.Append("\\");
    const bool all = !wildcard || !*wildcard || !strcmp(wildcard, "*") || !strcmp(wildcard, "*.*");
    while (const dirent *entry = ::readdir(dir)) {
        if (!strcmp(entry->d_name, ".") || !strcmp(entry->d_name, "..") || (!all && ::fnmatch(wildcard, entry->d_name, FNM_CASEFOLD) != 0))
            continue;
        CFixedStringT<512> filepath = fixedpath;
        filepath.Append(entry->d_name);
        const bool isdir = entry->d_type == DT_DIR || (entry->d_type == DT_UNKNOWN && DirectoryExists(filepath, NULL));
        if (isdir && directories)
            directories->Grow(filepath);
        else if (!isdir && files)
            files->Grow(filepath);
    }
    ::closedir(dir);
    return 0;
}

int CSysFile::CopySourceFile(const CFixedStringT<512> &src, const CFixedStringT<512> &dst) {
    char *data = 0;
    __int64 in, out;
    RAD_RETURN_ON_ERROR(Open(src.data, kFileRead, &in));
    int err = Open(dst.data, kFileWrite | kFileCreate, &out);
    if (err == 0) {
        const size_t size = 1 << 16;
        char *buffer = (char *)::malloc(size);  // not static: scripts are copied from several threads
        for (;;) {
            const ssize_t got = ::read((int)in, buffer, size);
            if (got < 0 && errno == EINTR)
                continue;
            if (got < 0)
                err = FilesystemError(src.data, errno);
            if (got <= 0 || (err = Write(out, buffer, got)) != 0)
                break;
        }
        ::free(buffer);
        Close(out);
    }
    Close(in);
    return err;
}
int CSysFile::RenameFile(const CFixedStringT<512> &oldname, const CFixedStringT<512> &newname) {
    return ::rename(SNativePath(oldname.data).data, SNativePath(newname.data).data) == 0 ? 0 : FilesystemError(oldname.data, errno);
}

const char CSysFile::kPathSeparator = '\\';

// The PC build keeps the content hash of a file in an NTFS stream; "not known" makes the callers read the file.
int CSysFile::GetFileHashInfo(const CFixedStringT<512> &, unsigned __int64 &hasha, unsigned __int64 &hashb) {
    hasha = hashb = (unsigned __int64)-1;
    return 0;
}
int CSysFile::SetFileHashInfo(const CFixedStringT<512> &, unsigned __int64, unsigned __int64) { return 0; }
}  // namespace NRadEngine

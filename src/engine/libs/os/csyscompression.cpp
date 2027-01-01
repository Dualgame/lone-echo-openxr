#include "essentials/csymbol64.h"
#include "containers/cfixedstring.h"
#include "essentials/cmemorycontext.h"
#include "os/coodlecompression.h"
#include "error/cerrmsg.h"
#include "os/csyscompression.h"
#include "containers/cmemblock.h"
#include "error/errormacros.h"
#include "io/cfile.h"

namespace NRadEngine {

static const char *kEmptyUncompressedFileMsg = "File '%s' uncompressed size is 0";
static const char *kEmptyCompressedFileMsg = "File '%s' compressed size is 0";
template <__int64 N>
static int ErrorCheckSize(const CMemBlockA<N> &memblock, const CFixedStringT<512> &filepath, const char *msg) {
    if (memblock.Size() == 0)
        return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/os/csyscompression.cpp", 41, RAD_SYM("Empty file encountered"), msg, filepath.Ascii()));
    return 0;
}

template <__int64 N>
int DecompressAndReadFileSync(CMemBlockA<N> &uncompressed, const CFixedStringT<512> &filepath) {
    CMemBlockA<N> compressedmem(0, CMemoryContext::CurrentPtr());
    RAD_CHECK(ReadFileIntoMemBlock(compressedmem, filepath, 1));
    RAD_CHECK(ErrorCheckSize(compressedmem, filepath, kEmptyCompressedFileMsg));
    RAD_CHECK(COodleCompression::Decompress(compressedmem, uncompressed));
    return 0;
}

}

#include "externals/lz4/lz4.h"
extern "C" int uncompress(unsigned char *, unsigned RAD_LONG *, const unsigned char *, unsigned RAD_LONG);
namespace NRadEngine {
void CSysCompression::Initialize(unsigned __int64 threadcount) { COodleCompression::Initialize(threadcount); }
void CSysCompression::Shutdown() { COodleCompression::Shutdown(); }
unsigned __int64 CSysCompression::StreamingBlockSize() { return COodleCompression::StreamingBlockSize(); }
unsigned __int64 CSysCompression::DecodeBufferSize(unsigned __int64 decompressedsize) { return COodleCompression::DecodeBufferSize(decompressedsize); }

int CSysCompression::DecompressAndReadFileSync(CMemBlockA<0> &uncompressed, const CFixedStringT<512> &filepath) {
    return NRadEngine::DecompressAndReadFileSync<0>(uncompressed, filepath);
}

int CSysCompression::DecompressAndReadFileSync(CMemBlockA<16> &uncompressed, const CFixedStringT<512> &filepath) {
    return NRadEngine::DecompressAndReadFileSync<16>(uncompressed, filepath);
}
int CSysCompression::LZ4CompressBound(int inputsize) { return LZ4_compressBound(inputsize); }
int CSysCompression::LZ4Compress(const char *source, char *dest, int inputsize) { return LZ4_compress_default(source, dest, inputsize, LZ4_compressBound(inputsize)); }
int CSysCompression::LZ4Decompress(const char *source, char *dest, int inputsize, int maxoutputsize) { return LZ4_decompress_safe(source, dest, inputsize, maxoutputsize); }
int CSysCompression::Inflate(char *uncompressed, unsigned __int64 &uncompressedsz, const char *compressed, unsigned __int64 compressedsz) {
    unsigned RAD_LONG resultlen = (unsigned RAD_LONG)uncompressedsz;
    const int zret = uncompress((unsigned char *)uncompressed, &resultlen, (const unsigned char *)compressed, (unsigned RAD_LONG)compressedsz);
    if (zret != 0)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/os/csyscompression.cpp", 0x1cf, RAD_SYM("RAD:CODE ERROR"), "uncompress failed: %d", zret);
    uncompressedsz = resultlen;
    return 0;
}
}

#ifndef LEQ_ANDROID  // the PC linker dropped it: no user, and it calls functions that src/ does not have
namespace NRadEngine {
template <__int64 N>
int CompressAndWriteFileSync(const CMemBlockA<N> &uncompressed, const CFixedStringT<512> &filepath) {
    RAD_CHECK(ErrorCheckSize(uncompressed, filepath, kEmptyUncompressedFileMsg));
    CMemBlockA<N> compressedmem(0, CMemoryContext::CurrentPtr());
    RAD_CHECK(COodleCompression::Compress(uncompressed, compressedmem));
    return WriteFileFromMemBlock(compressedmem, filepath, (unsigned __int64)-1);
}

template <__int64 N>
int StreamingCompressAndWriteFileSync(const CMemBlockA<N> &uncompressed, const CFixedStringT<512> &filepath) {
    RAD_CHECK(ErrorCheckSize(uncompressed, filepath, kEmptyUncompressedFileMsg));
    CMemBlockA<N> compressedmem(0, CMemoryContext::CurrentPtr());
    RAD_CHECK(COodleCompression::CompressForStreaming(uncompressed, compressedmem));
    return WriteFileFromMemBlock(compressedmem, filepath, (unsigned __int64)-1);
}

int CSysCompression::CompressAndWriteFileSync(const CMemBlockA<0> &uncompressed, const CFixedStringT<512> &filepath) {
    return NRadEngine::CompressAndWriteFileSync<0>(uncompressed, filepath);
}
int CSysCompression::CompressAndWriteFileSync(const CMemBlockA<16> &uncompressed, const CFixedStringT<512> &filepath) {
    return NRadEngine::CompressAndWriteFileSync<16>(uncompressed, filepath);
}
int CSysCompression::StreamingCompressAndWriteFileSync(const CMemBlockA<0> &uncompressed, const CFixedStringT<512> &filepath) {
    return NRadEngine::StreamingCompressAndWriteFileSync<0>(uncompressed, filepath);
}
int CSysCompression::StreamingCompressAndWriteFileSync(const CMemBlockA<16> &uncompressed, const CFixedStringT<512> &filepath) {
    return NRadEngine::StreamingCompressAndWriteFileSync<16>(uncompressed, filepath);
}
}
#endif
namespace NRadEngine {
const char *StandIn_csyscompression() { return "1.2.11"; }
}

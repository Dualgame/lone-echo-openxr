// The Oodle 1.1 calls of the engine, over LZ4. There is no Oodle for arm64: tools/convert.py quest rewrites the packages of the PC game for this file.
//
// The containers of the engine stay the same ("COMPRESS" header, chunk headers of the streaming files); only the packed bytes differ:
//   a sequence of quanta, one for each 0x20000 raw bytes: u32 size, then `size` bytes. Bit 31 of size: the bytes are stored, not packed.
// A block or chunk whose packed size equals its raw size is the raw bytes, without quantum headers.
#include "externals/lz4/lz4.h"
#include "leq_platform.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static const int64_t kQuantum = 0x20000;

struct _OodleLZDecoder {
    int64_t rawleft;
    bool own, first, raw;
};
struct OodleLZ_DecodeSome_Out {
    int decodedCount, compBufUsed, curQuantumRawLen, curQuantumCompLen;
};

// Returns the number of packed bytes used, 0 on an error.
static int64_t DecodeQuantum(const char *src, int64_t srcleft, char *dst, int64_t rawsize) {
    uint32_t size;
    if (srcleft < 4)
        return 0;
    memcpy(&size, src, 4);
    const bool stored = size >> 31;
    size &= 0x7fffffff;
    if (size + 4 > (uint64_t)srcleft || (stored && size != rawsize))
        return 0;
    if (stored)
        memcpy(dst, src + 4, size);
    else if (LZ4_decompress_safe(src + 4, dst, (int)size, (int)rawsize) != rawsize)
        return 0;
    return size + 4;
}

extern "C" {
int Oodle_Init_GetDefaults(unsigned int, void *options, int, int) {
    memset(options, 0, 120);
    return 1;
}
int Oodle_Init(unsigned int, const void *) { return 1; }
int Oodle_Shutdown(int, int, int, int) { return 1; }
int64_t OodleLZ_GetDecodeBufferSize(int64_t rawsize, int) { return rawsize; }

int64_t OodleLZ_Decompress(const void *src, int64_t srcsize, void *dst, int64_t rawsize, int, int, void *, int64_t, void *, void *) {
    if (srcsize == rawsize) {
        memcpy(dst, src, rawsize);
        return rawsize;
    }
    const char *in = (const char *)src;
    for (int64_t done = 0; done < rawsize; done += kQuantum) {
        const int64_t n = rawsize - done < kQuantum ? rawsize - done : kQuantum;
        const int64_t used = DecodeQuantum(in, (const char *)src + srcsize - in, (char *)dst + done, n);
        if (!used) {
            NLeq::Log("[ERROR] LZ4 block at raw offset %lld of %lld is broken (was the file made by leqpack?)", (long long)done, (long long)rawsize);
            return 0;
        }
        in += used;
    }
    return rawsize;
}

_OodleLZDecoder *OodleLZDecoder_Create(int, int64_t rawsize, void *memory) {
    _OodleLZDecoder *d = (_OodleLZDecoder *)(memory ? memory : malloc(sizeof(_OodleLZDecoder)));
    d->rawleft = rawsize;
    d->own = !memory;
    d->first = true;
    d->raw = false;
    return d;
}
int OodleLZDecoder_DecodeSome(_OodleLZDecoder *d, void *buffer, int64_t offset, int64_t, int64_t available, const void *src, int64_t srcleft, int, int,
                              OodleLZ_DecodeSome_Out *out) {
    memset(out, 0, sizeof(*out));
    const int64_t n = d->rawleft < kQuantum ? d->rawleft : kQuantum;
    if (d->first) {
        d->first = false;
        d->raw = srcleft == d->rawleft;
    }
    int64_t used = 0;
    if (n <= available && d->raw && srcleft >= n) {
        memcpy((char *)buffer + offset, src, n);
        used = n;
    } else if (n <= available && !d->raw)
        used = DecodeQuantum((const char *)src, srcleft, (char *)buffer + offset, n);
    if (!used) {
        // The engine has no error path here and would wait for ever
        NLeq::Log("[ERROR] LZ4 quantum of a streaming block is broken (was the file made by leqpack?)");
        abort();
    }
    d->rawleft -= n;
    out->decodedCount = out->curQuantumRawLen = (int)n;
    out->compBufUsed = out->curQuantumCompLen = (int)used;
    return 1;
}
void OodleLZDecoder_Destroy(_OodleLZDecoder *d) {
    if (d->own)
        free(d);
}
}

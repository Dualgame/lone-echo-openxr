// Android twin of crypt_win.cpp and crypt_win_xb1.cpp: random bytes, SHA-1, SHA-256 and HMAC over them. AES, RSA and TLS (the online services)
// are not here yet: these calls return an error.
#include "crypt/crypt.h"
#include "error/cerrmsg.h"
#include <stdlib.h>
#include <string.h>

namespace NRadEngine { namespace NRadCrypt {
namespace {
struct SSha {
    unsigned int h[8];
    unsigned char block[64];
    unsigned long long length;
    bool sha256;

    static unsigned int Rol(unsigned int x, int n) { return x << n | x >> (32 - n); }
    static unsigned int Ror(unsigned int x, int n) { return x >> n | x << (32 - n); }
    void Init(bool is256) {
        static const unsigned int k1[8] = {0x67452301, 0xefcdab89, 0x98badcfe, 0x10325476, 0xc3d2e1f0, 0, 0, 0};
        static const unsigned int k256[8] = {0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a, 0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19};
        sha256 = is256;
        length = 0;
        memcpy(h, is256 ? k256 : k1, sizeof(h));
    }
    void Block() {
        unsigned int w[80];
        for (int i = 0; i < 16; ++i)
            w[i] = block[i * 4] << 24 | block[i * 4 + 1] << 16 | block[i * 4 + 2] << 8 | block[i * 4 + 3];
        unsigned int s[8];
        memcpy(s, h, sizeof(s));
        if (sha256) {
            static const unsigned int k[64] = {
                0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5, 0xd807aa98, 0x12835b01, 0x243185be,
                0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174, 0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa,
                0x5cb0a9dc, 0x76f988da, 0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967, 0x27b70a85,
                0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85, 0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3,
                0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070, 0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f,
                0x682e6ff3, 0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2};
            for (int i = 16; i < 64; ++i)
                w[i] = w[i - 16] + (Ror(w[i - 15], 7) ^ Ror(w[i - 15], 18) ^ w[i - 15] >> 3) + w[i - 7] + (Ror(w[i - 2], 17) ^ Ror(w[i - 2], 19) ^ w[i - 2] >> 10);
            for (int i = 0; i < 64; ++i) {
                const unsigned int t1 = s[7] + (Ror(s[4], 6) ^ Ror(s[4], 11) ^ Ror(s[4], 25)) + ((s[4] & s[5]) ^ (~s[4] & s[6])) + k[i] + w[i];
                const unsigned int t2 = (Ror(s[0], 2) ^ Ror(s[0], 13) ^ Ror(s[0], 22)) + ((s[0] & s[1]) ^ (s[0] & s[2]) ^ (s[1] & s[2]));
                memmove(s + 1, s, 7 * sizeof(s[0]));
                s[4] += t1;
                s[0] = t1 + t2;
            }
        } else {
            for (int i = 16; i < 80; ++i)
                w[i] = Rol(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
            for (int i = 0; i < 80; ++i) {
                const unsigned int f = i < 20 ? (s[1] & s[2]) | (~s[1] & s[3]) : i < 40 || i >= 60 ? s[1] ^ s[2] ^ s[3] : (s[1] & s[2]) | (s[1] & s[3]) | (s[2] & s[3]);
                const unsigned int k = i < 20 ? 0x5a827999 : i < 40 ? 0x6ed9eba1 : i < 60 ? 0x8f1bbcdc : 0xca62c1d6;
                const unsigned int t = Rol(s[0], 5) + f + s[4] + k + w[i];
                s[4] = s[3];
                s[3] = s[2];
                s[2] = Rol(s[1], 30);
                s[1] = s[0];
                s[0] = t;
            }
        }
        for (int i = 0; i < 8; ++i)
            h[i] += s[i];
    }
    void Add(const void *data, unsigned long long size) {
        for (const unsigned char *p = (const unsigned char *)data; size--; ++p) {
            block[length++ & 63] = *p;
            if ((length & 63) == 0)
                Block();
        }
    }
    unsigned int Size() const { return sha256 ? 32 : 20; }
    void Finish(unsigned char *out) {
        const unsigned long long bits = length * 8;
        const unsigned char one = 0x80, zero = 0;
        Add(&one, 1);
        while ((length & 63) != 56)
            Add(&zero, 1);
        unsigned char tail[8];
        for (int i = 0; i < 8; ++i)
            tail[i] = (unsigned char)(bits >> (56 - i * 8));
        Add(tail, 8);
        for (unsigned int i = 0; i < Size(); ++i)
            out[i] = (unsigned char)(h[i / 4] >> (24 - i % 4 * 8));
    }
};
struct SHmac {
    SSha inner, outer, work;
};
int Unsupported(const char *what) { return CErrMsg::CreateAndAddError(__FILE__, 1, kErrorCode, "%s is not in this build", what); }
int Hash(bool is256, const void *input, unsigned __int64 inlen, void *output, unsigned __int64 outlen) {
    SSha sha;
    sha.Init(is256);
    if (outlen != sha.Size())
        return CErrMsg::CreateAndAddError(__FILE__, 2, kErrorCode, "wrong digest size %llu", outlen);
    sha.Add(input, inlen);
    sha.Finish((unsigned char *)output);
    return 0;
}
}  // namespace

int Random(void *buf, unsigned __int64 len) {
    arc4random_buf(buf, len);
    return 0;
}
int HashSha1(const void *input, unsigned __int64 inlen, void *output, unsigned __int64 outlen) { return Hash(false, input, inlen, output, outlen); }
int HashSha256(const void *input, unsigned __int64 inlen, void *output, unsigned __int64 outlen) { return Hash(true, input, inlen, output, outlen); }

int CreateHmacProvider(THmacHandle &hnd, EHmacAlgorithm alg, const void *keybuf, unsigned __int64 keylen) {
    hnd.raw = nullptr;
    if (alg != eHmacSha1 && alg != eHmacSha256)
        return Unsupported("this HMAC");
    SHmac *h = new SHmac;
    unsigned char key[64] = {}, pad[64];
    h->inner.Init(alg == eHmacSha256);
    h->outer.Init(alg == eHmacSha256);
    if (keylen > 64) {
        SSha sha = h->inner;
        sha.Add(keybuf, keylen);
        sha.Finish(key);
    } else if (keylen)
        memcpy(key, keybuf, keylen);
    for (int i = 0; i < 64; ++i)
        pad[i] = key[i] ^ 0x36;
    h->inner.Add(pad, 64);
    for (int i = 0; i < 64; ++i)
        pad[i] = key[i] ^ 0x5c;
    h->outer.Add(pad, 64);
    h->work = h->inner;
    hnd.raw = h;
    return 0;
}
void DestroyHmacProvider(THmacHandle &hnd) {
    delete (SHmac *)hnd.raw;
    hnd.raw = nullptr;
}
unsigned __int64 HmacDigestSize(THmacHandle hnd) { return hnd.raw ? ((SHmac *)hnd.raw)->inner.Size() : 0; }
int UpdateHmac(THmacHandle hnd, const void *buf, unsigned __int64 len) {
    if (!hnd.raw)
        return Unsupported("an empty HMAC handle");
    ((SHmac *)hnd.raw)->work.Add(buf, len);
    return 0;
}
int FinishHmac(THmacHandle hnd, void *digestbuf, unsigned __int64 digestlen) {
    SHmac *h = (SHmac *)hnd.raw;
    if (!h || digestlen < h->inner.Size())
        return Unsupported("this HMAC digest size");
    unsigned char digest[32];
    h->work.Finish(digest);
    SSha outer = h->outer;
    outer.Add(digest, outer.Size());
    outer.Finish((unsigned char *)digestbuf);
    h->work = h->inner;
    return 0;
}

int CreateSymCryptor(void *&hnd, const void *, unsigned __int64, unsigned int) { hnd = nullptr; return Unsupported("AES"); }
void DestroySymCryptor(void *&hnd) { hnd = nullptr; }
unsigned __int64 SymCryptBlockLen(void *) { return 0; }
int SymCrypt(void *, const void *, unsigned __int64, void *, unsigned __int64 &, const void *, unsigned __int64, ECryptMode) { return Unsupported("AES"); }
int RSAImportPublicKey(TEphemeralKey &, const void *, unsigned __int64) { return Unsupported("RSA"); }
int RSAEncrypt(TEphemeralKey, const void *, unsigned __int64, void *, unsigned __int64 &) { return Unsupported("RSA"); }
void FreeKey(TEphemeralKey &) {}
}}  // namespace NRadEngine::NRadCrypt

#include "engine/libs/essentials/padding.h"
#include <stddef.h>
#include "essentials/callocator.h"
#include "essentials/callocatorselect.h"
#include "essentials/cmemory.h"
#include "essentials/cmemorycontext.h"
#include "crypt/crypttypes.h"
#include <windows.h>
#include <bcrypt.h>
#include "engine/libs/crypt/crypttypes.h"
namespace NRadEngine { namespace NRadCrypt {
struct SHmacProv {
public:
    void *alg = nullptr;
    void *hash = nullptr;
    void *hsrc = nullptr;
    unsigned RAD_LONG hashlen = 0;
    unsigned RAD_LONG objlen = 0;
    unsigned char *objbuf = nullptr;
};
}}
static_assert(sizeof(::NRadEngine::NRadCrypt::SHmacProv) == 40, "sizeof NRadEngine::NRadCrypt::SHmacProv");
static_assert(offsetof(::NRadEngine::NRadCrypt::SHmacProv, alg) == 0, "offsetof NRadEngine::NRadCrypt::SHmacProv::alg");
static_assert(offsetof(::NRadEngine::NRadCrypt::SHmacProv, hash) == 8, "offsetof NRadEngine::NRadCrypt::SHmacProv::hash");
static_assert(offsetof(::NRadEngine::NRadCrypt::SHmacProv, hsrc) == 16, "offsetof NRadEngine::NRadCrypt::SHmacProv::hsrc");
static_assert(offsetof(::NRadEngine::NRadCrypt::SHmacProv, hashlen) == 24, "offsetof NRadEngine::NRadCrypt::SHmacProv::hashlen");
static_assert(offsetof(::NRadEngine::NRadCrypt::SHmacProv, objlen) == 28, "offsetof NRadEngine::NRadCrypt::SHmacProv::objlen");
static_assert(offsetof(::NRadEngine::NRadCrypt::SHmacProv, objbuf) == 32, "offsetof NRadEngine::NRadCrypt::SHmacProv::objbuf");
namespace NRadEngine { namespace NRadCrypt {
struct SSymCrypt {
public:
    void *alg = nullptr;
    void *key = nullptr;
    void *dat = nullptr;
    unsigned RAD_LONG padmode = 1;
    ::NRadEngine::SPad<4> pad;
    unsigned __int64 blocklen = 0;
};
}}
static_assert(sizeof(::NRadEngine::NRadCrypt::SSymCrypt) == 40, "sizeof NRadEngine::NRadCrypt::SSymCrypt");
static_assert(offsetof(::NRadEngine::NRadCrypt::SSymCrypt, alg) == 0, "offsetof NRadEngine::NRadCrypt::SSymCrypt::alg");
static_assert(offsetof(::NRadEngine::NRadCrypt::SSymCrypt, key) == 8, "offsetof NRadEngine::NRadCrypt::SSymCrypt::key");
static_assert(offsetof(::NRadEngine::NRadCrypt::SSymCrypt, dat) == 16, "offsetof NRadEngine::NRadCrypt::SSymCrypt::dat");
static_assert(offsetof(::NRadEngine::NRadCrypt::SSymCrypt, padmode) == 24, "offsetof NRadEngine::NRadCrypt::SSymCrypt::padmode");
static_assert(offsetof(::NRadEngine::NRadCrypt::SSymCrypt, pad) == 28, "offsetof NRadEngine::NRadCrypt::SSymCrypt::pad");
static_assert(offsetof(::NRadEngine::NRadCrypt::SSymCrypt, blocklen) == 32, "offsetof NRadEngine::NRadCrypt::SSymCrypt::blocklen");
#include "crypt/crypt.h"
#include "error/cerrmsg.h"
#include "engine/libs/containers/ctemparray.h"
#include "engine/libs/containers/ctemptable.h"
#include "engine/libs/error/cerrordb.h"

namespace NRadEngine { namespace NRadCrypt {
int Random(void *buf, unsigned __int64 len)
{
    BCRYPT_ALG_HANDLE alg;
    NTSTATUS status = BCryptOpenAlgorithmProvider(&alg, BCRYPT_RNG_ALGORITHM, nullptr, 0);
    if (!BCRYPT_SUCCESS(status))
        return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win_xb1.cpp", 49, kErrorCode, "OpenAlgorithmProvider failed: 0x%08X", status));
    status = BCryptGenRandom(alg, static_cast<unsigned char *>(buf), static_cast<unsigned RAD_LONG>(len), 0);
    if (!BCRYPT_SUCCESS(status))
        return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win_xb1.cpp", 53, kErrorCode, "GenRandom failed: 0x%08X", status));
    BCryptCloseAlgorithmProvider(alg, 0);
    return 0;
}
}}

namespace NRadEngine { namespace NRadCrypt {
int HashInternal(const wchar_t *algorithm, const void *input, unsigned __int64 inlen, void *output, unsigned __int64 outlen, const void *secret, unsigned __int64 secretlen)
{
    void *alghandle = nullptr;
    CTempArray<unsigned char, 0> hashobj;
    void *hashhandle = nullptr;
    RAD_LONG status = 0;
    int ret = 0;
    status = BCryptOpenAlgorithmProvider(&alghandle, algorithm, nullptr, secret ? BCRYPT_ALG_HANDLE_HMAC_FLAG : 0);
    if (!BCRYPT_SUCCESS(status)) {
        ret = AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win_xb1.cpp", 78, kErrorCode, "OpenAlgorithmProvider failed: 0x%08X", status));
        goto cleanup;
    }
    unsigned RAD_LONG hashobjlen = 0;
    unsigned RAD_LONG resultlength = 0;
    status = BCryptGetProperty(alghandle, BCRYPT_OBJECT_LENGTH, reinterpret_cast<unsigned char *>(&hashobjlen), sizeof(hashobjlen), &resultlength, 0);
    if (status != 0 || resultlength != sizeof(hashobjlen)) {
        ret = AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win_xb1.cpp", 89, kErrorCode, "GetProperty (BCRYPT_OBJECT_LENGTH) failed: 0x%08X", status));
        goto cleanup;
    }
    hashobj.Reset(hashobjlen);
    status = BCryptCreateHash(alghandle, &hashhandle, hashobj.Get(), hashobjlen, static_cast<unsigned char *>(const_cast<void *>(secret)), static_cast<unsigned RAD_LONG>(secretlen), 0);
    if (!BCRYPT_SUCCESS(status)) {
        ret = AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win_xb1.cpp", 99, kErrorCode, "CreateHash failed: 0x%08X", status));
        goto cleanup;
    }
    status = BCryptHashData(hashhandle, static_cast<unsigned char *>(const_cast<void *>(input)), static_cast<unsigned RAD_LONG>(inlen), 0);
    if (!BCRYPT_SUCCESS(status)) {
        ret = AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win_xb1.cpp", 106, kErrorCode, "HashData failed: 0x%08X", status));
        goto cleanup;
    }
    status = BCryptFinishHash(hashhandle, static_cast<unsigned char *>(output), static_cast<unsigned RAD_LONG>(outlen), 0);
    if (!BCRYPT_SUCCESS(status)) {
        ret = AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win_xb1.cpp", 113, kErrorCode, "FinishHash failed: 0x%08X", status));
        goto cleanup;
    }
    ret = 0;
cleanup:
    if (hashhandle)
        BCryptDestroyHash(hashhandle);
    if (alghandle)
        BCryptCloseAlgorithmProvider(alghandle, 0);
    return ret;
}
}}

namespace NRadEngine {
namespace NRadCrypt {
int HashSha1(const void *input, unsigned __int64 inlen, void *output, unsigned __int64 outlen) { return HashInternal(BCRYPT_SHA1_ALGORITHM, input, inlen, output, outlen, 0, 0); }
int HashSha256(const void *input, unsigned __int64 inlen, void *output, unsigned __int64 outlen) { return HashInternal(BCRYPT_SHA256_ALGORITHM, input, inlen, output, outlen, 0, 0); }
}
}

namespace NRadEngine { namespace NRadCrypt {

void DestroyHmacProvider(THmacHandle &hnd) {
    SHmacProv *prov = static_cast<SHmacProv *>(hnd.raw);
    CAllocatorSelect mem_(&CMemoryContext::System());
    if (prov) {
        if (prov->hash) {
            BCryptDestroyHash(prov->hash);
            prov->hash = 0;
        }
        if (prov->hsrc) {
            BCryptDestroyHash(prov->hsrc);
            prov->hash = 0;
        }
        if (prov->alg) {
            BCryptCloseAlgorithmProvider(prov->alg, 0);
            prov->alg = 0;
        }
        if (prov->objbuf) {
            CMemoryContext::Current().Free(prov->objbuf);
            prov->objbuf = 0;
        }
        CAllocator &old___ = CMemoryContext::Current();
        CMemoryContext::SetCurrent(&CMemoryContext::Current());
        CMemoryContext::Current().Free(CMemory::Destruct(prov));
        CMemoryContext::SetCurrent(&old___);
        hnd.raw = 0;
    }
}

}}

namespace NRadEngine { namespace NRadCrypt {

void DestroySymCryptor(void *&hnd)
{
    SSymCrypt *enc = (SSymCrypt *)hnd;
    CAllocatorSelect mem_(&CMemoryContext::System());
    if (enc) {
        if (enc->alg) {
            BCryptCloseAlgorithmProvider(enc->alg, 0);
            enc->alg = 0;
        }
        if (enc->key) {
            BCryptDestroyKey(enc->key);
            enc->key = 0;
        }
        if (enc->dat) {
            CMemoryContext::CurrentPtr()->Free(enc->dat);
            enc->dat = 0;
        }
        CAllocator *old___ = CMemoryContext::CurrentPtr();
        CMemoryContext::SetCurrent(CMemoryContext::CurrentPtr());
        CAllocator *ad_ = CMemoryContext::CurrentPtr();
        ad_->Free(CMemory::Destruct(enc));
        CMemoryContext::SetCurrent(old___);
        hnd = 0;
    }
}

}}

namespace NRadEngine {
namespace NRadCrypt {

int CreateHmacProvider(THmacHandle &hnd, EHmacAlgorithm alg, const void *keybuf, unsigned __int64 keylen)
{
    CAllocatorSelect mem_(&CMemoryContext::System());
    const wchar_t *algname;
    switch (alg) {
    case eHmacMd5:
        algname = BCRYPT_MD5_ALGORITHM;
        break;
    case eHmacSha1:
        algname = BCRYPT_SHA1_ALGORITHM;
        break;
    case eHmacSha256:
        algname = BCRYPT_SHA256_ALGORITHM;
        break;
    case eHmacSha384:
        algname = BCRYPT_SHA384_ALGORITHM;
        break;
    case eHmacSha512:
        algname = BCRYPT_SHA512_ALGORITHM;
        break;
    default:
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win_xb1.cpp", 288, RAD_SYM("RAD:CODE ERROR"), "invalid hmac algorithm");
    }
    SHmacProv *prov = RAD_NEW(SHmacProv);
    hnd.raw = prov;
    RAD_LONG status = BCryptOpenAlgorithmProvider(&prov->alg, algname, 0, BCRYPT_ALG_HANDLE_HMAC_FLAG);
    if (status < 0) {
        DestroyHmacProvider(hnd);
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win_xb1.cpp", 299, RAD_SYM("RAD:CODE ERROR"), "OpenAlgorithmProvider failed: 0x%08X", status);
    }
    unsigned RAD_LONG rlen = 0;
    status = BCryptGetProperty(prov->alg, BCRYPT_HASH_LENGTH, reinterpret_cast<unsigned char *>(&prov->hashlen), sizeof(prov->hashlen), &rlen, 0);
    if (status < 0) {
        DestroyHmacProvider(hnd);
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win_xb1.cpp", 308, RAD_SYM("RAD:CODE ERROR"), "GetProperty(hash length) failed: 0x%08X", status);
    }
    status = BCryptCreateHash(prov->alg, &prov->hash, 0, 0, static_cast<unsigned char *>(const_cast<void *>(keybuf)), static_cast<unsigned RAD_LONG>(keylen), BCRYPT_HASH_REUSABLE_FLAG);
    if (status < 0) {
        status = BCryptCreateHash(prov->alg, &prov->hsrc, 0, 0, static_cast<unsigned char *>(const_cast<void *>(keybuf)), static_cast<unsigned RAD_LONG>(keylen), 0);
        if (status < 0) {
        DestroyHmacProvider(hnd);
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win_xb1.cpp", 325, RAD_SYM("RAD:CODE ERROR"), "CreateHash failed: 0x%08X", status);
    }
    }
    if (prov->hsrc) {
        rlen = 0;
        status = BCryptGetProperty(prov->alg, BCRYPT_OBJECT_LENGTH, reinterpret_cast<unsigned char *>(&prov->objlen), sizeof(prov->objlen), &rlen, 0);
        if (status < 0) {
        DestroyHmacProvider(hnd);
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win_xb1.cpp", 335, RAD_SYM("RAD:CODE ERROR"), "GetProperty(object length) failed: 0x%08X", status);
    }
        prov->objbuf = static_cast<unsigned char *>(CMemoryContext::Current().Alloc(prov->objlen));
    }
    return 0;
}

}
}

namespace NRadEngine { namespace NRadCrypt {
unsigned __int64 HmacDigestSize(THmacHandle hnd) {
    const SHmacProv *prov = (const SHmacProv *)hnd.raw;
    return prov ? prov->hashlen : 0;
}
}}

namespace NRadEngine { namespace NRadCrypt {
int UpdateHmac(THmacHandle hnd, const void *buf, unsigned __int64 len)
{
    SHmacProv *prov = static_cast<SHmacProv *>(hnd.raw);
    if (!prov)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win_xb1.cpp", 384, RAD_SYM("RAD:CODE ERROR"), "HMAC Provider not initialized");
    if (!prov->hash) {
        const NTSTATUS status = BCryptDuplicateHash(prov->hsrc, &prov->hash, prov->objbuf, prov->objlen, 0);
        if (!BCRYPT_SUCCESS(status))
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win_xb1.cpp", 389, RAD_SYM("RAD:CODE ERROR"), "DuplicateHash failed: 0x%08X", status);
    }
    const NTSTATUS status = BCryptHashData(prov->hash, static_cast<unsigned char *>(const_cast<void *>(buf)), static_cast<unsigned RAD_LONG>(len), 0);
    if (!BCRYPT_SUCCESS(status))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win_xb1.cpp", 392, RAD_SYM("RAD:CODE ERROR"), "HashData failed: 0x%08X", status);
    return 0;
}
}}

namespace NRadEngine { namespace NRadCrypt {
int FinishHmac(THmacHandle hnd, void *digestbuf, unsigned __int64 digestlen)
{
    SHmacProv *prov = static_cast<SHmacProv *>(hnd.raw);
    if (!prov)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win_xb1.cpp", 400, RAD_SYM("RAD:CODE ERROR"), "HMAC Provider not initialized");
    const NTSTATUS status = BCryptFinishHash(prov->hash, static_cast<unsigned char *>(digestbuf), static_cast<unsigned RAD_LONG>(digestlen), 0);
    if (!BCRYPT_SUCCESS(status))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win_xb1.cpp", 404, RAD_SYM("RAD:CODE ERROR"), "FinishHash failed: 0x%08X", status);
    if (prov->hsrc) {
        BCryptDestroyHash(prov->hash);
        prov->hash = nullptr;
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadCrypt {
int CreateSymCryptor(void *&hnd, const void *secret, unsigned __int64 slen, unsigned int pad)
{
    CAllocatorSelect mem_(&CMemoryContext::System());
    unsigned RAD_LONG sz = 0;
    hnd = nullptr;
    SSymCrypt *enc = RAD_NEW(SSymCrypt)();
    hnd = enc;
    enc->padmode = pad ? BCRYPT_BLOCK_PADDING : 0;
    RAD_LONG status = BCryptOpenAlgorithmProvider(&enc->alg, BCRYPT_AES_ALGORITHM, nullptr, 0);
    if (status < 0) {
        DestroySymCryptor(hnd);
        return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win_xb1.cpp", 440, kErrorCode, "OpenAlgorithmProvider failed: 0x%08X", status));
    }
    status = BCryptSetProperty(enc->alg, BCRYPT_CHAINING_MODE, reinterpret_cast<unsigned char *>(const_cast<wchar_t *>(BCRYPT_CHAIN_MODE_CBC)), sizeof(BCRYPT_CHAIN_MODE_CBC), 0);
    if (status < 0) {
        DestroySymCryptor(hnd);
        return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win_xb1.cpp", 447, kErrorCode, "Set BCRYPT_CHAINING_MODE failed: 0x%08X", status));
    }
    unsigned RAD_LONG blocklen = 0;
    status = BCryptGetProperty(enc->alg, BCRYPT_BLOCK_LENGTH, reinterpret_cast<unsigned char *>(&blocklen), sizeof(blocklen), &sz, 0);
    if (status < 0) {
        return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win_xb1.cpp", 454, kErrorCode, "Get BCRYPT_BLOCK_LENGTH failed: 0x%08X", status));
    }
    enc->blocklen = blocklen;
    unsigned RAD_LONG keylen = 0;
    status = BCryptGetProperty(enc->alg, BCRYPT_OBJECT_LENGTH, reinterpret_cast<unsigned char *>(&keylen), sizeof(keylen), &sz, 0);
    if (status < 0) {
        DestroySymCryptor(hnd);
        return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win_xb1.cpp", 462, kErrorCode, "Get BCRYPT_OBJECT_LENGTH failed: 0x%08X", status));
    }
    enc->dat = CMemoryContext::Current().Alloc(keylen);
    CMemory::Fill(enc->dat, 0, keylen);
    status = BCryptGenerateSymmetricKey(enc->alg, &enc->key, static_cast<unsigned char *>(enc->dat), keylen, static_cast<unsigned char *>(const_cast<void *>(secret)), static_cast<unsigned RAD_LONG>(slen), 0);
    if (status < 0) {
        DestroySymCryptor(hnd);
        return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win_xb1.cpp", 471, kErrorCode, "GenerateSymmetricKey failed: 0x%08X", status));
    }
    hnd = enc;
    return 0;
}
}}

namespace NRadEngine {
namespace NRadCrypt {
unsigned __int64 SymCryptBlockLen(void *hnd) {
    const SSymCrypt *enc = (const SSymCrypt *)hnd;
    return enc ? enc->blocklen : 0;
}
}
}

namespace NRadEngine { namespace NRadCrypt {
int SymCrypt(void *hnd, const void *input, unsigned __int64 inlen, void *output, unsigned __int64 &outlen, const void *iv, unsigned __int64 ivlen, ECryptMode mode)
{
    SSymCrypt *enc = static_cast<SSymCrypt *>(hnd);
    if (!enc || !enc->alg || !enc->key || !enc->dat)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win_xb1.cpp", 514, RAD_SYM("RAD:CODE ERROR"), "Symmetric Cryptor not initialized");
    CTempArray<unsigned char, 0> ivtemp(ivlen);
    CMemory::Copy(ivtemp.Get(), iv, ivtemp.Size());
    RAD_LONG(WINAPI *CryptFn)(void *, unsigned char *, unsigned RAD_LONG, void *, unsigned char *, unsigned RAD_LONG, unsigned char *, unsigned RAD_LONG, unsigned RAD_LONG *, unsigned RAD_LONG) = mode == eEncrypt ? BCryptEncrypt : BCryptDecrypt;
    const char *cryptname = mode == eEncrypt ? "Encrypt" : "Decrypt";
    unsigned RAD_LONG sizereq;
    RAD_LONG status = CryptFn(enc->key, static_cast<unsigned char *>(const_cast<void *>(input)), static_cast<unsigned RAD_LONG>(inlen), nullptr, nullptr, static_cast<unsigned RAD_LONG>(ivlen), nullptr, 0, &sizereq, enc->padmode);
    if (status < 0)
        return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win_xb1.cpp", 526, kErrorCode, "Get size for %s failed: 0x%08X", cryptname, status));
    if (sizereq > outlen)
        return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win_xb1.cpp", 529, kErrorCode, "Out size %llu too small, need %u", outlen, sizereq));
    status = CryptFn(enc->key, static_cast<unsigned char *>(const_cast<void *>(input)), static_cast<unsigned RAD_LONG>(inlen), nullptr, ivtemp.Get(), static_cast<unsigned RAD_LONG>(ivlen), static_cast<unsigned char *>(output), static_cast<unsigned RAD_LONG>(outlen), &sizereq, enc->padmode);
    if (status < 0)
        return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win_xb1.cpp", 534, kErrorCode, "%s failed: 0x%08X", cryptname, status));
    outlen = sizereq;
    return 0;
}
}}
namespace NRadEngine {
namespace NRadCrypt {

void FreeKey(TEphemeralKey &key);

int AESDecrypt(TEphemeralKey key, const void *iv, unsigned __int64 ivlen, const void *in, unsigned __int64 inlen, void *out, unsigned __int64 &outlen) {
    ULONG resultlen;
    const NTSTATUS status = BCryptDecrypt(key, (PUCHAR)in, (ULONG)inlen, nullptr, (PUCHAR)iv, (ULONG)ivlen, (PUCHAR)out, (ULONG)outlen, &resultlen, BCRYPT_BLOCK_PADDING);
    if (!BCRYPT_SUCCESS(status))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win_xb1.cpp", 632, RAD_SYM("RAD:CODE ERROR"), "Decrypt failed: 0x%08X", status);
    outlen = resultlen;
    return 0;
}

unsigned __int64 AESDecryptLength(TEphemeralKey key, const void *iv, unsigned __int64 ivlen, const void *in, unsigned __int64 inlen) {
    ULONG resultlen;
    const NTSTATUS status = BCryptDecrypt(key, (PUCHAR)in, (ULONG)inlen, nullptr, (PUCHAR)iv, (ULONG)ivlen, nullptr, 0, &resultlen, BCRYPT_BLOCK_PADDING);
    if (!BCRYPT_SUCCESS(status))
        NWriteLog::WriteLog(NWriteLog::eError, 0, "Decrypt failed: 0x%08X", status);
    return resultlen;
}

int AESImportKey(TEphemeralKey &key, const void *keydata, unsigned __int64 keydatalen) {
    BCRYPT_ALG_HANDLE alg = nullptr;
    BCRYPT_KEY_HANDLE bkey = nullptr;
    int ret;
    NTSTATUS status;
    FreeKey(key);
    key = TEphemeralKey::kInvalid;
    status = BCryptOpenAlgorithmProvider(&alg, BCRYPT_AES_ALGORITHM, nullptr, 0);
    if (!BCRYPT_SUCCESS(status)) {
        ret = CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win_xb1.cpp", 554, RAD_SYM("RAD:CODE ERROR"), "OpenAlgorithmProvider failed: 0x%08X", status);
        goto cleanup;
    }
    status = BCryptSetProperty(alg, BCRYPT_CHAINING_MODE, (PUCHAR)BCRYPT_CHAIN_MODE_CBC, sizeof(BCRYPT_CHAIN_MODE_CBC), 0);
    if (!BCRYPT_SUCCESS(status)) {
        ret = CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win_xb1.cpp", 562, RAD_SYM("RAD:CODE ERROR"), "SetProperty (BCRYPT_CHAINING_MODE) failed: 0x%08X", status);
        goto cleanup;
    }
    status = BCryptGenerateSymmetricKey(alg, &bkey, nullptr, 0, (PUCHAR)keydata, (ULONG)keydatalen, 0);
    if (!BCRYPT_SUCCESS(status)) {
        ret = CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win_xb1.cpp", 569, RAD_SYM("RAD:CODE ERROR"), "GenerateSymmetricKey failed: 0x%08X", status);
        goto cleanup;
    }
    ret = 0;
    key = TEphemeralKey(bkey);
cleanup:
    if (ret && bkey)
        BCryptDestroyKey(bkey);
    if (alg)
        BCryptCloseAlgorithmProvider(alg, 0);
    return ret;
}

void FreeKey(TEphemeralKey &key) {
    if (key == TEphemeralKey::kInvalid)
        return;
    BCryptDestroyKey(BCRYPT_KEY_HANDLE(key));
    key = TEphemeralKey::kInvalid;
}

int ECDSAGenerateKey256(SECDSAKey256 &key) {
    int ret;
    NTSTATUS status;
    FreeKey(key.key);
    key.key = TEphemeralKey::kInvalid;
    BCRYPT_ALG_HANDLE alg = nullptr;
    BCRYPT_KEY_HANDLE bkey = nullptr;
    CTempArray<unsigned char, 0> keyblob;
    ULONG keybloblen;
    char *ptr;
    const BCRYPT_ECCKEY_BLOB *blob;
    status = BCryptOpenAlgorithmProvider(&alg, BCRYPT_ECDSA_P256_ALGORITHM, nullptr, 0);
    if (!BCRYPT_SUCCESS(status)) {
        ret = AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win_xb1.cpp", 174, kErrorCode, "OpenAlgorithmProvider failed: 0x%08X", status));
        goto cleanup;
    }
    status = BCryptGenerateKeyPair(alg, &bkey, 256, 0);
    if (!BCRYPT_SUCCESS(status)) {
        ret = AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win_xb1.cpp", 179, kErrorCode, "GenerateKeyPair failed: 0x%08X", status));
        goto cleanup;
    }
    status = BCryptFinalizeKeyPair(bkey, 0);
    if (!BCRYPT_SUCCESS(status)) {
        ret = AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win_xb1.cpp", 184, kErrorCode, "FinalizeKeyPair failed: 0x%08X", status));
        goto cleanup;
    }
    status = BCryptExportKey(bkey, nullptr, BCRYPT_ECCPUBLIC_BLOB, nullptr, 0, &keybloblen, 0);
    if (!BCRYPT_SUCCESS(status)) {
        ret = AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win_xb1.cpp", 191, kErrorCode, "ExportKey failed: 0x%08X", status));
        goto cleanup;
    }
    keyblob.Reset(keybloblen);
    status = BCryptExportKey(bkey, nullptr, BCRYPT_ECCPUBLIC_BLOB, keyblob.Get(), keybloblen, &keybloblen, 0);
    if (!BCRYPT_SUCCESS(status)) {
        ret = AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win_xb1.cpp", 199, kErrorCode, "ExportKey failed: 0x%08X", status));
        goto cleanup;
    }
    ptr = keyblob.GetString();
    blob = (const BCRYPT_ECCKEY_BLOB *)ptr;
    ptr += sizeof(BCRYPT_ECCKEY_BLOB);
    CMemory::Copy(key.x, ptr, sizeof(key.x));
    ptr += blob->cbKey;
    CMemory::Copy(key.y, ptr, sizeof(key.y));
    ret = 0;
    key.key = TEphemeralKey(bkey);
cleanup:
    if (ret && bkey)
        BCryptDestroyKey(bkey);
    if (alg)
        BCryptCloseAlgorithmProvider(alg, 0);
    return ret;
}

int HashSha1(const void *input, unsigned __int64 inlen, void *output, unsigned __int64 outlen, const void *secret, unsigned __int64 secretlen) {
    return HashInternal(BCRYPT_SHA1_ALGORITHM, input, inlen, output, outlen, secret, secretlen);
}

int HashSha256(const void *input, unsigned __int64 inlen, void *output, unsigned __int64 outlen, const void *secret, unsigned __int64 secretlen) {
    return HashInternal(BCRYPT_SHA256_ALGORITHM, input, inlen, output, outlen, secret, secretlen);
}

void Initialize() {}

void Shutdown() {}

int Sign256(TEphemeralKey key, const void *hash, unsigned __int64 hashlen, void *sig, unsigned __int64 siglen) {
    const BCRYPT_KEY_HANDLE bkey = key;
    ULONG resultlen;
    const NTSTATUS status = BCryptSignHash(bkey, nullptr, (PUCHAR)hash, (ULONG)hashlen, (PUCHAR)sig, (ULONG)siglen, &resultlen, 0);
    if (!BCRYPT_SUCCESS(status))
        return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win_xb1.cpp", 248, kErrorCode, "SignHash failed: 0x%08X", status));
    return 0;
}

}
}

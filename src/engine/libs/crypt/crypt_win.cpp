#include "essentials/callocator.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
#include <windows.h>
#include <wincrypt.h>
#include <bcrypt.h>
#include "engine/libs/crypt/crypttypes.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/error/cerrordb.h"
namespace NRadEngine {
namespace NRadCrypt {
int RSAImportPublicKey(TEphemeralKey &key, const void *keydata, unsigned __int64 len)
{
    int ret;
    BCRYPT_KEY_HANDLE bkey = 0;
    const CERT_CONTEXT *certctxt = CertCreateCertificateContext(X509_ASN_ENCODING, (const BYTE *)keydata, (DWORD)len);
    if (!certctxt)
        ret = AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win.cpp", RAD_BUILD_LINE(207, 209), kErrorCode, "CertCreateCertificateContext failed: 0x%08X", GetLastError()));
    else if (!CryptImportPublicKeyInfoEx2(X509_ASN_ENCODING, &certctxt->pCertInfo->SubjectPublicKeyInfo, 0, 0, &bkey))
        ret = AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win.cpp", RAD_BUILD_LINE(216, 218), kErrorCode, "CryptImportPublicKeyInfoEx2 failed: 0x%08X", GetLastError()));
    else {
        ret = 0;
        key = TEphemeralKey(bkey);
    }
    if (ret && bkey)
        BCryptDestroyKey(bkey);
    if (certctxt)
        CertFreeCertificateContext(certctxt);
    return 0;
}
}
}

namespace NRadEngine {
namespace NRadCrypt {
int RSAEncrypt(TEphemeralKey key, const void *in, unsigned __int64 inlen, void *out, unsigned __int64 &outlen) {
    unsigned RAD_LONG resultlen;
    const RAD_LONG status = BCryptEncrypt((BCRYPT_KEY_HANDLE)key.value, (PUCHAR)in, (ULONG)inlen, 0, 0, 0, (PUCHAR)out, (ULONG)outlen, &resultlen, BCRYPT_PAD_PKCS1);
    if (status)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win.cpp", RAD_BUILD_LINE(304, 306), RAD_SYM("RAD:CODE ERROR"), "BCryptEncrypt failed: 0x%08X", status);
    outlen = resultlen;
    return 0;
}
}
}
#include <ncrypt.h>
#include "essentials/cmemory.h"
#include "engine/libs/containers/cmemblock.h"
#include "engine/libs/containers/cstring.h"
#include "engine/libs/containers/ctemparray.h"
#include "engine/libs/containers/ctemptable.h"
namespace NRadEngine {
namespace NRadCrypt {

int DecodePem(CMemBlockA<0> &block, const char *pem, unsigned __int64 pemlen) {
    DWORD len;
    if (!CryptStringToBinaryA(pem, (DWORD)pemlen, CRYPT_STRING_BASE64_ANY, nullptr, &len, nullptr, nullptr))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win.cpp", 333, RAD_SYM("RAD:CODE ERROR"), "CryptStringToBinary failed");
    block.Resize(len, 1);
    if (!CryptStringToBinaryA(pem, (DWORD)pemlen, CRYPT_STRING_BASE64_ANY, (BYTE *)block.Get(), &len, nullptr, nullptr))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win.cpp", 340, RAD_SYM("RAD:CODE ERROR"), "CryptStringToBinary failed");
    return 0;
}

int RSADecrypt(TPersistentKey key, const void *in, unsigned __int64 inlen, void *out, unsigned __int64 &outlen) {
    BCRYPT_OAEP_PADDING_INFO padding;
    CMemory::Zero(&padding, sizeof(padding));
    padding.pszAlgId = BCRYPT_SHA1_ALGORITHM;
    DWORD resultlen;
    const SECURITY_STATUS status = NCryptDecrypt(key, (PBYTE)in, (DWORD)inlen, &padding, (PBYTE)out, (DWORD)outlen, &resultlen, NCRYPT_PAD_OAEP_FLAG);
    if (status)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win.cpp", 186, RAD_SYM("RAD:CODE ERROR"), "NCryptDecrypt failed: 0x%08X", status);
    outlen = resultlen;
    return 0;
}

unsigned __int64 RSADecryptLength(TPersistentKey key, const void *in, unsigned __int64 inlen) {
    BCRYPT_OAEP_PADDING_INFO padding;
    CMemory::Zero(&padding, sizeof(padding));
    padding.pszAlgId = BCRYPT_SHA1_ALGORITHM;
    DWORD resultlen;
    const SECURITY_STATUS status = NCryptDecrypt(key, (PBYTE)in, (DWORD)inlen, &padding, nullptr, 0, &resultlen, NCRYPT_PAD_OAEP_FLAG);
    if (status)
        NWriteLog::WriteLog(NWriteLog::eError, 0, "NCryptDecrypt failed: 0x%08X", status);
    return resultlen;
}

int RSAEncrypt(TPersistentKey key, const void *in, unsigned __int64 inlen, void *out, unsigned __int64 &outlen) {
    BCRYPT_OAEP_PADDING_INFO padding;
    CMemory::Zero(&padding, sizeof(padding));
    padding.pszAlgId = BCRYPT_SHA1_ALGORITHM;
    DWORD resultlen;
    const SECURITY_STATUS status = NCryptEncrypt(key, (PBYTE)in, (DWORD)inlen, &padding, (PBYTE)out, (DWORD)outlen, &resultlen, NCRYPT_PAD_OAEP_FLAG);
    if (status)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win.cpp", 139, RAD_SYM("RAD:CODE ERROR"), "NCryptEncrypt failed: 0x%08X", status);
    outlen = resultlen;
    return 0;
}

void FreeKey(TPersistentKey &key) {
    if (key == TPersistentKey::kInvalid)
        return;
    NCryptFreeObject(NCRYPT_KEY_HANDLE(key));
    key = TPersistentKey::kInvalid;
}

unsigned __int64 RSAEncryptLength(TEphemeralKey key, const void *in, unsigned __int64 inlen) {
    ULONG resultlen;
    const NTSTATUS status = BCryptEncrypt(key, (PUCHAR)in, (ULONG)inlen, nullptr, nullptr, 0, nullptr, 0, &resultlen, BCRYPT_PAD_PKCS1);
    if (status)
        NWriteLog::WriteLog(NWriteLog::eError, 0, "BCryptEncrypt failed: 0x%08X", status);
    return resultlen;
}

unsigned __int64 RSAEncryptLength(TPersistentKey key, const void *in, unsigned __int64 inlen) {
    BCRYPT_OAEP_PADDING_INFO padding;
    CMemory::Zero(&padding, sizeof(padding));
    padding.pszAlgId = BCRYPT_SHA1_ALGORITHM;
    DWORD resultlen;
    const SECURITY_STATUS status = NCryptEncrypt(key, (PBYTE)in, (DWORD)inlen, &padding, nullptr, 0, &resultlen, NCRYPT_PAD_OAEP_FLAG);
    if (status)
        NWriteLog::WriteLog(NWriteLog::eError, 0, "NCryptEncrypt failed: 0x%08X", status);
    return resultlen;
}

int RSAImportPrivateKey(TPersistentKey &key, const void *keydata, unsigned __int64 keydatalen, const char *password) {
    CTempArray<wchar_t, 0> wpassword;
    if (password) {
        wpassword.Reset(CSysString::Length(password) + 1);
        CSysString::ToWideChar(wpassword.Get(), password, wpassword.Used());
    }
    HCERTSTORE certstore = nullptr;
    const CERT_CONTEXT *cert = nullptr;
    NCRYPT_KEY_HANDLE nkey = 0;
    int ret;
    DWORD keyspec;
    BOOL freehandle;
    FreeKey(key);
    key = TPersistentKey::kInvalid;
    CRYPT_DATA_BLOB pfx = {(DWORD)keydatalen, (BYTE *)keydata};
    certstore = PFXImportCertStore(&pfx, wpassword.Get(), 0);
    if (!certstore) {
        ret = AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win.cpp", 59, kErrorCode, "PFXImportCertStore failed: 0x%08X", GetLastError()));
        goto cleanup;
    }
    cert = CertFindCertificateInStore(certstore, X509_ASN_ENCODING | PKCS_7_ASN_ENCODING, 0, CERT_FIND_HAS_PRIVATE_KEY, nullptr, nullptr);
    if (!cert) {
        ret = AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win.cpp", 68, kErrorCode, "CertFindCertificateInStore failed: 0x%08X", GetLastError()));
        goto cleanup;
    }
    if (!CryptAcquireCertificatePrivateKey(cert, CRYPT_ACQUIRE_ONLY_NCRYPT_KEY_FLAG, nullptr, &nkey, &keyspec, &freehandle)) {
        ret = AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win.cpp", 77, kErrorCode, "CryptAcquireCertificatePrivateKey failed: 0x%08X", GetLastError()));
        goto cleanup;
    }
    ret = 0;
    key = TPersistentKey(nkey);
cleanup:
    if (ret && nkey)
        NCryptFreeObject(nkey);
    if (certstore)
        CertCloseStore(certstore, CERT_CLOSE_STORE_FORCE_FLAG);
    return ret;
}

int RSAVerifySignature(TEphemeralKey key, const void *input, unsigned __int64 inputlen, const void *sig, unsigned __int64 siglen, unsigned int &verified) {
    verified = 0;
    unsigned char hash[32];
    RAD_RETURN_ON_ERROR(HashSha256(input, inputlen, hash, sizeof(hash)));
    BCRYPT_PKCS1_PADDING_INFO padding;
    padding.pszAlgId = BCRYPT_SHA256_ALGORITHM;
    const NTSTATUS status = BCryptVerifySignature(key, &padding, hash, sizeof(hash), (PUCHAR)sig, (ULONG)siglen, BCRYPT_PAD_PKCS1);
    if (status == (NTSTATUS)0xc000a000)
        return 0;
    if (!status) {
        verified = 1;
        return 0;
    }
    return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/crypt/crypt_win.cpp", 268, kErrorCode, "BCryptVerifySignature failed: 0x%08X", GetLastError()));
}

}
}

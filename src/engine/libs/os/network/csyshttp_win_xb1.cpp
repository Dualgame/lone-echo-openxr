#include "error/errormacros.h"
#include <windows.h>
#include "essentials/csymbol64.h"
#include "containers/cmemparms.h"
#include "essentials/padding.h"
#include "essentials/cmemory.h"
#include "os/csysstring.h"
#include "essentials/callocator.h"
#include "essentials/cmemorycontext.h"
#include "essentials/callocatorselect.h"
#include "os/thread/csysthread.h"
#include "threading/cthreaddata.h"
#include "threading/cwaitevent.h"
#include "containers/cflags.h"
#include "containers/ctable.h"
#include "containers/cstring.h"
#include "containers/chashtable.h"
#include "containers/cfixedstring.h"
#include "error/cerrmsg.h"
#include "os/network/csyshttp.h"
#include "containers/cstackallocator.h"
#include "containers/cmemblock.h"
#include "containers/ctemptable.h"

#define RAD_SRC RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/os/network/csyshttp_win_xb1.cpp"

#include <versionhelpers.h>
#include <wrl.h>
#include <msxml6.h>
#include <comutil.h>
namespace NRadEngine {

template <> inline CString *CMemory::Construct<CString>(void *mem) { return new (mem) CString(CMemParmsT<unsigned __int64>()); }
template <> inline CString *CMemory::Construct<CString, const char *&, const char *&>(void *p, const char *&b, const char *&e) { return new (p) CString(std::forward<const char *&>(b), std::forward<const char *&>(e), 0, CMemParmsT<unsigned __int64>()); }

typedef CHashTable<CString, unsigned __int64, &CastHashKey<unsigned __int64> > CHeaderTable;
struct SSysHttpConnection {
    CString host = CString("", 0, CMemParmsT<unsigned __int64>());
    unsigned short port = CSysHttp::kAutoPort;
    SPad<2> pad0;
    unsigned int https = 0;
};
static_assert(sizeof(SSysHttpConnection) == 0x40, "sizeof SSysHttpConnection");

class CHttpRequestStream : public Microsoft::WRL::RuntimeClass<Microsoft::WRL::RuntimeClassFlags<Microsoft::WRL::ClassicCom>,
                                                               ISequentialStream, IDispatch> {
public:
    CTable<char> data;
    unsigned __int64 readloc;
    CHttpRequestStream();
    unsigned __int64 Size() const { return data.Used(); }
    const char *Data() const { return data.Get(); }
    STDMETHODIMP Read(void *buffer, ULONG buffersize, ULONG *bytesread);
    STDMETHODIMP Write(const void *buffer, ULONG buffersize, ULONG *byteswritten);
    STDMETHODIMP GetTypeInfoCount(UINT *) { return E_NOTIMPL; }
    STDMETHODIMP GetTypeInfo(UINT, LCID, ITypeInfo **) { return E_NOTIMPL; }
    STDMETHODIMP GetIDsOfNames(const IID &, LPOLESTR *, UINT, LCID, DISPID *);
    STDMETHODIMP Invoke(DISPID, const IID &, LCID, WORD, DISPPARAMS *, VARIANT *, EXCEPINFO *, UINT *) { return S_OK; }
};
static_assert(sizeof(CHttpRequestStream) == 0x58, "sizeof CHttpRequestStream");

class CHttpRequest : public Microsoft::WRL::RuntimeClass<Microsoft::WRL::RuntimeClassFlags<Microsoft::WRL::ClassicCom>,
                                                         IXMLHTTPRequest3Callback> {
public:
    Microsoft::WRL::ComPtr<IXMLHTTPRequest3> request;
    Microsoft::WRL::ComPtr<CHttpRequestStream> respdatastream;
    CAllocator *allocator;
    HRESULT result;
    unsigned int respcode;
    CString respreason;
    CHeaderTable respheaders;
    CWaitEvent evt;
protected:
    STDMETHODIMP OnRedirect(IXMLHTTPRequest2 *, const WCHAR *) { return S_OK; }
    STDMETHODIMP OnHeadersAvailable(IXMLHTTPRequest2 *pXHR, DWORD dwStatus, const WCHAR *pwszStatus);
    STDMETHODIMP OnDataAvailable(IXMLHTTPRequest2 *, ISequentialStream *) { return S_OK; }
    STDMETHODIMP OnResponseReceived(IXMLHTTPRequest2 *pXHR, ISequentialStream *pResponseStream);
    STDMETHODIMP OnError(IXMLHTTPRequest2 *pXHR, HRESULT hrError);
    STDMETHODIMP OnClientCertificateRequested(IXMLHTTPRequest3 *, DWORD, const WCHAR **) { return S_OK; }
    STDMETHODIMP OnServerCertificateReceived(IXMLHTTPRequest3 *, DWORD, DWORD, const XHR_CERT *) { return S_OK; }
public:
    CHttpRequest();
    virtual ~CHttpRequest();
    HRESULT RuntimeClassInitialize();
    int Create(const wchar_t *method, const wchar_t *url);
    int Send(const char *body, unsigned __int64 size);
    int SetRequestHeader(const char *key, const char *value);
    unsigned __int64 ResponseCode() const {
        if (respcode >= 100 && respcode < 1000)
            return respcode;
        return 0;
    }
};
static_assert(sizeof(CHttpRequest) == 0xf0, "sizeof CHttpRequest");

struct SSysHttpRequest {
    Microsoft::WRL::ComPtr<CHttpRequest> ptr;
};

struct SSysHttpRequestLessThan8 : public IDispatch {
    IXMLHTTPRequest *request;
    CWaitEvent evt;
    CAllocator *allocator;
    unsigned RAD_LONG refcount;
    RAD_LONG status;
    CString reason;
    CString response;
    CHeaderTable responseheaders;
    SSysHttpRequestLessThan8();
    virtual ~SSysHttpRequestLessThan8();
    STDMETHODIMP QueryInterface(REFIID riid, void **ppv);
    STDMETHODIMP_(ULONG) AddRef();
    STDMETHODIMP_(ULONG) Release();
    STDMETHODIMP GetTypeInfoCount(UINT *) { return E_NOTIMPL; }
    STDMETHODIMP GetTypeInfo(UINT, LCID, ITypeInfo **) { return E_NOTIMPL; }
    STDMETHODIMP GetIDsOfNames(const IID &, LPOLESTR *, UINT, LCID, DISPID *);
    STDMETHODIMP Invoke(DISPID, const IID &, LCID, WORD, DISPPARAMS *, VARIANT *, EXCEPINFO *, UINT *);
};
static_assert(sizeof(SSysHttpRequestLessThan8) == 0x118, "sizeof SSysHttpRequestLessThan8");

static inline int CreateWinError(const char *file, unsigned int line, const char *msg) {
    return CErrMsg::CreateAndAddError(file, line, RAD_SYM("Win Http Error"), "Win HTTP Error: %s", msg);
}

static int TranslateWinError(const char *file, unsigned int line, HRESULT result) {
    if (FAILED(result)) {
        CFixedStringT<512> msg;
        if (FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS | FORMAT_MESSAGE_FROM_HMODULE |
                               FORMAT_MESSAGE_MAX_WIDTH_MASK,
                           NULL, result, 0, msg.data, 0, NULL))
            return CreateWinError(file, line, MakeTStrPrintF<512>("%s(0x%08X)", msg.data, result));
        return CreateWinError(file, line, MakeTStrPrintF<512>("0x%08X", result));
    }
    return 0;
}

#define RAD_CHECK_HR(line, x) { HRESULT result_ = (x); int erval_ = TranslateWinError(RAD_SRC, line, result_); if (erval_ != 0) return erval_; }

CHttpRequestStream::CHttpRequestStream() : data(CMemParmsT<unsigned __int64>(512, 512)), readloc(0) {
}

HRESULT CHttpRequestStream::Read(void *buffer, ULONG buffersize, ULONG *bytesread) {
    if (!buffer)
        return E_INVALIDARG;
    HRESULT res = S_OK;
    if (readloc + buffersize > data.Used()) {
        buffersize = (ULONG)(data.Used() - readloc);
        res = S_FALSE;
    }
    if (buffersize)
        CMemory::Copy(buffer, data.Get() + readloc, buffersize);
    if (bytesread)
        *bytesread = buffersize;
    readloc += buffersize;
    return res;
}

HRESULT CHttpRequestStream::Write(const void *buffer, ULONG buffersize, ULONG *byteswritten) {
    if (!buffer)
        return E_INVALIDARG;
    if (buffersize) {
        data.Reserve(buffersize);
        CMemory::Copy(data.Get() + data.Used(), buffer, buffersize);
        data.SetUsed(data.Used() + buffersize, 0);
    }
    if (byteswritten)
        *byteswritten = buffersize;
    return S_OK;
}

HRESULT CHttpRequestStream::GetIDsOfNames(const IID &, LPOLESTR *, UINT, LCID, DISPID *) {
    return DISP_E_UNKNOWNNAME;
}

}
namespace NRadEngine {

HRESULT CHttpRequest::OnHeadersAvailable(IXMLHTTPRequest2 *pXHR, DWORD dwStatus, const WCHAR *pwszStatus) {
    CAllocatorSelect as_(allocator);
    respcode = dwStatus;
    respreason = CString(CMemParmsT<unsigned __int64>(CSysString::Length(pwszStatus, (unsigned __int64)-1) + 1, 0));
    CSysString::FromWideChar(respreason.GetString(), pwszStatus, respreason.Allocated());
    respreason.SetUsed(respreason.Allocated(), 0);
    wchar_t *wheaders = NULL;
    HRESULT hr = request->GetAllResponseHeaders(&wheaders);
    if (FAILED(hr))
        return hr;
    CString headers(CMemParmsT<unsigned __int64>(CSysString::Length(wheaders, (unsigned __int64)-1) + 1, 0));
    CSysString::FromWideChar(headers.GetString(), wheaders, headers.Allocated());
    headers.SetUsed(headers.Allocated(), 0);
    if (wheaders) {
        CoTaskMemFree(wheaders);
        wheaders = NULL;
    }
    const char *header = headers.Ascii();
    unsigned __int64 headersize = headers.Length();
    while (headersize > 0) {
        const unsigned __int64 endidx = CSysString::IndexOf(header, headersize, "\r\n", 2, 1, 0);
        const unsigned __int64 linelen = endidx + 2;
        if (endidx == (unsigned __int64)-1 || linelen > headersize)
            return E_FAIL;
        const char *line = header;
        header += linelen;
        headersize -= linelen;
        if (endidx > 0) {
            CSymbol64 key((__int64)-1);
            CString value((CMemParmsT<unsigned __int64>()));
            if (!CSysHttp::ParseFieldLine(line, endidx, key, value))
                return E_FAIL;
            respheaders.FindOrCreate(key.value) = value;
        }
    }
    return S_OK;
}

}

namespace NRadEngine {

HRESULT CHttpRequest::OnResponseReceived(IXMLHTTPRequest2 *pXHR, ISequentialStream *pResponseStream) {
    result = S_OK;
    evt.SignalEvent();
    return result;
}

}
namespace NRadEngine {
HRESULT CHttpRequest::OnError(IXMLHTTPRequest2 *pXHR, HRESULT hrError) {
    CAllocatorSelect as_(allocator);
    do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CHttpRequest OnError callback with hresult 0x%08X", hrError); } while (0);
    result = hrError;
    if (hrError == INET_E_RESOURCE_NOT_FOUND) {
        respcode = 404;
        respreason = "Not Found";
    }
    evt.SignalEvent();
    return result;
}
}
namespace NRadEngine {

CHttpRequest::CHttpRequest() : allocator(NULL), result(S_OK), respcode(0), respreason(CMemParmsT<unsigned __int64>()), respheaders(CMemParmsT<unsigned __int64>(0, 256)) {
    evt.Initialize(0, 1);
}
}
namespace NRadEngine {
CHttpRequest::~CHttpRequest() {
    CAllocatorSelect as_(allocator);
    evt.Shutdown();
}
}

namespace NRadEngine {
HRESULT CHttpRequest::RuntimeClassInitialize() {
    HRESULT hr = CoCreateInstance(__uuidof(FreeThreadedXMLHTTP60), NULL, CLSCTX_ALL, IID_PPV_ARGS(&request));
    if (FAILED(hr)) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CHttpRequest CoCreateInstance failed with hresult 0x%08X", hr); } while (0);
        result = hr;
        return hr;
    }
    if (request == nullptr) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CHttpRequest request allocation failed"); } while (0);
        result = E_FAIL;
        return E_FAIL;
    }
    respdatastream = Microsoft::WRL::Make<CHttpRequestStream>();
    if (respdatastream == nullptr) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "CHttpRequest request stream creation failed"); } while (0);
        result = E_FAIL;
        return E_FAIL;
    }
    allocator = &CMemoryContext::Current();
    result = S_OK;
    return S_OK;
}
}
namespace NRadEngine {
int CHttpRequest::Create(const wchar_t *method, const wchar_t *url) {
    CAllocatorSelect as_(allocator);
    RAD_CHECK_HR(467, request->Open(method, url, this, NULL, NULL, NULL, NULL));
    RAD_CHECK_HR(471, request->SetRequestHeader(L"User-Agent", L"rad-http"));
    RAD_CHECK_HR(472, request->SetCustomResponseStream(respdatastream.Get()));
    return 0;
}
}
namespace NRadEngine {
int CHttpRequest::Send(const char *body, unsigned __int64 size) {
    CAllocatorSelect as_(allocator);
    if (body && size) {
        Microsoft::WRL::ComPtr<CHttpRequestStream> bodystream;
        bodystream = Microsoft::WRL::Make<CHttpRequestStream>();
        if (bodystream == nullptr)
            return CreateWinError(RAD_SRC, 487, "body stream allocation failed");
        RAD_CHECK_HR(490, bodystream->Write(body, (ULONG)size, NULL));
        RAD_CHECK(SetRequestHeader("Content-Length", MakeTStrPrintF<512>("%llu", size)));
        {
            HRESULT result_ = request->Send(bodystream.Get(), bodystream->Size());
            int erval_ = TranslateWinError(RAD_SRC, 496, result_);
            if (erval_ != 0) {
                if (0)
                    ProxyHandleError(erval_);
                return erval_;
            }
        }
    } else {
        RAD_CHECK_HR(499, request->Send(NULL, 0));
    }
    return 0;
}
}

namespace NRadEngine {

int CHttpRequest::SetRequestHeader(const char *key, const char *value) {
    CAllocatorSelect as_(allocator);
    CTempArray<wchar_t, 0> wkeystr(CSysString::Length(key) + 1);
    CTempArray<wchar_t, 0> wvaluestr(CSysString::Length(value) + 1);
    CSysString::ToWideChar(wkeystr.data, key, wkeystr.count);
    CSysString::ToWideChar(wvaluestr.data, value, wvaluestr.count);
    RAD_CHECK_HR(517, request->SetRequestHeader(wkeystr.data, wvaluestr.data));
    return 0;
}

}

namespace NRadEngine {
SSysHttpRequestLessThan8::SSysHttpRequestLessThan8()
    : request(NULL), allocator(&CMemoryContext::Current()), refcount(1), status(0),
      reason(CMemParmsT<unsigned __int64>()), response(CMemParmsT<unsigned __int64>()), responseheaders(CMemParmsT<unsigned __int64>(0, 256)) {
    evt.Initialize(0, 1);
}
}
namespace NRadEngine {
SSysHttpRequestLessThan8::~SSysHttpRequestLessThan8() {
    if (request)
        request->Release();
}
}
namespace NRadEngine {

HRESULT SSysHttpRequestLessThan8::QueryInterface(REFIID riid, void **ppv) {
    if (!ppv)
        return E_INVALIDARG;
    *ppv = NULL;
    if (riid == IID_IUnknown || riid == IID_IDispatch)
        *ppv = static_cast<IDispatch *>(this);
    if (*ppv) {
        ((IUnknown *)*ppv)->AddRef();
        return S_OK;
    }
    return E_NOINTERFACE;
}

ULONG SSysHttpRequestLessThan8::AddRef() {
    return InterlockedIncrement((LONG *)&refcount);
}

ULONG SSysHttpRequestLessThan8::Release() {
    return InterlockedDecrement((LONG *)&refcount);
}

HRESULT SSysHttpRequestLessThan8::GetIDsOfNames(const IID &, LPOLESTR *, UINT, LCID, DISPID *) {
    return E_NOTIMPL;
}

}
#define RAD_VERIFY(expr) do { do { if (!(expr)) { } } while (0); do { } while (0); } while (0)
namespace NRadEngine {
HRESULT SSysHttpRequestLessThan8::Invoke(DISPID dispIdMember, const IID &riid, LCID lcid, WORD wFlags, DISPPARAMS *pDispParams,
                                         VARIANT *pVarResult, EXCEPINFO *pExcepInfo, UINT *puArgErr) {
    RAD_LONG state;
    RAD_VERIFY(request->get_readyState(&state) == S_OK);
    if (state == 4) {
        CAllocatorSelect _(allocator);
        _bstr_t bstr;
        RAD_VERIFY(request->get_status(&status) == S_OK);
        RAD_VERIFY(request->get_statusText(bstr.GetAddress()) == S_OK);
        reason = bstr.GetBSTR();
        CString headers((CMemParmsT<unsigned __int64>()));
        RAD_VERIFY(request->getAllResponseHeaders(bstr.GetAddress()) == S_OK);
        headers = bstr.GetBSTR();
        const char *header = headers.Ascii();
        while (*header && !CSysString::Equal(header, "\r\n", 1, 2)) {
            CSymbol64 key((__int64)-1);
            const char *c = header;
            while (*c != ':')
                ++c;
            key = CSymbol64(CSymbol64::CalculateSymbolValue(header, -1, 0, c - header, 0));
            c += 2;
            header = c;
            while (!CSysString::Equal(c, "\r\n", 1, 2))
                ++c;
            responseheaders.FindOrCreate(key.value, header, c);
            c += 2;
            header = c;
        }
        if (status == 200) {
            RAD_VERIFY(request->get_responseText(bstr.GetAddress()) == S_OK);
            response = bstr.GetBSTR();
        } else
            response = "";
        evt.SignalEvent();
    }
    return S_OK;
}
}
namespace NRadEngine {

int CSysHttp::Initialize() {
    CoInitializeEx(NULL, COINIT_MULTITHREADED);
    return 0;
}

void CSysHttp::Shutdown() {
    CoUninitialize();
}

}
namespace NRadEngine {
int CSysHttp::CreateConnection(unsigned __int64 &connhandle, const char *host, unsigned int https, unsigned short port) {
    SSysHttpConnection *conn = RAD_NEW_IN_(CMemoryContext::Current(), SSysHttpConnection)();
    connhandle = (unsigned __int64)conn;
    if (!conn)
        return CreateWinError(RAD_SRC, 774, "connection allocation failed");
    conn->host = host;
    conn->port = port;
    conn->https = https;
    return 0;
}
}

namespace NRadEngine {

void CSysHttp::DestroyConnection(unsigned __int64 &connhandle) {
    if (connhandle != kInvalidConnHandle) {
        SSysHttpConnection *conn = (SSysHttpConnection *)connhandle;
        RAD_DELETE_IN_(CMemoryContext::Current(), conn);
        connhandle = kInvalidConnHandle;
    }
}

}

namespace NRadEngine {
int CSysHttp::CreateRequest(void *&reqhandle, unsigned __int64 connhandle, ERequestMethod method, const char *resource) {
    const unsigned __int64 conn = connhandle;
    if (reqhandle != kInvalidReqHandle)
        DestroyRequest(reqhandle);
    if (!IsWindows8OrGreater())
        reqhandle = RAD_NEW_IN_(CMemoryContext::Current(), SSysHttpRequestLessThan8);
    else
        reqhandle = RAD_NEW_IN_(CMemoryContext::Current(), SSysHttpRequest);
    if (!reqhandle)
        return CreateWinError(RAD_SRC, 819, "request allocation failed");
    CString url((CMemParmsT<unsigned __int64>()));
    url.SetAllocator(CThreadData<CStackAllocator, 0>::Instance_());
    url.SPrintF("%s://%s%s/%s", ((SSysHttpConnection *)conn)->https ? "HTTPS" : "HTTP",
                ((SSysHttpConnection *)conn)->host.Ascii(),
                ((SSysHttpConnection *)conn)->port != kAutoPort
                    ? (const char *)MakeTStrPrintF<512>(":%d", ((SSysHttpConnection *)conn)->port)
                    : "",
                resource);
    if (!IsWindows8OrGreater()) {
        SSysHttpRequestLessThan8 *req = (SSysHttpRequestLessThan8 *)reqhandle;
        RAD_CHECK_HR(837, CoCreateInstance(__uuidof(XMLHTTP60), NULL, CLSCTX_ALL, __uuidof(IXMLHTTPRequest), (void **)&req->request));
        RAD_CHECK_HR(841, req->request->open(_bstr_t(kRequestMethodStrings[method]), _bstr_t(url.Ascii()), _variant_t(true),
                                             _variant_t(), _variant_t()));
        RAD_CHECK_HR(842, req->request->put_onreadystatechange((IDispatch *)reqhandle));
    } else {
        CTempArray<wchar_t, 0> wurl(url.Length() + 1);
        CSysString::ToWideChar(wurl.data, url.Ascii(), wurl.count);
        wchar_t *wmethod;
        switch (method) {
        default:
        case eGet:
            wmethod = L"GET";
            break;
        case ePost:
            wmethod = L"POST";
            break;
        case ePut:
            wmethod = L"PUT";
            break;
        }
        SSysHttpRequest *req = (SSysHttpRequest *)reqhandle;
        RAD_CHECK_HR(866, Microsoft::WRL::Details::MakeAndInitialize<CHttpRequest>(&req->ptr));
        RAD_CHECK(req->ptr->Create(wmethod, wurl.data));
    }
    return 0;
}
}

namespace NRadEngine {
void CSysHttp::DestroyRequest(void *&reqhandle) {
    if (reqhandle != kInvalidReqHandle) {
        if (!IsWindows8OrGreater()) {
            SSysHttpRequestLessThan8 *req = (SSysHttpRequestLessThan8 *)reqhandle;
            req->request->put_onreadystatechange(NULL);
            RAD_DELETE_IN_(CMemoryContext::Current(), req);
        } else
            RAD_DELETE_IN_(CMemoryContext::Current(), (SSysHttpRequest *)reqhandle);
        reqhandle = kInvalidReqHandle;
    }
}
}

namespace NRadEngine {
int CSysHttp::PerformRequest(void *reqhandle, const char *body, unsigned __int64 length) {
    if (!IsWindows8OrGreater()) {
        RAD_CHECK_HR(940, ((SSysHttpRequestLessThan8 *)reqhandle)->request->send(_variant_t(body)));
    } else {
        RAD_CHECK(((SSysHttpRequest *)reqhandle)->ptr->Send(body, length));
    }
    return 0;
}
}
namespace NRadEngine {

unsigned int CSysHttp::ResponseReady(void *reqhandle) {
    if (!IsWindows8OrGreater())
        return CSysThread::WaitOnEvent(((SSysHttpRequestLessThan8 *)reqhandle)->evt.h, 0);
    return CSysThread::WaitOnEvent(((SSysHttpRequest *)reqhandle)->ptr->evt.h, 0);
}
int CSysHttp::ResponseDataSize(void *reqhandle, unsigned __int64 &size) {
    if (!IsWindows8OrGreater())
        size = ((SSysHttpRequestLessThan8 *)reqhandle)->response.Length();
    else
        size = ((SSysHttpRequest *)reqhandle)->ptr->respdatastream->Size();
    return 0;
}
}
namespace NRadEngine {
int CSysHttp::ReadResponseData(void *reqhandle, char *buffer, unsigned __int64 size) {
    unsigned __int64 respsize;
    ResponseDataSize(reqhandle, respsize);
    if (size < respsize)
        return CreateWinError(RAD_SRC, 1000, "insufficient space for response");
    if (!IsWindows8OrGreater())
        CMemory::Copy(buffer, ((SSysHttpRequestLessThan8 *)reqhandle)->response.Ascii(), size);
    else
        CMemory::Copy(buffer, ((SSysHttpRequest *)reqhandle)->ptr->respdatastream->data.Get(), size);
    return 0;
}
}
namespace NRadEngine {

#if RAD_HTTP_STATUSCODE_U32
int CSysHttp::ResponseStatusCode(void *reqhandle, unsigned int &code) {
    if (!IsWindows8OrGreater())
        code = (unsigned int)((SSysHttpRequestLessThan8 *)reqhandle)->status;
    else
        code = (unsigned int)((SSysHttpRequest *)reqhandle)->ptr->ResponseCode();
    if (code >= 100 && code < 1000)
        return 0;
    return CreateWinError(RAD_SRC, 1030, MakeTStrPrintF<512>("invalid status code %u", code));
}
#else
int CSysHttp::ResponseStatusCode(void *reqhandle, unsigned __int64 &code) {
    if (!IsWindows8OrGreater())
        code = ((SSysHttpRequestLessThan8 *)reqhandle)->status;
    else
        code = ((SSysHttpRequest *)reqhandle)->ptr->ResponseCode();
    if (code >= 100 && code < 1000)
        return 0;
    return CreateWinError(RAD_SRC, 1030, MakeTStrPrintF<512>("invalid status code %llu", code));
}
#endif

int CSysHttp::ResponseStatusReason(void *reqhandle, const char *&reason) {
    if (!IsWindows8OrGreater())
        reason = ((SSysHttpRequestLessThan8 *)reqhandle)->reason.Ascii();
    else
        reason = ((SSysHttpRequest *)reqhandle)->ptr->respreason.Ascii();
    return 0;
}

}

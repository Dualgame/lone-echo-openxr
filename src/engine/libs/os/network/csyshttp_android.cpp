// Android twin of csyshttp_win_xb1.cpp: no HTTP client. The single-player game does not need one; every call fails without a wait.
#include "containers/cfixedstring.h"
#include "error/cerrmsg.h"
#include "essentials/csymbol64.h"
#include "os/network/csyshttp.h"

namespace NRadEngine {
static int NoHttp() { return CErrMsg::CreateAndAddError(__FILE__, 9, RAD_SYM("RAD:CODE ERROR"), "no HTTP client in this build"); }
int CSysHttp::Initialize() { return 0; }
void CSysHttp::Shutdown() {}
int CSysHttp::CreateConnection(unsigned __int64 &connhandle, const char *, unsigned int, unsigned short) { connhandle = kInvalidConnHandle; return NoHttp(); }
void CSysHttp::DestroyConnection(unsigned __int64 &connhandle) { connhandle = kInvalidConnHandle; }
int CSysHttp::CreateRequest(void *&reqhandle, unsigned __int64, ERequestMethod, const char *) { reqhandle = kInvalidReqHandle; return NoHttp(); }
void CSysHttp::DestroyRequest(void *&reqhandle) { reqhandle = kInvalidReqHandle; }
int CSysHttp::SetRequestHeader(void *, const char *, const char *) { return NoHttp(); }
int CSysHttp::SetClientCertificate(void *, const unsigned char *, unsigned __int64) { return NoHttp(); }
int CSysHttp::PerformRequest(void *, const char *, unsigned __int64) { return NoHttp(); }
int CSysHttp::WaitOnRequest(void *) { return NoHttp(); }
unsigned int CSysHttp::ResponseReady(void *) { return 1; }
int CSysHttp::ResponseStatusCode(void *, unsigned __int64 &code) { code = 0; return NoHttp(); }
int CSysHttp::ResponseStatusReason(void *, const char *&reason) { reason = ""; return NoHttp(); }
int CSysHttp::ResponseHeaderValue(void *, CSymbol64, const char *&value) { value = ""; return NoHttp(); }
int CSysHttp::ResponseDataSize(void *, unsigned __int64 &size) { size = 0; return NoHttp(); }
int CSysHttp::ReadResponseData(void *, char *, unsigned __int64) { return NoHttp(); }
}  // namespace NRadEngine

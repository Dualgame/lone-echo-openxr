#include "engine/libs/containers/cstring.h"
#include "essentials/safecast.h"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include "os/csysstring.h"
#include "resource/cresource.h"
#include "resource/cresourceinstance.h"
#include "runtime/cpassthroughresource.h"
#include "animation/cskeletonresource.h"
#include "gs/cgtexturestreamingresource.h"
#include "gs/cgstandaloneshader.h"
#include "gs/cgfseffectsresource.h"
#include "gs/cgmeshlistresource.h"
#include "gs/cgvisibilityresource.h"
#include "engine/libs/simd/intrin_x86.h"
#include "engine/libs/presence/cpresencefactory.h"
#include "engine/libs/essentials/ccomputesizestream.h"
#include "engine/libs/io/serializers.h"
#include "animation/canimsetresource.h"
#include "runtime/cquantizerresource.h"
#include "archive/carchiveresource.h"
#include "error/cerrmsg.h"
#include "containers/cfixedstring.h"
#include "essentials/cmemory.h"
#include "error/errormacros.h"
#include "os/network/csysnet.h"
#include "os/csysos.h"
#include "os/network/csystcpip.h"
#include "essentials/csymbol64.h"

#define RAD_SRC RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/os/network/csystcpip_win_xb1.cpp"

namespace NRadEngine {

static const char *TranslateWinsockError(__int64 winsockerror);
static int ErrorResult(int winsockerror);

#define RAD_WSA_CHECK(x) { int errval__ = (x); if (errval__ == SOCKET_ERROR) { int wsaerr_ = WSAGetLastError(); return ErrorResult(wsaerr_); } }

}

namespace NRadEngine {
static const char *TranslateWinsockError(__int64 winsockerror)
{
    const char *errortext = "<untranslated error>";
#ifdef LEQ_ANDROID
    errortext = strerror((int)winsockerror);
#else
    switch (winsockerror) {
    case WSA_INVALID_HANDLE: errortext = "WSA_INVALID_HANDLE"; break;
    case WSA_NOT_ENOUGH_MEMORY: errortext = "WSA_NOT_ENOUGH_MEMORY"; break;
    case WSA_INVALID_PARAMETER: errortext = "WSA_INVALID_PARAMETER"; break;
    case WSA_OPERATION_ABORTED: errortext = "WSA_OPERATION_ABORTED"; break;
    case WSA_IO_INCOMPLETE: errortext = "WSA_IO_INCOMPLETE"; break;
    case WSA_IO_PENDING: errortext = "WSA_IO_PENDING"; break;
    case WSAEINTR: errortext = "WSAEINTR"; break;
    case WSAEBADF: errortext = "WSAEBADF"; break;
    case WSAEACCES: errortext = "WSAEACCES"; break;
    case WSAEFAULT: errortext = "WSAEFAULT"; break;
    case WSAEINVAL: errortext = "WSAEINVAL"; break;
    case WSAEMFILE: errortext = "WSAEMFILE"; break;
    case WSAEWOULDBLOCK: errortext = "WSAEWOULDBLOCK"; break;
    case WSAEINPROGRESS: errortext = "WSAEINPROGRESS"; break;
    case WSAEALREADY: errortext = "WSAEALREADY"; break;
    case WSAENOTSOCK: errortext = "WSAENOTSOCK"; break;
    case WSAEDESTADDRREQ: errortext = "WSAEDESTADDRREQ"; break;
    case WSAEMSGSIZE: errortext = "WSAEMSGSIZE"; break;
    case WSAEPROTOTYPE: errortext = "WSAEPROTOTYPE"; break;
    case WSAENOPROTOOPT: errortext = "WSAENOPROTOOPT"; break;
    case WSAEPROTONOSUPPORT: errortext = "WSAEPROTONOSUPPORT"; break;
    case WSAESOCKTNOSUPPORT: errortext = "WSAESOCKTNOSUPPORT"; break;
    case WSAEOPNOTSUPP: errortext = "WSAEOPNOTSUPP"; break;
    case WSAEPFNOSUPPORT: errortext = "WSAEPFNOSUPPORT"; break;
    case WSAEAFNOSUPPORT: errortext = "WSAEAFNOSUPPORT"; break;
    case WSAEADDRINUSE: errortext = "WSAEADDRINUSE"; break;
    case WSAEADDRNOTAVAIL: errortext = "WSAEADDRNOTAVAIL"; break;
    case WSAENETDOWN: errortext = "WSAENETDOWN"; break;
    case WSAENETUNREACH: errortext = "WSAENETUNREACH"; break;
    case WSAENETRESET: errortext = "WSAENETRESET"; break;
    case WSAECONNABORTED: errortext = "WSAECONNABORTED"; break;
    case WSAECONNRESET: errortext = "WSAECONNRESET"; break;
    case WSAENOBUFS: errortext = "WSAENOBUFS"; break;
    case WSAENOTCONN: errortext = "WSAENOTCONN"; break;
    case WSAESHUTDOWN: errortext = "WSAESHUTDOWN"; break;
    case WSAETOOMANYREFS: errortext = "WSAETOOMANYREFS"; break;
    case WSAETIMEDOUT: errortext = "WSAETIMEDOUT"; break;
    case WSAECONNREFUSED: errortext = "WSAECONNREFUSED"; break;
    case WSAELOOP: errortext = "WSAELOOP"; break;
    case WSAENAMETOOLONG: errortext = "WSAENAMETOOLONG"; break;
    case WSAEHOSTDOWN: errortext = "WSAEHOSTDOWN"; break;
    case WSAEHOSTUNREACH: errortext = "WSAEHOSTUNREACH"; break;
    case WSAENOTEMPTY: errortext = "WSAENOTEMPTY"; break;
    case WSAEPROCLIM: errortext = "WSAEPROCLIM"; break;
    case WSAEUSERS: errortext = "WSAEUSERS"; break;
    case WSAEDQUOT: errortext = "WSAEDQUOT"; break;
    case WSAESTALE: errortext = "WSAESTALE"; break;
    case WSAEREMOTE: errortext = "WSAEREMOTE"; break;
    case WSASYSNOTREADY: errortext = "WSASYSNOTREADY"; break;
    case WSAVERNOTSUPPORTED: errortext = "WSAVERNOTSUPPORTED"; break;
    case WSANOTINITIALISED: errortext = "WSANOTINITIALISED"; break;
    case WSAEDISCON: errortext = "WSAEDISCON"; break;
    case WSAENOMORE: errortext = "WSAENOMORE"; break;
    case WSAECANCELLED: errortext = "WSAECANCELLED"; break;
    case WSAEINVALIDPROCTABLE: errortext = "WSAEINVALIDPROCTABLE"; break;
    case WSAEINVALIDPROVIDER: errortext = "WSAEINVALIDPROVIDER"; break;
    case WSAEPROVIDERFAILEDINIT: errortext = "WSAEPROVIDERFAILEDINIT"; break;
    case WSASYSCALLFAILURE: errortext = "WSASYSCALLFAILURE"; break;
    case WSASERVICE_NOT_FOUND: errortext = "WSASERVICE_NOT_FOUND"; break;
    case WSATYPE_NOT_FOUND: errortext = "WSATYPE_NOT_FOUND"; break;
    case WSA_E_NO_MORE: errortext = "WSA_E_NO_MORE"; break;
    case WSA_E_CANCELLED: errortext = "WSA_E_CANCELLED"; break;
    case WSAEREFUSED: errortext = "WSAEREFUSED"; break;
    case WSAHOST_NOT_FOUND: errortext = "WSAHOST_NOT_FOUND"; break;
    case WSATRY_AGAIN: errortext = "WSATRY_AGAIN"; break;
    case WSANO_RECOVERY: errortext = "WSANO_RECOVERY"; break;
    case WSANO_DATA: errortext = "WSANO_DATA"; break;
    case WSA_QOS_RECEIVERS: errortext = "WSA_QOS_RECEIVERS"; break;
    case WSA_QOS_SENDERS: errortext = "WSA_QOS_SENDERS"; break;
    case WSA_QOS_NO_SENDERS: errortext = "WSA_QOS_NO_SENDERS"; break;
    case WSA_QOS_NO_RECEIVERS: errortext = "WSA_QOS_NO_RECEIVERS"; break;
    case WSA_QOS_REQUEST_CONFIRMED: errortext = "WSA_QOS_REQUEST_CONFIRMED"; break;
    case WSA_QOS_ADMISSION_FAILURE: errortext = "WSA_QOS_ADMISSION_FAILURE"; break;
    case WSA_QOS_POLICY_FAILURE: errortext = "WSA_QOS_POLICY_FAILURE"; break;
    case WSA_QOS_BAD_STYLE: errortext = "WSA_QOS_BAD_STYLE"; break;
    case WSA_QOS_BAD_OBJECT: errortext = "WSA_QOS_BAD_OBJECT"; break;
    case WSA_QOS_TRAFFIC_CTRL_ERROR: errortext = "WSA_QOS_TRAFFIC_CTRL_ERROR"; break;
    case WSA_QOS_GENERIC_ERROR: errortext = "WSA_QOS_GENERIC_ERROR"; break;
    case WSA_QOS_ESERVICETYPE: errortext = "WSA_QOS_ESERVICETYPE"; break;
    case WSA_QOS_EFLOWSPEC: errortext = "WSA_QOS_EFLOWSPEC"; break;
    case WSA_QOS_EPROVSPECBUF: errortext = "WSA_QOS_EPROVSPECBUF"; break;
    case WSA_QOS_EFILTERSTYLE: errortext = "WSA_QOS_EFILTERSTYLE"; break;
    case WSA_QOS_EFILTERTYPE: errortext = "WSA_QOS_EFILTERTYPE"; break;
    case WSA_QOS_EFILTERCOUNT: errortext = "WSA_QOS_EFILTERCOUNT"; break;
    case WSA_QOS_EOBJLENGTH: errortext = "WSA_QOS_EOBJLENGTH"; break;
    case WSA_QOS_EFLOWCOUNT: errortext = "WSA_QOS_EFLOWCOUNT"; break;
    case WSA_QOS_EUNKOWNPSOBJ: errortext = "WSA_QOS_EUNKOWNPSOBJ"; break;
    case WSA_QOS_EPOLICYOBJ: errortext = "WSA_QOS_EPOLICYOBJ"; break;
    case WSA_QOS_EFLOWDESC: errortext = "WSA_QOS_EFLOWDESC"; break;
    case WSA_QOS_EPSFLOWSPEC: errortext = "WSA_QOS_EPSFLOWSPEC"; break;
    case WSA_QOS_EPSFILTERSPEC: errortext = "WSA_QOS_EPSFILTERSPEC"; break;
    case WSA_QOS_ESDMODEOBJ: errortext = "WSA_QOS_ESDMODEOBJ"; break;
    case WSA_QOS_ESHAPERATEOBJ: errortext = "WSA_QOS_ESHAPERATEOBJ"; break;
    case WSA_QOS_RESERVED_PETYPE: errortext = "WSA_QOS_RESERVED_PETYPE"; break;
    }
#endif
    return errortext;
}
}
namespace NRadEngine {
static int ErrorResult(int winsockerror)
{
    if (winsockerror == 0)
        return 0;
    CFixedStringT<128> errormessage;
    CSysOS::GetOSErrorMessage(errormessage, winsockerror);
    const char *errortext = TranslateWinsockError(winsockerror);
    CString errorstring((CMemParmsT<unsigned __int64>()));
    errorstring.SPrintF("Winsock Error %d (%s):\n\t'%s'", winsockerror, errortext, errormessage.Ascii());
    return CErrMsg::CreateAndAddError(RAD_SRC, 180, RAD_SYM("Winsock Error"), errorstring.Ascii());
}
}

namespace NRadEngine {

CSysNet::SAddress CSysTcpIp::Lookup(const char *hostname, unsigned short port)
{
    CSysNet::SAddress address(CSysNet::SAddress::eInvalid);
    sockaddr_in *sin = (sockaddr_in *)&address;
    sin->sin_family = AF_INET;
    sin->sin_addr.s_addr = inet_addr(hostname);
    sin->sin_port = htons(port);
    hostent *host = gethostbyname(hostname);
    if (host && host->h_addr_list[0])
        sin->sin_addr.s_addr = *(unsigned RAD_LONG *)host->h_addr_list[0];
    return address;
}

}
namespace NRadEngine {

int CSysTcpIp::CreateSocket(unsigned __int64 &socket)
{
    unsigned __int64 socket_ = WSASocket(AF_INET, SOCK_STREAM, IPPROTO_TCP, NULL, 0, WSA_FLAG_OVERLAPPED);
    if (socket_ == INVALID_SOCKET)
        return ErrorResult(WSAGetLastError());
    socket = socket_;
    return 0;
}
}
namespace NRadEngine {

int CSysTcpIp::CloseSocket(unsigned __int64 &socket)
{
    if (socket != INVALID_SOCKET) {
        RAD_WSA_CHECK(closesocket(socket));
        socket = INVALID_SOCKET;
    }
    return 0;
}
}
namespace NRadEngine {

int CSysTcpIp::BindSocket(unsigned __int64 socket, unsigned short &port)
{
    sockaddr_in bindaddr;
    CMemory::Fill(&bindaddr, 0, sizeof(bindaddr));
    bindaddr.sin_family = AF_INET;
    bindaddr.sin_port = htons(port);
    bindaddr.sin_addr.s_addr = INADDR_ANY;
    RAD_WSA_CHECK(bind(socket, (const sockaddr *)&bindaddr, sizeof(bindaddr)));
    int selfaddrlen = sizeof(sockaddr_in);
    sockaddr_in selfaddr;
    RAD_WSA_CHECK(getsockname(socket, (sockaddr *)&selfaddr, &selfaddrlen));
    port = ntohs(selfaddr.sin_port);
    return 0;
}
}

namespace NRadEngine {
void CSysTcpIp::SetNonBlocking(unsigned __int64 socket, unsigned int nonblocking)
{
    unsigned RAD_LONG opt = nonblocking ? 1 : 0;
    ioctlsocket(socket, FIONBIO, &opt);
}
}

namespace NRadEngine {
void CSysTcpIp::SetNoDelay(unsigned __int64 socket, unsigned int nodelay)
{
    int opt = nodelay ? 1 : 0;
    setsockopt(socket, IPPROTO_TCP, TCP_NODELAY, (const char *)&opt, sizeof(opt));
}
}
namespace NRadEngine {

int CSysTcpIp::Connect(unsigned __int64 socket, const CSysNet::SAddress &addr)
{
    int res = connect(socket, (const sockaddr *)&addr, sizeof(sockaddr_in));
    if (res == SOCKET_ERROR) {
        int err = WSAGetLastError();
        if (err != WSAEWOULDBLOCK) {
            CSuppressErrorBreakSelect suppress(1);
            return ErrorResult(err);
        }
    }
    return 0;
}
}
namespace NRadEngine {
int CSysTcpIp::WaitWritable(unsigned __int64 socket, unsigned int timeoutms, unsigned int &writable)
{
    fd_set writefds;
    FD_ZERO(&writefds);
    FD_SET(socket, &writefds);
    fd_set exceptfds;
    FD_ZERO(&exceptfds);
    FD_SET(socket, &exceptfds);
    timeval time;
    time.tv_sec = int32_(timeoutms / 1000);
    time.tv_usec = int32_((timeoutms % 1000) * 1000);
#ifdef LEQ_ANDROID
    int result = select((int)socket + 1, NULL, &writefds, &exceptfds, &time);
#else
    int result = select(0, NULL, &writefds, &exceptfds, &time);
#endif
    if (result == SOCKET_ERROR) {
        writable = 0;
        return ErrorResult(WSAGetLastError());
    }
    if (result == 0) {
        writable = 0;
        return 0;
    }
    if (FD_ISSET(socket, &writefds)) {
        writable = 1;
        return 0;
    }
    if (FD_ISSET(socket, &exceptfds)) {
        CSuppressErrorBreakSelect suppress(1);
        writable = 0;
        int err;
        int esz = sizeof(err);
        getsockopt(socket, SOL_SOCKET, SO_ERROR, (char *)&err, &esz);
        return ErrorResult(err);
    }
    writable = 0;
    return CErrMsg::CreateAndAddError(RAD_SRC, 461, RAD_SYM("RAD:CODE ERROR"), "WaitWritable: Invalid result from select");
}
}

namespace NRadEngine {
int CSysTcpIp::Send(unsigned __int64 socket, const char *data, unsigned __int64 &size, ENetConnState &connstate)
{
    unsigned __int64 sent = 0;
    while (sent < size) {
        int ret;
        unsigned RAD_LONG res = 0;
        _WSABUF wsabuf;
        wsabuf.len = (unsigned RAD_LONG)(size - sent);
        wsabuf.buf = (char *)data + sent;
        ret = WSASend(socket, &wsabuf, 1, &res, 0, NULL, NULL);
        if (ret == SOCKET_ERROR) {
            size = sent;
            int err = WSAGetLastError();
            switch (err) {
            case WSA_IO_PENDING:
            case WSAEINTR:
            case WSAEWOULDBLOCK:
            case WSAEINPROGRESS:
                connstate = eOkay;
                return 0;
            case WSAENETRESET:
                connstate = eNetReset;
                return 0;
            case WSAEHOSTUNREACH:
                connstate = eHostUnreach;
                return 0;
            case WSAECONNABORTED:
                connstate = eConnAborted;
                return 0;
            case WSAECONNRESET:
                connstate = eConnReset;
                return 0;
            case WSAETIMEDOUT:
                connstate = eTimedOut;
                return 0;
            default:
                connstate = eUnknownError;
                return ErrorResult(err);
            }
        }
        sent += res;
    }
    size = sent;
    connstate = eOkay;
    return 0;
}
}

namespace NRadEngine {
int CSysTcpIp::Receive(unsigned __int64 socket, char *data, unsigned __int64 &size, ENetConnState &connstate)
{
    unsigned RAD_LONG flags;
    int ret;
    unsigned RAD_LONG res = 0;
    flags = 0;
    _WSABUF wsabuf;
    wsabuf.len = (unsigned RAD_LONG)size;
    wsabuf.buf = data;
    ret = WSARecv(socket, &wsabuf, 1, &res, &flags, NULL, NULL);
    if (ret == SOCKET_ERROR) {
        size = 0;
        int err = WSAGetLastError();
        switch (err) {
        case WSA_IO_PENDING:
        case WSAEINTR:
        case WSAEWOULDBLOCK:
        case WSAEINPROGRESS:
            connstate = eOkay;
            break;
        case WSAENETRESET:
            connstate = eNetReset;
            break;
        case WSAECONNABORTED:
            connstate = eConnAborted;
            break;
        case WSAETIMEDOUT:
            connstate = eTimedOut;
            break;
        case WSAECONNRESET:
            connstate = eConnReset;
            break;
        default:
            connstate = eUnknownError;
            return ErrorResult(err);
        }
    } else {
        size = res;
        connstate = res ? eOkay : eClosed;
    }
    return 0;
}
}

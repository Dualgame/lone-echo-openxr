#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <wininet.h>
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
#include "animation/canimsetresource.h"
#include "runtime/cquantizerresource.h"
#include "archive/carchiveresource.h"
#include "error/cerrmsg.h"
#include "containers/cfixedstring.h"
#include "essentials/cmemory.h"
#include "os/network/csysnet.h"
#include "essentials/csymbol64.h"
#include "essentials/cmemorycontext.h"

#define RAD_SRC RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/os/network/csysnet_win_xb1.cpp"

namespace NRadEngine {

__int64 sysnetrefs;

CSysNet::SAddress::SAddress(const SXosIpv4SockAddr &rhs)
{
    CMemory::Fill(raw, 0, sizeof(raw));
    const TPort port = rhs.Port();
    const TIpv4Addr ipaddr = rhs.Ipv4Addr();
    sockaddr_in *sin = (sockaddr_in *)raw;
    sin->sin_family = AF_INET;
    sin->sin_port = port.netport;
    sin->sin_addr.s_addr = ipaddr.netipaddr;
}

CSysNet::TIpv4Addr CSysNet::SAddress::Ipv4Addr() const
{
    return *(const TIpv4Addr *)&((const sockaddr_in *)raw)->sin_addr;
}

CSysNet::TPort CSysNet::SAddress::Port() const
{
    return *(const TPort *)&((const sockaddr_in *)raw)->sin_port;
}

int CSysNet::Initialize()
{
    if (++sysnetrefs == 1) {
        WSADATA wsadata = {};
        int res = WSAStartup(MAKEWORD(2, 2), &wsadata);
        if (res != 0) {
            sysnetrefs = 0;
            return CErrMsg::CreateAndAddError(RAD_SRC, 110, RAD_SYM("RAD:CODE ERROR"), "Failed to start windows sockets: Error code %d", res);
        }
    }
    return 0;
}

void CSysNet::Shutdown()
{
    if (--sysnetrefs == 0 && WSACleanup() != 0)
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Failed to cleanup windows sockets: Error code %d", WSAGetLastError()); } while (0);
}

unsigned int CSysNet::HasInternet()
{
    DWORD details;
    return InternetGetConnectedState(&details, 0);
}

unsigned __int64 CSysNet::OpenSocket(unsigned __int64 sendbufsize)
{
    const unsigned __int64 s = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (s == INVALID_SOCKET)
        return INVALID_SOCKET;
    if (sendbufsize != 0 && sendbufsize != (unsigned __int64)-1) {
        int bsize = (int)sendbufsize;
        setsockopt(s, SOL_SOCKET, SO_SNDBUF, (const char *)&bsize, sizeof(bsize));
    }
    return s;
}

unsigned int CSysNet::BindSocket(unsigned __int64 socket, unsigned short &port, unsigned __int64 recvbufsize)
{
    const unsigned __int64 s = socket;
    unsigned RAD_LONG nonblocking = 1;
    ioctlsocket(s, FIONBIO, &nonblocking);
    if (recvbufsize != 0 && recvbufsize != (unsigned __int64)-1) {
        int bsize = (int)recvbufsize;
        setsockopt(socket, SOL_SOCKET, SO_RCVBUF, (const char *)&bsize, sizeof(bsize));
    }
    addrinfo hints = { AI_PASSIVE | AI_NUMERICHOST };
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_DGRAM;
    hints.ai_protocol = IPPROTO_UDP;
    addrinfo *addr = nullptr;
    unsigned int bound = 0;
    if (getaddrinfo(nullptr, MakeTStrPrintF<512>("%hu", port), &hints, &addr) != 0)
        return 0;
    for (addrinfo *p = addr; p; p = p->ai_next) {
        if (p->ai_family == AF_INET) {
            bound = bind(socket, p->ai_addr, (int)p->ai_addrlen) != SOCKET_ERROR;
            break;
        }
    }
    freeaddrinfo(addr);
    if (!bound)
        return 0;
    sockaddr_in selfaddr;
    int selfaddrlen = sizeof(selfaddr);
    if (getsockname(socket, (sockaddr *)&selfaddr, &selfaddrlen) != 0)
        return 0;
    port = ntohs(selfaddr.sin_port);
    return 1;
}

void CSysNet::CloseSocket(unsigned __int64 socket)
{
    closesocket(socket);
}

unsigned int CSysNet::ValidAddress(const SAddress &saddr)
{
    return ((const sockaddr *)saddr.raw)->sa_family == AF_INET;
}

}
namespace NRadEngine {
CSysNet::SAddress CSysNet::Lookup(const char *name, unsigned short port)
{
    sockaddr_storage result = {};
    addrinfo hints = {};
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_DGRAM;
    hints.ai_protocol = IPPROTO_UDP;
    addrinfo *addr = nullptr;
    if (getaddrinfo(name, MakeTStrPrintF<512>("%hu", port), &hints, &addr) != 0)
        return SAddress(SAddress::eInvalid);
    for (addrinfo *p = addr; p; p = p->ai_next) {
        if (p->ai_family == AF_INET) {
            CMemory::Copy(&result, p->ai_addr, p->ai_addrlen);
            break;
        }
    }
    freeaddrinfo(addr);
    return *(const SAddress *)&result;
}
}

namespace NRadEngine {

CSysNet::SAddress CSysNet::LocalHost(unsigned short port)
{
    return Lookup("", port);
}

CFixedStringT<16> CSysNet::GetIpv4String(const SAddress &saddr)
{
    return CFixedStringT<16>(inet_ntoa(((const sockaddr_in *)saddr.raw)->sin_addr));
}

CFixedStringT<16> CSysNet::GetIpv4String(TIpv4Addr ipaddr)
{
    return CFixedStringT<16>(inet_ntoa(*(const in_addr *)&ipaddr.netipaddr));
}

}

namespace NRadEngine {
void CSysNet::HostNamePort(const SAddress &saddr, char *str, unsigned __int64 strlen, unsigned int numeric)
{
    CFixedStringT<32> port(MakeTStrPrintF<512>("%d", (unsigned short)saddr.Port()));
    sockaddr inaddr = *(const sockaddr *)saddr.raw;
    CFixedStringT<1025> hostname;
    getnameinfo(&inaddr, sizeof(inaddr), hostname.data, 1025, nullptr, 0, numeric ? NI_NUMERICHOST : 0);
    CSysString::SNPrintF(str, strlen, "[%s:%s]", hostname.SubString(0, strlen - port.Length() - 4).Ascii(), port.Ascii());
}
}

namespace NRadEngine {
int CSysNet::SendTo(unsigned __int64 socket, const SAddress &saddr, const void *data, unsigned __int64 &size, ENetConnState &connstate)
{
    int res = sendto(socket, (const char *)data, (int)size, 0, (const sockaddr *)saddr.raw, sizeof(SAddress));
    if (res == SOCKET_ERROR) {
        size = 0;
        int err = WSAGetLastError();
        switch (err) {
        case WSAEINTR:
        case WSAEWOULDBLOCK:
        case WSAEINPROGRESS:
            connstate = eOkay;
            break;
        case WSAENOBUFS:
            connstate = eBufferFull;
            break;
        case WSAENETRESET:
            connstate = eNetReset;
            break;
        case WSAEHOSTUNREACH:
            connstate = eHostUnreach;
            break;
        case WSAECONNRESET:
            connstate = eConnReset;
            break;
        case WSAEACCES:
        case WSAEADDRNOTAVAIL:
            connstate = eBadAddress;
            break;
        case WSAENETUNREACH:
            connstate = eNetUnreach;
            break;
        case WSAETIMEDOUT:
            connstate = eTimedOut;
            break;
        default: {
            if (err == WSAECONNABORTED)
                do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "'Connection Aborted' unexpected for connectionless UDP"); } while (0);
            connstate = eUnknownError;
#ifdef LEQ_ANDROID
            const char *strbuffer = strerror(err);
#else
            wchar_t buffer[1024] = {};
            FormatMessageW(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, nullptr, err, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), buffer, 1024, nullptr);
            char strbuffer[1024] = {};
            CSysString::FromWideChar(strbuffer, buffer, 1024);
#endif
            return CErrMsg::CreateAndAddError(RAD_SRC, 397, RAD_SYM("Winsock Error"), MakeTStrPrintF<512>("Winsock Error 0x%08X:\n\t'%s'", err, strbuffer));
        }
        }
        return 0;
    }
    size = res;
    connstate = eOkay;
    return 0;
}
}

namespace NRadEngine {
int CSysNet::ReceiveFrom(unsigned __int64 socket, SAddress &saddr, char *data, unsigned __int64 &size, ENetConnState &connstate)
{
    saddr = SAddress(SAddress::eInvalid);
    int len = sizeof(SAddress);
    int res = recvfrom(socket, data, (int)size, 0, (sockaddr *)&saddr, &len);
    if (res == SOCKET_ERROR) {
        size = 0;
        int err = WSAGetLastError();
        switch (err) {
        case WSAEINTR:
        case WSAEWOULDBLOCK:
        case WSAEINPROGRESS:
            connstate = eOkay;
            break;
        case WSAENETRESET:
            connstate = eNetReset;
            break;
        case WSAETIMEDOUT:
            connstate = eTimedOut;
            break;
        case WSAECONNRESET:
            connstate = eConnReset;
            break;
        default: {
            connstate = eUnknownError;
#ifdef LEQ_ANDROID
            const char *strbuffer = strerror(err);
#else
            wchar_t buffer[1024] = {};
            FormatMessageW(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, nullptr, err, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), buffer, 1024, nullptr);
            char strbuffer[1024] = {};
            CSysString::FromWideChar(strbuffer, buffer, 1024);
#endif
            return CErrMsg::CreateAndAddError(RAD_SRC, 444, RAD_SYM("Winsock Error"), MakeTStrPrintF<512>("Winsock Error 0x%08X:\n\t'%s'", err, strbuffer));
        }
        }
    } else {
        size = res;
        connstate = res == 0 ? eClosed : eOkay;
    }
    return 0;
}
}

namespace NRadEngine {
unsigned short CSysNet::HToNS(unsigned short hsts)
{
    return htons(hsts);
}
}

namespace NRadEngine {
unsigned short CSysNet::NToHS(unsigned short nets)
{
    return ntohs(nets);
}
}

namespace NRadEngine {
unsigned int CSysNet::Ipv4(const char *addr)
{
    unsigned int ip;
    return inet_pton(AF_INET, addr, &ip) == 1 ? ip : 0;
}
}

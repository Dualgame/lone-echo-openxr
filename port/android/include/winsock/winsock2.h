// The Winsock names that csysnet and csystcpip use, over BSD sockets.
#pragma once
#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <netdb.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <unistd.h>
#define INVALID_SOCKET ((unsigned long long)-1)
#define SOCKET_ERROR (-1)
#define WSAEINTR EINTR
#define WSAEACCES EACCES
#define WSAEWOULDBLOCK EAGAIN
#define WSAEINPROGRESS EINPROGRESS
#define WSAENETUNREACH ENETUNREACH
#define WSAENETRESET ENETRESET
#define WSAECONNABORTED ECONNABORTED
#define WSAECONNRESET ECONNRESET
#define WSAENOBUFS ENOBUFS
#define WSAETIMEDOUT ETIMEDOUT
#define WSAEHOSTUNREACH EHOSTUNREACH
#define WSAEADDRNOTAVAIL EADDRNOTAVAIL
#define WSA_IO_PENDING 997
#define WSA_FLAG_OVERLAPPED 1
#define MAKEWORD(a, b) 0x202
struct WSADATA { int unused; };
struct _WSABUF { unsigned int len; char *buf; };
inline int WSAStartup(int, WSADATA *) { return 0; }
inline int WSACleanup() { return 0; }
inline int WSAGetLastError() { return errno; }
inline int closesocket(unsigned long long s) { return close((int)s); }
inline int ioctlsocket(unsigned long long s, unsigned long request, unsigned int *value) { return ioctl((int)s, request, value); }
inline unsigned long long WSASocket(int family, int type, int protocol, void *, int, int) { return (unsigned long long)(long long)socket(family, type | SOCK_CLOEXEC, protocol); }
inline int getsockname(unsigned long long s, sockaddr *address, int *length) { return getsockname((int)s, address, (socklen_t *)length); }
inline int getsockopt(unsigned long long s, int level, int name, void *value, int *length) { return getsockopt((int)s, level, name, value, (socklen_t *)length); }
inline int recvfrom(unsigned long long s, void *data, int size, int flags, sockaddr *address, int *length) { return (int)recvfrom((int)s, data, (size_t)size, flags, address, (socklen_t *)length); }
inline int WSASend(unsigned long long s, _WSABUF *buf, int, unsigned int *sent, int, void *, void *) {
    const ssize_t n = send((int)s, buf->buf, buf->len, MSG_NOSIGNAL);
    *sent = n < 0 ? 0 : (unsigned int)n;
    return n < 0 ? SOCKET_ERROR : 0;
}
inline int WSARecv(unsigned long long s, _WSABUF *buf, int, unsigned int *received, unsigned int *, void *, void *) {
    const ssize_t n = recv((int)s, buf->buf, buf->len, 0);
    *received = n < 0 ? 0 : (unsigned int)n;
    return n < 0 ? SOCKET_ERROR : 0;
}
inline unsigned int InternetGetConnectedState(unsigned int *, int) { return 0; }  // offline: nothing in the game may wait for a server

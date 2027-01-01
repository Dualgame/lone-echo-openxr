#include "network/cwebsocketcodec.h"
#include "containers/cfixedarray.h"
#include "containers/ctemparray.h"
#include "crypt/crypt.h"
#include "error/cerrmsg.h"
#include "error/errormacros.h"
#include "essentials/utils.h"
#include "numerics/cmath.h"
#include "os/csysstring.h"

#define WEBSOCKET_SRC RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/network/cwebsocketcodec.cpp"
#define WEBSOCKET_ERROR(line, ...) CErrMsg::CreateAndAddError(WEBSOCKET_SRC, line, kWebSocketError, __VA_ARGS__)

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
static const CSymbol64 kWebSocketError = RAD_SYM("WebSocket Error");
const CSymbol64 CWebSocketCodec::kWebSocketHealthCheck = RAD_SYM("WebSocket HealthCheck");
}

namespace NRadEngine {
static const char *kMagicUuid = "258EAFA5-E914-47DA-95CA-C5AB0DC85B11";
}

namespace NRadEngine {
#ifndef LEQ_ANDROID  // the port has no such copy in ctcpbroadcaster.obj
inline
#endif
unsigned short CUriContainer::Port() const { return HasPort() ? port : SUriScheme::kPortDefaults[scheme]; }
}

namespace NRadEngine {
int CWebSocketCodec::ComputeServerAccept(CFixedStringT<29> &accept)
{
    CFixedStringT<61> acceptraw;
    NRadCrypt::Base64Encode(acceptraw.Ascii(), 25, nonce.Get(), nonce.Size(), NRadCrypt::kBase64Default, '=');
    CSysString::Copy(acceptraw.Ascii() + 24, kMagicUuid, sizeof(acceptraw) - 24);

    CFixedArray<unsigned char, 20> accepthash;
    RAD_RETURN_ON_ERROR(NRadCrypt::HashSha1(acceptraw.Ascii(), acceptraw.Length(), accepthash.GetString(), accepthash.Size()));
    NRadCrypt::Base64Encode(accept.Ascii(), accept.Size(), accepthash.Get(), accepthash.Size(), NRadCrypt::kBase64Default, '=');
    return 0;
}
}

namespace NRadEngine {
int CWebSocketCodec::SendHandshakeRequest()
{
    RAD_ASSERT(connectionmode == eClient);
    CString resourcename;
    resourcename.SPrintF("%s%s%s%s", uri.HasPath() ? "" : "/", uri.Path().Ascii(), uri.HasQuery() ? "?" : "", uri.Query().Ascii());

    RAD_RETURN_ON_ERROR(NRadCrypt::Random(nonce.GetString(), nonce.Size()));
    CFixedStringT<33> noncebase64;
    NRadCrypt::Base64Encode(noncebase64.Ascii(), noncebase64.Size(), nonce.GetString(), nonce.Size(), NRadCrypt::kBase64Default, '=');

    CString request;
    request.SPrintF("GET %s HTTP/1.1\r\nHost: %s%s\r\nUpgrade: websocket\r\nConnection: Upgrade\r\nSec-WebSocket-Key: %s\r\nSec-WebSocket-Version: 13\r\n\r\n",
        resourcename.Ascii(), uri.Host().Ascii(), uri.HasPort() ? MakeTStrPrintF<512>(":%hu", uri.Port()).Ascii() : "", noncebase64.Ascii());
    RAD_RETURN_ON_ERROR(sendfn({request.Ascii(), request.Length()}));
    return 0;
}
}

namespace NRadEngine {
int CWebSocketCodec::SendHandshakeResponse()
{
    RAD_ASSERT(connectionmode == eServer);
    const CString *useragent = headerfields.Resolve(RAD_SYM("User-Agent"));
    if (useragent && useragent->Equal("ELB-HealthChecker/2.0", 1)) {
        CString response("HTTP/1.1 200 OK\r\n\r\n", 0, CMemParmsT<unsigned __int64>());
        RAD_RETURN_ON_ERROR(sendfn({response.Ascii(), response.Length()}));
        CSuppressErrorBreakSelect suppress_(1);
        return CErrMsg::CreateAndAddError(WEBSOCKET_SRC, 119, kWebSocketHealthCheck, "closing health check connection");
    }

    CFixedStringT<29> acceptstr;
    RAD_RETURN_ON_ERROR(ComputeServerAccept(acceptstr));
    CString response;
    response.SPrintF("HTTP/1.1 101 Switching Protocols\r\nUpgrade: websocket\r\nConnection: Upgrade\r\nSec-WebSocket-Accept: %s\r\n\r\n", acceptstr.Ascii());
    RAD_RETURN_ON_ERROR(sendfn({response.Ascii(), response.Length()}));
    return 0;
}
}

namespace NRadEngine {
int CWebSocketCodec::ValidateHandshakeRequest()
{
    RAD_ASSERT(connectionmode == eServer);
    const CString *useragent = headerfields.Resolve(RAD_SYM("User-Agent"));
    if (useragent && useragent->Equal("ELB-HealthChecker/2.0", 1))
        return 0;
    const CString *hostvalue = headerfields.Resolve(RAD_SYM("Host"));
    if (!hostvalue)
        return WEBSOCKET_ERROR(161, "handshake request missing host field");
    const CString *upgrade = headerfields.Resolve(RAD_SYM("Upgrade"));
    if (!upgrade || !upgrade->Equal("websocket", 0))
        return WEBSOCKET_ERROR(175, "handshake request missing or invalid upgrade field");
    const CString *connection = headerfields.Resolve(RAD_SYM("Connection"));
    if (!connection || !connection->Equal("upgrade", 0))
        return WEBSOCKET_ERROR(180, "handshake request missing or invalid connection field");
    const CString *version = headerfields.Resolve(RAD_SYM("Sec-WebSocket-Version"));
    if (!version || !version->Equal("13", 0))
        return WEBSOCKET_ERROR(185, "handshake request missing or invalid version field");
    const CString *key = headerfields.Resolve(RAD_SYM("Sec-Websocket-Key"));
    if (!key || key->Length() != 24)
        return WEBSOCKET_ERROR(190, "handshake request missing or invalid key field");

    char decodebuf[18];
    unsigned __int64 decodesize = sizeof(decodebuf);
    RAD_RETURN_ON_ERROR(NRadCrypt::Base64Decode(decodebuf, decodesize, key->Ascii(), key->Length(), NRadCrypt::kBase64Default, '='));
    if (decodesize != nonce.Used())
        return WEBSOCKET_ERROR(197, "handshake request key decode failed");
    CMemory::Copy(nonce.Get(), decodebuf, nonce.Used());
    return 0;
}
}

namespace NRadEngine {
int CWebSocketCodec::ValidateHandshakeResponse()
{
    RAD_ASSERT(connectionmode == eClient);
    const CString *upgrade = headerfields.Resolve(RAD_SYM("Upgrade"));
    if (!upgrade || !upgrade->Equal("websocket", 0))
        return WEBSOCKET_ERROR(215, "handshake response missing or invalid upgrade field");
    const CString *connection = headerfields.Resolve(RAD_SYM("Connection"));
    if (!connection || !connection->Equal("upgrade", 0))
        return WEBSOCKET_ERROR(220, "handshake response missing or invalid connection field");

    CFixedStringT<29> acceptstr;
    RAD_RETURN_ON_ERROR(ComputeServerAccept(acceptstr));
    const CString *accept = headerfields.Resolve(RAD_SYM("Sec-Websocket-Accept"));
    if (!accept || accept->Length() != acceptstr.Length())
        return WEBSOCKET_ERROR(228, "handshake response missing accept field");
    if (!accept->Equal(acceptstr.Ascii(), 1))
        return WEBSOCKET_ERROR(231, "handshake response has invalid accept field");
    return 0;
}
}

namespace NRadEngine {
int CWebSocketCodec::HandshakeStartClientCB(char *data, unsigned __int64 &size)
{
    RAD_ASSERT(data == 0);
    RAD_ASSERT(size == 0);
    RAD_ASSERT(connectionstate == eWaiting);
    connectionstate = eNegotiating;
    RAD_RETURN_ON_ERROR(SendHandshakeRequest());
    messagedefragmenter.QueueReceive({this, &CWebSocketCodec::HandshakeResponseCB}, (unsigned __int64)-1);
    return 0;
}
}

namespace NRadEngine {
int CWebSocketCodec::HandshakeResponseCB(char *data, unsigned __int64 &size)
{
    RAD_ASSERT(size > 0);
    const char *str = data;
    const unsigned __int64 endl = CSysString::IndexOf(data, "\r\n", 1, 0);
    if (endl >= size) {
        if (size == messagedefragmenter.Capacity())
            return WEBSOCKET_ERROR(330, "handshake response header field overflow");
        size = 0;
        return 0;
    }
    size = endl + 2;
    if (endl == 0)
        return WEBSOCKET_ERROR(338, "response header was empty");
    if (!CSysString::Equal(str, "HTTP/1.1 ", 1, 9))
        return WEBSOCKET_ERROR(342, "handshake response contained invalid version");
    if (!CSysString::Equal(str + 9, "101", 1, 3))
        return WEBSOCKET_ERROR(348, "handshake response with status %.*s", (int)(endl - 9), str + 9);
    messagedefragmenter.QueueReceive({this, &CWebSocketCodec::HandshakeHeaderFieldCB}, (unsigned __int64)-1);
    return 0;
}
}

namespace NRadEngine {
int CWebSocketCodec::HandshakeHeaderFieldCB(char *data, unsigned __int64 &size)
{
    RAD_ASSERT(size > 0);
    const char *str = data;
    unsigned __int64 endl = CSysString::IndexOf(data, "\r\n", 1, 0);
    const unsigned int complete = endl != (unsigned __int64)-1;
    if (endl == (unsigned __int64)-1) {
        endl = size;
    } else {
        RAD_ASSERT(endl + 2 <= size);
        size = endl + 2;
    }

    if (endl == 0) {
        switch (connectionmode) {
        case eServer:
            RAD_RETURN_ON_ERROR(ValidateHandshakeRequest());
            RAD_RETURN_ON_ERROR(SendHandshakeResponse());
            break;
        case eClient:
            RAD_RETURN_ON_ERROR(ValidateHandshakeResponse());
            break;
        }
        connectionstate = eReady;
        messagedefragmenter.QueueReceive({this, &CWebSocketCodec::InitialHeaderCB}, 2);
        RAD_RETURN_ON_ERROR(recvfn(CArrayView<unsigned char, 0>()));
        return 0;
    }

    if (partialheaderkey == kEmptySymbol) {
        const unsigned __int64 sepidx = CSysString::IndexOf(str, endl, ':', 1, 0);
        if (sepidx >= endl) {
            if (size >= 0x800)
                return WEBSOCKET_ERROR(410, "handshake header field name overflow");
            size = 0;
            return 0;
        }
        partialheaderkey = CSymbol64(CSymbol64::CalculateSymbolValue(str, -1, 1, sepidx, 0));
        if (headerfields.Exists(partialheaderkey))
            return WEBSOCKET_ERROR(422, "handshake request contained duplicate header field %s", partialheaderkey.String());
        const unsigned __int64 validx = sepidx + 1;
        RAD_ASSERT(validx <= endl);
        data += validx;
        endl -= validx;
    }

    CString &valuestr = headerfields.FindOrCreate(partialheaderkey);
    if (valuestr.Length() == 0) {
        while (data[0] == ' ') {
            ++data;
            --endl;
        }
    }
    if (valuestr.Length() + endl > 0x4000)
        return WEBSOCKET_ERROR(443, "handshake header field value overflow");
    valuestr.Append(data, endl);
    if (complete)
        partialheaderkey = kEmptySymbol;
    return 0;
}
}

namespace NRadEngine {
int CWebSocketCodec::SendFrame(const char *data, unsigned __int64 size, EOpcode opcode)
{
    if (size > 0x7fffffffffffffff)
        return WEBSOCKET_ERROR(460, "websocket send overflow with length %llu", size);
    unsigned int maskingkey = 0;
    if (connectionmode == eClient)
        RAD_RETURN_ON_ERROR(NRadCrypt::Random(&maskingkey, sizeof(maskingkey)));

    unsigned __int64 headersize = 2;
    if (connectionmode == eClient)
        headersize += 4;
    unsigned char payloadlen;
    if (size > 0xffff) {
        headersize += 8;
        payloadlen = 127;
    } else if (size > 125) {
        headersize += 2;
        payloadlen = 126;
    } else {
        payloadlen = (unsigned char)size;
    }

    CTempArray<unsigned char, 0> sendbuf(headersize + size);
    unsigned char *writeptr = sendbuf.Get();
    *writeptr = 0;
    *writeptr |= 0x80;
    *writeptr |= opcode & 0xf;
    ++writeptr;
    *writeptr = 0;
    if (connectionmode == eClient)
        *writeptr |= 0x80;
    *writeptr |= payloadlen & 0x7f;
    ++writeptr;
    if (size > 0xffff) {
        *(unsigned __int64 *)writeptr = BFlip_U(size);
        writeptr += sizeof(unsigned __int64);
    } else if (size > 125) {
        *(unsigned short *)writeptr = BFlip_U((unsigned short)size);
        writeptr += sizeof(unsigned short);
    }
    if (connectionmode == eClient) {
        *(unsigned int *)writeptr = maskingkey;
        writeptr += sizeof(maskingkey);
    }
    if (connectionmode == eServer) {
        if (data)
            CMemory::Copy(writeptr, data, size);
    } else {
        for (unsigned __int64 i = 0; i < size; ++i)
            writeptr[i] = data[i] ^ ((const unsigned char *)&maskingkey)[i % 4];
    }
    RAD_RETURN_ON_ERROR(sendfn(sendbuf));
    return 0;
}
}

namespace NRadEngine {
int CWebSocketCodec::InitialHeaderCB(char *data, unsigned __int64 &size)
{
    const unsigned int lastrecvfin = recvfin;
    recvfin = (data[0] & 0x80) >> 7;
    recvopcode = (EOpcode)(data[0] & 0xf);
    recvmask = (data[1] & 0x80) >> 7;
    recvpayloadlen = data[1] & 0x7f;
    if (lastrecvfin && recvopcode == eContinuation)
        return WEBSOCKET_ERROR(550, "received websocket header with continuation after a frame with fin");
    if (recvopcode >= eClose && recvpayloadlen > 125)
        return WEBSOCKET_ERROR(554, "received websocket header with control opcode and extended length");
    if (recvmask && connectionmode != eServer)
        return WEBSOCKET_ERROR(558, "received websocket header with masking while in client mode");

    messagelength = recvpayloadlen;
    unsigned __int64 extheaderreq = 0;
    if (recvpayloadlen == 127)
        extheaderreq += sizeof(unsigned __int64);
    else if (recvpayloadlen == 126)
        extheaderreq += sizeof(unsigned short);
    if (recvmask)
        extheaderreq += sizeof(recvmaskingkey);
    messagedefragmenter.QueueReceive({this, &CWebSocketCodec::ExtendedHeaderCB}, extheaderreq);
    return 0;
}
}

namespace NRadEngine {
int CWebSocketCodec::ExtendedHeaderCB(char *data, unsigned __int64 &size)
{
    if (recvpayloadlen == 127) {
        messagelength = BFlip_U(*(const unsigned __int64 *)data);
        data += sizeof(unsigned __int64);
    } else if (recvpayloadlen == 126) {
        messagelength = BFlip_U(*(const unsigned short *)data);
        data += sizeof(unsigned short);
    }
    if (recvmask) {
        recvmaskoffs = 0;
        recvmaskingkey = *(const unsigned int *)data;
        data += sizeof(recvmaskingkey);
    }
    messagedefragmenter.QueueReceive({this, &CWebSocketCodec::MessageBodyCB}, (recvopcode & 8) ? recvpayloadlen : (unsigned __int64)-1);
    return 0;
}
}

namespace NRadEngine {
int CWebSocketCodec::MessageBodyCB(char *data, unsigned __int64 &size)
{
    RAD_ASSERT(size == messagelength || !(recvopcode & 8));
    size = CMath::Min<unsigned __int64>(messagelength, size);
    if (recvmask) {
        for (unsigned __int64 i = 0; i < size; ++i)
            data[i] ^= ((const unsigned char *)&recvmaskingkey)[(recvmaskoffs + i) % 4];
        recvmaskoffs = (unsigned char)((recvmaskoffs + size) % 4);
    }

    if (recvopcode < eClose) {
        RAD_RETURN_ON_ERROR(recvfn(CArrayView<unsigned char, 0>(data, size)));
    } else {
        switch (recvopcode) {
        case eClose:
            RAD_RETURN_ON_ERROR(SendFrame(data, size, eClose));
            return WEBSOCKET_ERROR(631, "websocket received close");
        case ePing:
            RAD_RETURN_ON_ERROR(SendFrame(data, size, ePong));
            if (HandshakeComplete())
                RAD_RETURN_ON_ERROR(recvfn(CArrayView<unsigned char, 0>()));
            break;
        case ePong:
            if (HandshakeComplete())
                RAD_RETURN_ON_ERROR(recvfn(CArrayView<unsigned char, 0>()));
            break;
        default:
            return WEBSOCKET_ERROR(645, "websocket received unknown message");
        }
    }

    messagelength -= size;
    if (messagelength > 0)
        messagedefragmenter.QueueReceive({this, &CWebSocketCodec::MessageBodyCB}, (unsigned __int64)-1);
    else
        messagedefragmenter.QueueReceive({this, &CWebSocketCodec::InitialHeaderCB}, 2);
    return 0;
}
}

namespace NRadEngine {
CWebSocketCodec::CWebSocketCodec(const CDelegate<int, const CArrayView<unsigned char const, 0> &> &send, const CDelegate<int, const CArrayView<unsigned char, 0> &> &recv)
    : connectionstate(eNotInitialized)
    , connectionmode(eServer)
    , nonce()
    , headerfields(CMemParmsT<unsigned __int64>(0, 0x100, &CMemoryContext::Current()))
    , partialheaderkey(kEmptySymbol)
    , recvfin(1)
    , recvmask(0)
    , recvpayloadlen(0)
    , recvopcode(eContinuation)
    , recvmaskoffs(0)
    , recvmaskingkey(0)
    , messagelength(0)
    , sendfn(send)
    , recvfn(recv)
{
}
}

namespace NRadEngine {
int CWebSocketCodec::InitializeClient(const CUriContainer &uri)
{
    RAD_ASSERT(uri.HasHost());
    if (connectionstate != eNotInitialized)
        return WEBSOCKET_ERROR(694, "codec already initialized");
    this->uri = uri;
    RAD_RETURN_ON_ERROR(messagedefragmenter.Initialize(0x800, CMemoryContext::CurrentPtr()));
    connectionstate = eWaiting;
    connectionmode = eClient;
    messagedefragmenter.QueueReceive({this, &CWebSocketCodec::HandshakeStartClientCB}, 0);
    return 0;
}
}

namespace NRadEngine {
int CWebSocketCodec::StartClientHandshake()
{
    if (connectionstate == eNotInitialized)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/network/cwebsocketcodec.cpp", 746, RAD_SYM("RAD:CODE ERROR"), "codec not initialized");
    if (connectionstate != eWaiting)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/network/cwebsocketcodec.cpp", 748, kWebSocketError, "codec already started");
    return messagedefragmenter.DefragmentExternal(CArrayView<unsigned char, 0>(static_cast<unsigned char *>(0), 0));
}
}

namespace NRadEngine {
int CWebSocketCodec::Send(const CArrayView<unsigned char const, 0> &appdata) {
    if (connectionstate == eNotInitialized) return sendfn(appdata);
    if (connectionstate == eWaiting) return CErrMsg::CreateAndAddError(WEBSOCKET_SRC, 765, RAD_SYM("RAD:CODE ERROR"), "codec not started");
    if (connectionstate == eNegotiating) return WEBSOCKET_ERROR(767, "codec handshake not complete");
    if (appdata.Size()) RAD_RETURN_ON_ERROR(SendFrame((const char *)appdata.Get(), appdata.Size(), eBinary));
    return 0;
}
int CWebSocketCodec::Ping() { return SendFrame(nullptr, 0, ePing); }
}

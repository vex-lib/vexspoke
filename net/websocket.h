#ifndef NET_WEBSOCKET_H
#define NET_WEBSOCKET_H

#include "vex.h"
#include "net/tls.h"

/**
 * net/websocket.h, RFC 6455 WebSocket client over BSD sockets
 *
 * One client connection, one frame codec. This module owns the PROTOCOL and its
 * socket adapter: the handshake (Upgrade / Sec-WebSocket-Key / accept hash), the
 * frame codec with client masking, the ping/pong/close control path and
 * continuation-frame reassembly. Like net/http.c it allocates nothing on the
 * caller's behalf beyond the one reassembly buffer this class owns, and it owns
 * no threads: every wait is bounded by the caller's budget, and a timeout
 * mid-frame fails the connection rather than blocking. `ws://` runs on a plain
 * BSD socket; `wss://` runs over the net/tls.h seam when a backend answers and is
 * refused at the URL when none does (net/tls_curl.c is still a stub, so the
 * non-Apple platforms have no transport security yet). A TLS connection has no
 * descriptor to poll, so the client asks the transport for readiness instead and
 * pushes the caller's budget into it, which is what keeps a read from outliving
 * the poll that asked for it.
 *
 * R3 does not include this header. api-haven's WsSource is a duck-typed
 * fn-table shape; a host that can see both binds this client to it.
 */

/** Bounded handshake response we will read before failing the connection. */
#define WS_HANDSHAKE_MAX_BYTES 8192u
/** Receive chunk: header Bytes and payload chunks are read through this. */
#define WS_RX_BYTES_DEFAULT 4096u
/** Default cap on one reassembled message (named default, caller-overridable). */
#define WS_MESSAGE_BYTES_DEFAULT (16u * 1024u * 1024u)
/** RFC 6455: a control frame's payload is at most 125 Bytes. */
#define WS_CONTROL_MAX_BYTES 125u
/** …so a close reason is at most 123 Bytes (2 Bytes go to the close code). */
#define WS_CLOSE_REASON_BYTES 123u
/** Bounded host/path/error/reason text. */
#define WS_HOST_BYTES 256u
#define WS_PATH_BYTES 2048u
#define WS_TEXT_BYTES 128u

/** The RFC 6455 handshake GUID appended to the client key before hashing. */
#define WS_HANDSHAKE_GUID "258EAFA5-E914-47DA-95CA-C5AB0DC85B11"

/**
 * WEBSOCKET_CLOSED  - never opened, or the close handshake completed
 * WEBSOCKET_OPEN    - handshake accepted and no close seen
 * WEBSOCKET_CLOSING - we sent close and await the peer's
 * WEBSOCKET_FAILED  - protocol/transport error; no further frames
 */
typedef enum WebSocketState {
    WEBSOCKET_CLOSED = 0,
    WEBSOCKET_OPEN = 1,
    WEBSOCKET_CLOSING = 2,
    WEBSOCKET_FAILED = 3,
} WebSocketState;

typedef enum WebSocketOpcode {
    WEBSOCKET_CONTINUATION = 0x0,
    WEBSOCKET_TEXT = 0x1,
    WEBSOCKET_BINARY = 0x2,
    WEBSOCKET_CLOSE = 0x8,
    WEBSOCKET_PING = 0x9,
    WEBSOCKET_PONG = 0xA,
} WebSocketOpcode;

/**
 * What one poll produced. A record, not a destination argument: the payload
 * borrows the client's reassembly buffer and is valid until the next poll.
 *
 * WS_MESSAGE_NONE   - budget elapsed with nothing complete
 * WS_MESSAGE_TEXT   - reassembled and validated as UTF-8
 * WS_MESSAGE_BINARY - opaque Bytes
 * WS_MESSAGE_CLOSE  - the peer closed; closeCode/closeReason are set
 * WS_MESSAGE_ERROR  - the connection failed; error says why
 */
typedef enum WebSocketMessageKind {
    WS_MESSAGE_NONE = 0,
    WS_MESSAGE_TEXT = 1,
    WS_MESSAGE_BINARY = 2,
    WS_MESSAGE_CLOSE = 3,
    WS_MESSAGE_ERROR = 4,
} WebSocketMessageKind;

/**
 * readonly u8 *payload - borrowed; null unless TEXT/BINARY
 * bool truncated    - a bounded text field in this record was cut
 * u16 closeCode     - 1005 when the peer sent no code
 */
typedef struct WebSocketMessage {
    WebSocketMessageKind kind;
    readonly u8 *payload;
    bytes length;
    bool truncated;
    u16 closeCode;
    utf8 error[WS_TEXT_BYTES];
} WebSocketMessage;

/**
 * Connection budgets. Both are caller-selected; the defaults are named above.
 *
 * u32 timeoutMs         - transport budget for one read or write burst
 * bytes maxMessageBytes - reassembly cap for one complete message
 */
typedef struct WebSocketConfig {
    u32 timeoutMs;
    bytes maxMessageBytes;
} WebSocketConfig;

/**
 * i32 fd                           - connected socket, -1 once released
 * TlsConn *tls                     - TLS session for wss://, null for ws://
 * u32 timeoutMs                    - transport budget for one read/write burst
 * bytes maxMessageBytes            - reassembly cap
 * u8 *message                      - owned reassembly buffer
 * bytes messageCap                 - allocated Bytes
 * bytes messageLength              - Bytes accumulated for the current message
 * u32 messageOpcode                - TEXT/BINARY while a fragmented message builds
 * u8 control[WS_CONTROL_MAX_BYTES] - ping/pong/close payload
 * u16 closeCode                    - finalized close code (1005 when absent)
 * utf8 closeReason[WS_TEXT_BYTES]  - bounded close reason text
 * bool closeReasonTruncated        - the reason was cut to fit
 * utf8 error[WS_TEXT_BYTES]        - bounded last-failure text
 * u64 framesIn                     - complete frames decoded
 * u64 framesOut                    - complete frames encoded and sent
 * u64 pongsSent                    - automatic pong replies
 */
typedef struct WebSocket {
    i32 fd;
    TlsConn *tls;
    WebSocketState state;
    u32 timeoutMs;
    bytes maxMessageBytes;
    u8 *message;
    bytes messageCap;
    bytes messageLength;
    u32 messageOpcode;
    u8 control[WS_CONTROL_MAX_BYTES];
    u16 closeCode;
    utf8 closeReason[WS_TEXT_BYTES];
    bool closeReasonTruncated;
    utf8 error[WS_TEXT_BYTES];
    u64 framesIn;
    u64 framesOut;
    u64 pongsSent;
} WebSocket;

/**
 * --- Constructors ---
 * The empty instance: no socket, CLOSED, no owned buffer. Inline, like
 * HttpResponse, so the caller owns the storage and nothing is allocated here.
 */
static inline WebSocket WebSocket_0() {
    return (WebSocket) { .fd = -1, .tls = nullptr, .state = WEBSOCKET_CLOSED,
                         .closeCode = 1005u, .timeoutMs = 5000u,
                         .maxMessageBytes = WS_MESSAGE_BYTES_DEFAULT };
}
#define WebSocket(...) CONSTRUCTOR_DISPATCH(WebSocket, __VA_ARGS__)

/**
 * Connect, handshake and leave the client OPEN. The URL must be ws://; a
 * wss:// or malformed URL, a refused connect, or a rejected handshake each
 * return false with a cold diagnostic and leave the client CLOSED. On a
 * reconnect the previous connection is closed first.
 */
bool WebSocket_open(WebSocket *self, string url, WebSocketConfig config);

/**
 * Send a close frame when still open, close the socket and release the owned
 * buffer. Idempotent; safe on a zeroed instance.
 */
fn WebSocket_close(WebSocket *self);

/** --- Core functions (all bounded; no thread, no unbounded wait) --- */

/**
 * Read frames for at most budgetMs, answering pings and returning the first
 * complete data message or close. Control frames are handled inline and never
 * surface as a message. Returns WS_MESSAGE_NONE when the budget elapses.
 */
WebSocketMessage WebSocket_poll(WebSocket *self, u32 budgetMs);

/**
 * Encode and send one final frame with fresh client masking. Text payloads are
 * validated as UTF-8 before they leave; an invalid text payload is refused.
 */
bool WebSocket_writeText(WebSocket *self, string text, bytes length);
bool WebSocket_writeBinary(WebSocket *self, readonly u8 *data, bytes length);
bool WebSocket_writePing(WebSocket *self, readonly u8 *payload, bytes length);
/**
 * Send a close frame and move to CLOSING. A zero code sends no close payload.
 * The reason is cut to WS_CLOSE_REASON_BYTES and the cut is observable.
 */
bool WebSocket_writeClose(WebSocket *self, u16 code, string reason);

/** --- Getters (the Symmetric Getter/Setter Completeness Law: null-safe) --- */
WebSocketState WebSocket_state(readonly WebSocket *self);
bool WebSocket_isOpen(readonly WebSocket *self);
string WebSocket_lastError(readonly WebSocket *self);
u16 WebSocket_closeCode(readonly WebSocket *self);
string WebSocket_closeReason(readonly WebSocket *self);
bytes WebSocket_maxMessageBytes(readonly WebSocket *self);
u64 WebSocket_framesIn(readonly WebSocket *self);
u64 WebSocket_framesOut(readonly WebSocket *self);
u64 WebSocket_pongsSent(readonly WebSocket *self);

/** --- String projections (the toString Law) --- */
fn WebSocket_toString(readonly WebSocket *self, utf8 *dest, bytes cap, bool *outTruncated);
fn WebSocket_toStringStruct(readonly WebSocket *self, utf8 *dest, bytes cap, bool *outTruncated);

#endif

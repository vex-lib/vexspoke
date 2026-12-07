#ifndef NET_VEX_WS_SOURCE_H
#define NET_VEX_WS_SOURCE_H

#include "vex.h"
#include "net/websocket.h"

/**
 * net/vex_ws_source.h, the socket adapter behind a host's WsSource seam.
 *
 * Vexspoke owns the network protocols AND their socket adapters, so the adapter
 * that turns a live `WebSocket` connection into the four-callback transport a
 * host expects lives here, next to the protocol it wraps. The four operations
 * below are declared with the shape a host's transport seam already uses
 * (`bool connect(any)`, `u32 poll(any, u64)`,
 * `bool send(any, readonly u8*, u32)`, `fn close(any)`), so a host
 * that can see both this header and its own seam assigns them directly:
 *
 * readonly HavenWsSource source = {
 * .connect = VexWsSource_connect, .poll = VexWsSource_poll,
 * .send = VexWsSource_send, .close = VexWsSource_close,
 * };
 *
 * No R3 header is included here and none includes this one: the compatibility is
 * structural (equal signatures), and the host that binds them is the only place
 * that can check it, which is exactly where a `_Static_assert` on the function
 * pointers belongs.
 */

/**
 * The seam offers no payload out-parameter and no error channel, so the handle
 * carries the last delivered message for the host to read after a poll.
 *
 * WebSocket socket        - the embedded RFC 6455 connection
 * utf8 url[WS_PATH_BYTES] - owned copy of the target, re-used by connect
 * WebSocketConfig config  - budgets applied to every connect
 * bool configured         - true once open() has stored a target
 * WebSocketMessage last   - the most recent delivered message record
 */
typedef struct VexWsSource {
    WebSocket socket;
    utf8 url[WS_PATH_BYTES];
    WebSocketConfig config;
    bool configured;
    WebSocketMessage last;
} VexWsSource;

/**
 * --- Constructors ---
 * The empty handle: no socket, no target. Inline, so nothing is allocated here.
 */
static inline VexWsSource VexWsSource_0() {
    return (VexWsSource) { .socket = { .fd = -1, .state = WEBSOCKET_CLOSED,
                                       .closeCode = 1005u },
                           .last = { .kind = WS_MESSAGE_NONE, .closeCode = 1005u } };
}
#define VexWsSource(...) CONSTRUCTOR_DISPATCH(VexWsSource, __VA_ARGS__)

/**
 * Store the target and connect. Returns false with a cold diagnostic when the
 * URL is unsupported or the handshake is refused, leaving the handle closed.
 */
bool VexWsSource_open(VexWsSource *self, string url, WebSocketConfig config);

/** --- The four seam operations (signatures a host's transport table binds) --- */

/**
 * Connect (or reconnect) to the target a previous open() stored, so a host may
 * retry through the table alone. False when nothing was configured or the
 * attempt fails.
 */
bool VexWsSource_connect(any handle);

/**
 * Deliver at most ONE complete message within the budget, and never discard a
 * message it did not deliver: unread Bytes stay in the socket, so a host that
 * polls slower than the peer still loses nothing. Returns 1 when a text or
 * binary message was delivered (read it with VexWsSource_last), 0 otherwise,
 * a close or a failure is reported through the record, not as a count.
 */
u32 VexWsSource_poll(any handle, u64 budgetMs);

/**
 * Send one TEXT frame. A payload that is not valid UTF-8 is refused rather than
 * silently re-typed; use VexWsSource_socket for binary, ping and close frames.
 */
bool VexWsSource_send(any handle, readonly u8 *bytes, u32 length);

/** Close the connection and release the owned buffer. Safe on a null handle. */
fn VexWsSource_close(any handle);

/**
 * --- Getters (the Symmetric Getter/Setter Completeness Law: null-safe) ---
 * The last delivered record; its payload borrows the client and stays valid
 * until the next poll or close on the same handle.
 */
readonly WebSocketMessage *VexWsSource_last(readonly VexWsSource *self);
/** The embedded client, for operations the four-callback seam cannot express. */
WebSocket *VexWsSource_socket(VexWsSource *self);
string VexWsSource_url(readonly VexWsSource *self);
bool VexWsSource_isOpen(readonly VexWsSource *self);

/** --- String projections (the toString Law) --- */
fn VexWsSource_toString(readonly VexWsSource *self, utf8 *dest, bytes cap, bool *outTruncated);
fn VexWsSource_toStringStruct(readonly VexWsSource *self, utf8 *dest, bytes cap, bool *outTruncated);

#endif

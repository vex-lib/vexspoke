#include "vex.h"
#include "net/tls.h"
#include "nio/vexspoke_memory.h"
#include "re/type/re_type.h"

#pragma push_macro("readonly")
#pragma push_macro("atomic")
#undef readonly
#undef atomic
#import <Foundation/Foundation.h>
#import <Network/Network.h>
#pragma pop_macro("atomic")
#pragma pop_macro("readonly")

;;DEFINITION
/**
 * ============================================================================
 * DEFINITION: AppleTlsBackend (net/tls_apple.m)
 * ============================================================================
 * The Apple implementation of the net/tls.h seam, on Network.framework. It is
 * the translation unit the seam names for this platform, and the only one that
 * is linked here: `tls_curl.c` is the non-Apple alternative, never a companion.
 * Vexspoke owns it because Vexspoke owns the network protocols AND their socket
 * adapters; the engines above borrow the seam and never see Network.framework.
 *
 * Network.framework is asynchronous and this seam is synchronous, so each
 * connection owns a serial dispatch queue and every operation waits on a
 * semaphore with a DEADLINE. That is the whole reason this file exists rather
 * than a direct socket call: a bounded wait is a property the seam can promise
 * only if the adapter enforces it. A wait that runs out cancels the connection
 * so the pending handler cannot fire into a caller that has already moved on,
 * and the connection is torn down before it is reported as failed.
 *
 * Verification is not configurable. The secure-TCP parameters carry the default
 * TLS options, so the peer's chain must validate against the system trust
 * anchors; an invalid or self-signed certificate is refused by the framework
 * before this code sees a Byte. There is deliberately no trust override, no
 * "accept any" mode and no pinning API here: a switch that disables verification
 * is the one thing a TLS adapter must never ship, and a test that needs a
 * self-signed peer has to say so as an explicit gap instead of weakening it.
 *
 * Scope: connect, send, receive and close. No session resumption, no ALPN
 * selection, no client certificates, no proxy, no revocation policy beyond the
 * platform default, and no Windows/Linux path (that is tls_curl.c's job).
 * ============================================================================
 */

;;OVERVIEW
/**
 * ============================================================================
 * CLASS: AppleTlsBackend (net/tls_apple.m)
 * ============================================================================
 * Network.framework TLS behind the platform-neutral TlsConn seam.
 *
 * STRUCT FIELDS (Mirroring net/tls.h):
 * ----------------------------------------------------------------------------
 *   TlsConn {
 *     i32 backend;   // TLS_BACKEND_APPLE for every connection made here
 *     any opaque;  // __bridge_retained VexTlsSession (released by Tls_close)
 *   }
 *
 * PRIVATE HELPER RECORD (file-local, Objective-C; never exposed):
 *   VexTlsSession {
 *     nw_connection_t connection; // the secure TCP connection (strong)
 *     dispatch_queue_t queue;     // this session's serial queue (strong)
 *   }
 *
 * PRIVATE HELPERS (file-local):
 *   vexWaitForReady(connection, timeoutSeconds)  // bounded state wait
 *   vexWaitForSend(...) / vexWaitForReceive(...) // bounded IO with deadlines
 *   vexDeadlineSeconds(milliseconds)
 *
 * FUNCTION REGISTRY:
 * ----------------------------------------------------------------------------
 * Seam operations:  Tls_connect / Tls_send / Tls_recv / Tls_close / Tls_backend
 * CONTRACT: Tls_connect fills *connOut only on a completed handshake; every
 * failure path cancels the connection and leaves *connOut null, so a refused
 * peer never yields a half-open session. Every wait has a deadline, and a wait
 * that expires is a refusal, never an unbounded park (the Bounded Wait Law).
 * Tls_send/Tls_recv report Bytes moved; a closed or failed connection reports
 * false with the count left at zero. Tls_close is null-safe, releases the
 * session, and never waits. Certificate verification is the framework's and is
 * not configurable from here.
 * ============================================================================
 */


;;GETTER
static inline i32 TlsConn_backend(readonly TlsConn *s)
{
    return (*s).backend;
}
;;GETTER
static inline i32 *TlsConn_backendMut(TlsConn *s)
{
    return &(*s).backend;
}
;;SETTER
static inline fn TlsConn_setBackend(TlsConn *s, i32 v)
{
    (*s).backend = v;
}
;;GETTER
static inline any TlsConn_opaque(readonly TlsConn *s)
{
    return (*s).opaque;
}
;;GETTER
static inline any *TlsConn_opaqueMut(TlsConn *s)
{
    return &(*s).opaque;
}
;;SETTER
static inline fn TlsConn_setOpaque(TlsConn *s, any v)
{
    (*s).opaque = v;
}

/**
 * The seam's own budgets. A connect or an IO burst never waits longer than its
 * constant here; the seam carries no per-call budget, so these are the contract.
 * A refused or unresolvable peer is reported when this budget runs out rather
 * than immediately, because Network.framework holds such a connection in
 * `waiting` instead of `failed` -- so the budget IS the worst-case connect cost,
 * and it is deliberately kept small for that reason.
 */
#define VEX_TLS_CONNECT_TIMEOUT_MS 5000u
#define VEX_TLS_IO_TIMEOUT_MS 10000u

static TlsBackendKind s_lastBackend = TLS_BACKEND_NONE;

/** One connection's retained state; owned by TlsConn.opaque via a bridge cast. */
/**
 * The session's read slot. Network.framework permits ONE outstanding receive per
 * connection: arming a second one aborts the connection, which is exactly how a
 * timed-out readiness probe used to kill a healthy session. So every read goes
 * through this single slot, and a wait that expires leaves the receive armed with
 * its Bytes intact instead of abandoning it.
 */
#define VEX_TLS_READ_BYTES 4096u

@interface VexTlsSession : NSObject
@property (nonatomic, strong) nw_connection_t connection;
@property (nonatomic, strong) dispatch_queue_t queue;
@property (nonatomic) u32 budgetMs; /** per-operation IO budget in force */
@property (nonatomic) bool readArmed; /** a receive is outstanding */
@property (nonatomic) bool readReady; /** it completed with Bytes waiting */
@property (nonatomic) bool readFailed; /** the connection will deliver no more */
@property (nonatomic, strong) dispatch_semaphore_t readSettled; /** signalled on completion */
@property (nonatomic) u8 *readBytes; /** malloc'd VEX_TLS_READ_BYTES */
@property (nonatomic) bytes readOffset; /** Bytes already handed to the caller */
@property (nonatomic) bytes readLength; /** Bytes this receive produced */
@end

@implementation VexTlsSession
- (discard)dealloc {
    if (_readBytes != nullptr)
        MemoryArena_free(Vexspoke_arena(), _readBytes);
}
@end

;;INTENTION("the seam is synchronous and Network.framework is not, so this adapter waits on a semaphore with a deadline and cancels the connection on expiry -- a bounded wait the seam could not otherwise promise (the Bounded Wait Law)")

/** Convert a millisecond budget into a dispatch deadline. */
static dispatch_time_t vexDeadline(u32 milliseconds) {
    return dispatch_time(DISPATCH_TIME_NOW, (i64) milliseconds * NSEC_PER_MSEC);
}

/**
 * Start the connection and wait, bounded, until it is ready. Returns false on
 * failure, cancellation or deadline; the caller cancels on any false.
 */
static bool vexWaitForReady(nw_connection_t connection, dispatch_queue_t queue,
                            u32 timeoutMs) {
    dispatch_semaphore_t settled = dispatch_semaphore_create(0);
    __block bool ready = false;
    nw_connection_set_queue(connection, queue);
    nw_connection_set_state_changed_handler(connection, ^(nw_connection_state_t state,
                                                          nw_error_t error) {
        (discard) error;
        if (state == nw_connection_state_ready) {
            ready = true;
            dispatch_semaphore_signal(settled);
        } else if (state == nw_connection_state_failed ||
                   state == nw_connection_state_cancelled) {
            dispatch_semaphore_signal(settled);
        }
    });
    nw_connection_start(connection);
    if (dispatch_semaphore_wait(settled, vexDeadline(timeoutMs)) != 0) {
        nw_connection_cancel(connection);
        return false;
    }
    return ready;
}

/**
 * Send one buffer, bounded. A deadline cancels the connection, because a
 * pending send handler must not fire into a caller that has already returned.
 *
 * is_complete is FALSE on purpose: the default content context carries no
 * message boundaries, so marking a send complete on a byte stream tells the
 * framework no further data will follow and it half-closes the write side. A
 * connection may only send ONE buffer that way -- every later send is writing
 * into a shut stream. That is invisible on a peer which speaks first (a gateway
 * sends its HELLO the moment the upgrade lands) and fatal on a peer which waits
 * for us.
 */
static bool vexSendBounded(nw_connection_t connection, immutable data,
                           bytes length, u32 timeoutMs) {
    dispatch_data_t payload = dispatch_data_create(data, length, nullptr,
                                                   DISPATCH_DATA_DESTRUCTOR_DEFAULT);
    dispatch_semaphore_t settled = dispatch_semaphore_create(0);
    __block bool sent = false;
    nw_connection_send(connection, payload, NW_CONNECTION_DEFAULT_MESSAGE_CONTEXT,
                       false,
                       ^(nw_error_t error) {
        sent = (error == nullptr);
        dispatch_semaphore_signal(settled);
    });
    if (dispatch_semaphore_wait(settled, vexDeadline(timeoutMs)) != 0) {
        nw_connection_cancel(connection);
        return false;
    }
    return sent;
}

/**
 * Arm the session's ONE outstanding receive. Doing nothing when it is already
 * armed is the whole point: this is what stops a second receive from aborting the
 * connection.
 */
static fn vexArmRead(VexTlsSession *session) {
    if (session.readArmed || session.readFailed)
        return;
    session.readArmed = true;
    session.readReady = false;
    session.readOffset = 0u;
    session.readLength = 0u;
    session.readSettled = dispatch_semaphore_create(0);
    nw_connection_receive(session.connection, 1u, VEX_TLS_READ_BYTES,
        ^(dispatch_data_t content, nw_content_context_t context, bool is_complete,
          nw_error_t error) {
            (discard) context;
            session.readArmed = false;
            if (error == nullptr && content != nullptr) {
                __block bytes got = 0u;
                dispatch_data_apply(content, ^bool(dispatch_data_t region, bytes offset,
                                                   immutable buffer, bytes size) {
                    (discard) region;
                    if (offset + size > VEX_TLS_READ_BYTES)
                        return false;
                    memcpy(session.readBytes + offset, buffer, size);
                    got = offset + size;
                    return true;
                });
                session.readLength = got;
                session.readReady = got > 0u;
                if (got == 0u && is_complete)
                    session.readFailed = true;
            } else {
                session.readFailed = true;
            }
            dispatch_semaphore_signal(session.readSettled);
        });
}

/**
 * Wait, bounded, for Bytes to be available, readiness WITHOUT consuming: the
 * Bytes stay in the slot. False means the budget expired (the receive is still
 * armed, so nothing was lost) or the connection will deliver no more.
 */
static bool vexAwaitRead(VexTlsSession *session, u32 budgetMs) {
    if (session.readOffset < session.readLength)
        return true;
    if (session.readFailed)
        return false;
    vexArmRead(session);
    dispatch_semaphore_t settled = session.readSettled;
    if (settled == nil)
        return false;
    if (dispatch_semaphore_wait(settled, vexDeadline(budgetMs)) != 0)
        return false;
    return session.readOffset < session.readLength;
}

/** Borrow the session a TlsConn carries, or null when the handle is unusable. */
static inline VexTlsSession *vexSession(readonly TlsConn *conn) {
    if (conn == nullptr || TlsConn_opaque(conn) == nullptr ||
        TlsConn_backend(conn) != (i32) TLS_BACKEND_APPLE)
        return nullptr;
    return (__bridge VexTlsSession*) TlsConn_opaque(conn);
}

/** THE SEAM */

/**
 * Open a TLS connection and complete the handshake within the budget. The
 * framework performs certificate verification against the system trust anchors;
 * an untrusted peer fails here and yields no connection.
 */
bool Tls_connect(string host, i32 port, TlsConn **connOut) {
    if (connOut == nullptr) {
        THROW("Tls_connect: null output");
        return false;
    }
    *connOut = nullptr;
    if (host == nullptr || host[0] == '\0' || port <= 0 || port > 65535) {
        THROW("Tls_connect: invalid host or port");
        return false;
    }
    @autoreleasepool {
        utf8 service[16];
        snprintf(service, sizeof(service), "%d", port);
        nw_endpoint_t endpoint = nw_endpoint_create_host(host, service);
        if (endpoint == nullptr) {
            THROW("Tls_connect: endpoint creation failed");
            return false;
        }
        nw_parameters_t parameters = nw_parameters_create_secure_tcp(
            NW_PARAMETERS_DEFAULT_CONFIGURATION, NW_PARAMETERS_DEFAULT_CONFIGURATION);
        if (parameters == nullptr) {
            THROW("Tls_connect: parameters creation failed");
            return false;
        }
        nw_connection_t connection = nw_connection_create(endpoint, parameters);
        if (connection == nullptr) {
            THROW("Tls_connect: connection creation failed");
            return false;
        }
        VexTlsSession *session = [[VexTlsSession alloc] init];
        session.connection = connection;
        session.queue = dispatch_queue_create("vex.tls.apple", DISPATCH_QUEUE_SERIAL);
        session.budgetMs = VEX_TLS_IO_TIMEOUT_MS;
        session.readArmed = false;
        session.readReady = false;
        session.readFailed = false;
        session.readBytes = (u8*) MemoryArena_alloc(Vexspoke_arena(), TYPE_BYTE_ARRAY, VEX_TLS_READ_BYTES);
        if (session.readBytes == nullptr) {
            nw_connection_cancel(connection);
            THROW("Tls_connect: read slot allocation failed");
            return false;
        }

        if (!vexWaitForReady(connection, session.queue, VEX_TLS_CONNECT_TIMEOUT_MS)) {
            nw_connection_cancel(connection);
            THROW("Tls_connect: handshake did not complete");
            return false;
        }
        TlsConn *conn = (TlsConn*) MemoryArena_alloc(Vexspoke_arena(), TYPE_BYTE_ARRAY, sizeof(TlsConn));
        if (conn == nullptr) {
            nw_connection_cancel(connection);
            THROW("Tls_connect: connection record allocation failed");
            return false;
        }
        memset(conn, 0, sizeof(TlsConn));
        TlsConn_setBackend(conn, (i32) TLS_BACKEND_APPLE);
        TlsConn_setOpaque(conn, (__bridge_retained any) session);
        s_lastBackend = TLS_BACKEND_APPLE;
        *connOut = conn;
    }
    return true;
}

/** Send a whole buffer, bounded. False on a null/closing connection or timeout. */
bool Tls_send(TlsConn *conn, string buf, bytes len) {
    VexTlsSession *session = vexSession(conn);
    if (session == nullptr || (buf == nullptr && len != 0u))
        return false;
    if (len == 0u)
        return true;
    @autoreleasepool {
        return vexSendBounded(session.connection, buf, len, session.budgetMs);
    }
}

/**
 * Receive at most cap Bytes, bounded by the connection's budget. Bytes a
 * readiness probe already fetched are served from the session's slot, so probing
 * never costs or duplicates a Byte.
 */
bool Tls_recv(TlsConn *conn, utf8 *buf, bytes cap, bytes *gotOut) {
    if (gotOut != nullptr)
        *gotOut = 0u;
    VexTlsSession *session = vexSession(conn);
    if (session == nullptr || buf == nullptr || cap == 0u || gotOut == nullptr)
        return false;
    @autoreleasepool {
        if (!vexAwaitRead(session, session.budgetMs))
            return false;
        bytes available = session.readLength - session.readOffset;
        bytes copy = available < cap ? available : cap;
        memcpy(buf, session.readBytes + session.readOffset, copy);
        session.readOffset += copy;
        *gotOut = copy;
        if (session.readOffset == session.readLength) {
            session.readReady = false;
            session.readOffset = 0u;
            session.readLength = 0u;
        }
    }
    return true;
}

/**
 * Report whether a Byte can be read within the budget, without consuming it: the
 * probed Byte is held in the session and handed to the next Tls_recv. False means
 * the budget was quiet OR the connection is broken, a poll loop only needs the
 * first question answered, and it stops asking as soon as it reads.
 */
bool Tls_readable(TlsConn *conn, u32 budgetMs) {
    VexTlsSession *session = vexSession(conn);
    if (session == nullptr)
        return false;
    u32 budget = budgetMs == 0u ? session.budgetMs : budgetMs;
    @autoreleasepool {
        return vexAwaitRead(session, budget);
    }
}

/** Set the per-operation IO budget, so a read cannot outlive its caller's slice. */
fn Tls_setBudget(TlsConn *conn, u32 timeoutMs) {
    VexTlsSession *session = vexSession(conn);
    if (session == nullptr)
        return;
    session.budgetMs = timeoutMs == 0u ? VEX_TLS_IO_TIMEOUT_MS : timeoutMs;
}

/** The IO budget in force, or zero when there is no live session. */
u32 Tls_getBudget(readonly TlsConn *conn) {
    VexTlsSession *session = vexSession(conn);
    return session == nullptr ? 0u : session.budgetMs;
}

/** Cancel the connection, release the session and free the record. Null-safe. */
fn Tls_close(TlsConn *conn) {
    if (conn == nullptr)
        return;
    @autoreleasepool {
        if (TlsConn_opaque(conn) != nullptr) {
            VexTlsSession *session = (__bridge_transfer VexTlsSession*) TlsConn_opaque(conn);
            if (session.connection != nullptr)
                nw_connection_cancel(session.connection);
            session = nil;
        }
    }
    TlsConn_setOpaque(conn, nullptr);
    TlsConn_setBackend(conn, (i32) TLS_BACKEND_NONE);
    MemoryArena_free(Vexspoke_arena(), conn);
}

/** Which backend answered; TLS_BACKEND_NONE until one completes a handshake. */
TlsBackendKind Tls_backend() {
    return s_lastBackend;
}

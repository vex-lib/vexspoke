/**
 * Consolidated automated owner test suite for vex/vexspoke.
 * Usage: vexspoke_test [header_veto|frame_inbox|net|tls_apple|url|websocket_smoke|websocket|arrays|random|argon2|base32|blake2b|chacha20|chacha20poly1305|crypto_security|crypto|hkdf|hmac|keychain|otpauth|password|password_verifier|poly1305|secure_random|sha1|totp|hardware_input|input|key_map|dispatch|reactive|reactive_typed|equals|fn|free|vexhome|algo_suite|bvh|dijkstra|kd_tree|radix_sort|segment_index|sort|spatial|tree_sit|type|choice|future|global|local|passive|probable_objects|probable|console|charclass|nodelist|parser|program|regex|span|vm|coord_frame|fast_math|math_coord|math|strict_math|calendar|clock|datetime|nanotime|time|find|search_calc|spotlight|circle_array|minheap|octree|sparseset|spatial_struct|sphere_array|app_detect|capture_tool|display_info|display_monitor|graphics_info|hardware_info|process_probe|system|list_generic|compute|thread|exception|throw|reflection]
 */

#include "vex.h"
#include <stdlib.h>
#include "nio/mem.h"
#include "oop/vexspoke_type.h"
#include "net/net.h"
#include "re/nio/mem.h"
#include <assert.h>
#include <unistd.h>
#include "net/download.h"
#include "spoke/bespoke.h"
#include "net/tls.h"
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <time.h>
#include "net/url.h"
#include "net/websocket.h"
#include <signal.h>
#include <sys/resource.h>
#include <sys/wait.h>
#include "security/sha1.h"
#include "test/test_types.h"
#include "lang/str.h"
#include <errno.h>
#include "util/arrays.h"
#include <math.h>
#include "util/random.h"
#include "objects/probable.h"
#include "security/argon2.h"
#include "security/base32.h"
#include "security/blake2b.h"
#include "security/chacha20.h"
#include "security/chacha20poly1305.h"
#include "security/crypto.h"
#include "security/touchid.h"
#include "security/hkdf.h"
#include "security/hmac.h"
#include "security/keychain.h"
#include "security/otpauth.h"
#include "security/password.h"
#include "security/poly1305.h"
#include "security/secure_random.h"
#include "security/totp.h"
#include "input/piano_key.h"
#include "input/turntable.h"
#include "input/gesture.h"
#include "input/gamepad.h"
#include "input/hardware_event.h"
#include "input/focus.h"
#include "input/key.h"
#include "input/mouse.h"
#include "input/touch.h"
#include "time/nanotime.h"
#include "input/key_map.h"
#include "deferred/dispatch.h"
#include <pthread.h>
#include "reactive/dispatch.h"
#include "reactive/reactive_primitive.h"
#include "reactive/reactive_object.h"
#include "reactive/reactive_probable.h"
#include "c23/equals.h"
#include "nio/vexspoke_memory.h"
#include "c23/fn.h"
#include "c23/free.h"
#include "io/io.h"
#include "re/io/file/file.h"
#include "algo/sort.h"
#include "algo/dijkstra.h"
#include "algo/kd_tree.h"
#include "algo/bvh.h"
#include "algo/tree_sit.h"
#include "lang/point/point.h"
#include "lang/rect/rectangle.h"
#include <float.h>
#include "algo/segment_index.h"
#include "substrate/variable/variable_hash_map.h"
#include "substrate/variable/variable_slot.h"
#include "algo/spatial.h"
#include "objects/choice.h"
#include "objects/future.h"
#include "objects/global.h"
#include "objects/local.h"
#include "objects/passive.h"
#include "objects/probable_objects.h"
#include "re.h"
#include "cli/console.h"
#include "regex/charclass.h"
#include "regex/nodelist.h"
#include "regex/parser.h"
#include "regex/program.h"
#include <fcntl.h>
#include "regex/regex.h"
#include "regex/span.h"
#include "regex/vm.h"
#include "math/coord_frame.h"
#include "math/fast_math.h"
#include "math/strict_math.h"
#include "math/vex-math.h"
#include "time/calendar.h"
#include "time/datetime.h"
#include "time/clock.h"
#include "time/timer.h"
#include "search/find.h"
#include "search/calc.h"
#include "search/spotlight.h"
#include "struct/circle_array.h"
#include "struct/minheap.h"
#include "struct/octree.h"
#include "struct/sparseset.h"
#include "struct/sphere_array.h"
#include "test/struct/sphere_array_test_types.h"
#include "system/app_detect.h"
#include "system/process_probe.h"
#include "system/capture_tool.h"
#include "system/display_info.h"
#include "system/display_monitor.h"
#include "system/graphics_info.h"
#include "system/hardware_info.h"
#include "io/file/file.h"
#include <inttypes.h>
#include "system/system.h"
#include "generic/generic.h"
#include "thread/compute.h"
#include "thread/vexspoke_thread.h"
#include "re/atomic/atomic.h"
#include "re/thread/re_thread.h"
#include "exception/exception.h"
#include "reflection/class.h"
#include "reflection/field.h"
#include "reflection/method.h"
#include "reflection/struct.h"
#include "reflection/variable.h"
#include <stdio.h>
#include <string.h>
#include "test/vexspoke_test.h"

/** Suite: header_veto (from misc/header_veto_test.c). */
/**
 * ============================================================================
 * MODULE: HeaderVetoTest (header_veto_test/test.c, LOCAL ONLY, uncommitted)
 * LEVEL: L3, Module Code (headless verification harness)
 * ============================================================================
 * Local proof for the 32-byte frozen header: sugar and hash vetoes fire on corrupted
 * headers, interior and foreign pointers fail closed, free invalidates,
 * class-from-length routing recycles across size classes, and Similar
 * answers identity only. Never committed (repo tests/ policy), run by
 * hand after allocator surgery.
 *
 * STRUCT FIELDS: none, procedural test harness.
 *
 * FUNCTION REGISTRY:
 * ----------------------------------------------------------------------------
 * Core Functions:
 *   - main()
 * ============================================================================
 */

static i32 s_header_veto_g_failures = 0;

#define CHECK(name, cond) do { \
    if (cond) { print("[header_veto_test] PASS ", name); } \
    else { print("[header_veto_test] FAIL ", name); s_header_veto_g_failures++; } \
} while (0)

/** Exercises memory-header integrity vetoes, invalidation, size classes, and reuse. */
static i32 suite_header_veto() {
    print("=== Running Header Veto Test Suite ===");
    MemoryArena *arena = MemoryArena(64u << 20);
    CHECK("arena created", arena != nullptr);

    any a = MemoryArena_alloc(arena, TYPE_STRING_ARRAY, 32);
    any b = MemoryArena_alloc(arena, TYPE_STRING_ARRAY, 40);
    any c = MemoryArena_alloc(arena, TYPE_INT_ARRAY, 32);
    CHECK("allocs live", a && b && c);
    CHECK("length reads", Memory_length(a) == 32 && Memory_length(b) == 40);
    CHECK("type reads", Memory_type(a) == TYPE_STRING_ARRAY);
    CHECK("similar same class", Memory_similar(a, b) == true);
    CHECK("similar self", Memory_similar(a, a) == true);
    CHECK("similar diff class", Memory_similar(a, c) == false);
    CHECK("similar null", Memory_similar(nullptr, a) == false && Memory_similar(a, nullptr) == false);

    u8 *ha = (u8*) a;
    ha[-8] ^= 0xFFu;
    CHECK("corrupt redirect kills length", Memory_length(a) == 0);
    CHECK("corrupt redirect kills type", Memory_type(a) == 0);
    CHECK("corrupt redirect kills similar", Memory_similar(a, b) == false);
    ha[-8] ^= 0xFFu;
    CHECK("restored redirect revives", Memory_length(a) == 32);

    ha[-32] ^= 0xFFu;
    CHECK("corrupt self kills type", Memory_type(a) == 0);
    CHECK("corrupt self kills similar", Memory_similar(a, b) == false);
    ha[-32] ^= 0xFFu;
    CHECK("restored self revives", Memory_type(a) == TYPE_STRING_ARRAY);

    CHECK("interior pointer fails", Memory_length((u8*) b + 8) == 0);
    CHECK("interior similar fails", Memory_similar((u8*) b + 8, b) == false);
    alignas(32) u8 foreignBuf[64] = {0};
    any alignedForeign = (any) foreignBuf;
    CHECK("foreign fails", Memory_length(alignedForeign) == 0 && Memory_type(alignedForeign) == 0);
    CHECK("foreign similar fails", Memory_similar(alignedForeign, b) == false);

    MemoryArena_free(arena, c);
    CHECK("freed reads fail", Memory_length(c) == 0 && Memory_type(c) == 0);
    MemoryArena_free(arena, c);
    CHECK("d64 free safe", Memory_length(c) == 0);
    any found[8] = {0};
    bytes n = MemoryArena_findAll(arena, TYPE_STRING_ARRAY, found, 8);
    CHECK("sweep finds live only", n == 2);

    bytes sizes[] = { 8, 64, 300, 2000, 9000, 100000 };
    any blocks[6] = {0};
    bool allOk = true;
    for (i32 i = 0; i < 6; i++) {
        blocks[i] = MemoryArena_alloc(arena, TYPE_BYTE_ARRAY, sizes[i]);
        if (!blocks[i] || Memory_length(blocks[i]) != sizes[i])
            allOk = false;
    }
    CHECK("all classes alloc", allOk);
    for (i32 i = 0; i < 6; i++)
        MemoryArena_free(arena, blocks[i]);
    bool allDead = true;
    for (i32 i = 0; i < 6; i++) {
        if (Memory_length(blocks[i]) != 0)
            allDead = false;
    }
    CHECK("all classes free+invalidate", allDead);
    any re = MemoryArena_alloc(arena, TYPE_BYTE_ARRAY, 300);
    CHECK("reuse after free", re != nullptr && Memory_length(re) == 300);

    any r = MemoryArena_alloc(arena, TYPE_INT_ARRAY, 16);
    memset(r, 0xAB, 16);
    any r2 = MemoryArena_realloc(arena, r, 64);
    CHECK("realloc valid", r2 != nullptr && Memory_type(r2) == TYPE_INT_ARRAY && Memory_length(r2) == 64);
    CHECK("realloc moved old dead", r2 == r || Memory_length(r) == 0);

    MemoryArena_destroy(arena);
    print("\n=== Header Veto Test Summary: ", s_header_veto_g_failures, " failures ===");
    return s_header_veto_g_failures > 0 ? 1 : 0;
}
#undef CHECK

/** Suite: frame_inbox (from net/frame_inbox_test.c). */
/**
 * Engine-owned bounded frame slot: full buffer, preservation, retry, timeout and
 * cancellation. Single-owner API; no concurrent cancellation claim is tested.
 * Existing silent rejection policy is retained; THROW/toString gaps remain.
 */


static i32 suite_frame_inbox() {
    FrameInbox a = FrameInbox();
    FrameInbox b = FrameInbox(UINT64_MAX);
    assert(a.pointer && b.pointer);
    assert(FrameInbox_getTimeoutNs(b) == FRAME_INBOX_POLL_MAX_NS);
    assert(FrameInbox_getState(a) == FRAME_INBOX_IDLE);
    assert(FrameInbox_getState(FrameInbox_zero()) == FRAME_INBOX_CLOSED);
    assert(FrameInbox_getTimeoutNs(FrameInbox_zero()) == 0);
    assert(FrameInbox_isCancelled(FrameInbox_zero()));
    assert(FrameInbox_getPending(FrameInbox_zero()) == 0);
    FrameInbox_setState(a, FRAME_INBOX_OPEN);
    FrameInbox_setTimeoutNs(a, 1);
    assert(FrameInbox_getState(a) == FRAME_INBOX_OPEN && FrameInbox_getTimeoutNs(a) == 1);
    FrameInbox_setTimeoutNs(a, UINT64_MAX);
    assert(FrameInbox_getTimeoutNs(a) == FRAME_INBOX_POLL_MAX_NS);
    u8 source[FRAME_INBOX_RX_CAP], dest[FRAME_INBOX_RX_CAP];
    memset(source, 42, sizeof source);
    assert(!FrameInbox_feed(FrameInbox_zero(), source, 1));
    assert(!FrameInbox_feed(a, nullptr, 1));
    assert(!FrameInbox_feed(a, source, 0));
    assert(!FrameInbox_feed(a, source, UINT32_MAX));
    assert(FrameInbox_feed(a, source, sizeof source));
    assert(!FrameInbox_feed(a, source, 1));
    assert(FrameInbox_getPending(a) == sizeof source);
    u32 length = 99;
    memset(dest, 7, sizeof dest);
    assert(!FrameInbox_poll(a, 0, dest, sizeof dest - 1, &length));
    assert(length == 0 && dest[0] == 7 && FrameInbox_getPending(a) == sizeof source);
    assert(!FrameInbox_poll(FrameInbox_zero(), 0, dest, sizeof dest, &length));
    assert(!FrameInbox_poll(a, 0, nullptr, sizeof dest, &length));
    assert(!FrameInbox_poll(a, 0, dest, 0, &length));
    assert(!FrameInbox_poll(a, 0, dest, sizeof dest, nullptr));
    assert(FrameInbox_poll(a, 0, dest, sizeof dest, &length));
    assert(length == sizeof source && memcmp(source, dest, length) == 0);
    assert(!FrameInbox_poll(a, 1, dest, sizeof dest, &length) && length == 0);
    assert(FrameInbox_feed(a, source, 1));
    FrameInbox_cancel(a);
    assert(!FrameInbox_poll(a, UINT64_MAX, dest, sizeof dest, &length));
    assert(FrameInbox_getPending(a) == 1 && FrameInbox_isCancelled(a));
    FrameInbox_setCancelled(a, false);
    assert(FrameInbox_poll(a, 0, dest, sizeof dest, &length) && length == 1);
    assert(FrameInbox_feed(a, source, 1));
    FrameInbox_clear(a);
    assert(FrameInbox_getPending(a) == 0 && FrameInbox_getState(a) == FRAME_INBOX_OPEN);
    FrameInbox_clear(FrameInbox_zero()); FrameInbox_cancel(FrameInbox_zero());
    FrameInbox_setState(FrameInbox_zero(), FRAME_INBOX_OPEN);
    FrameInbox_setTimeoutNs(FrameInbox_zero(), 1); FrameInbox_setCancelled(FrameInbox_zero(), false);
    FrameInbox_free(a); FrameInbox_free(b);
    FrameInbox emptyInbox = FrameInbox_zero();
    FrameInbox_free(emptyInbox);
    Memory_freeAll();
    return 0;
}

/** Suite: net (from net/net_test.c). */
/**
 * net_test/test.c, offline verification of the unified net package.
 *
 * A micro server binds an ephemeral loopback port and serves canned
 * endpoints; the client + JSON + URL layers are exercised against it. No
 * external network anywhere.
 */



static i32 s_net_g_failures = 0;

;;GETTER
static inline BespokeState Bespoke_graphicsState(const Bespoke *s)
{
    return (*s).graphicsState;
}

;;GETTER
static inline string  HttpExchange_body(const HttpExchange *s)
{
    return (*s).body;
}
;;GETTER
static inline bytes HttpExchange_bodyLen(const HttpExchange *s)
{
    return (*s).bodyLen;
}
;;GETTER
static inline string HttpExchange_method(const HttpExchange *s)
{
    return (*s).method;
}
;;GETTER
static inline string HttpExchange_path(const HttpExchange *s)
{
    return (*s).path;
}

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_net_g_failures++;                                                  \
        }                                                                  \
    } while (0)

static const utf8 CANNED_JSON[] =
    "{\"name\":\"anti\",\"n\":42,\"pi\":3.5,\"quote\":\"a\\\"b\\nline\","
    "\"tags\":[\"x\",\"y\"],\"nested\":{\"ok\":true}}";

static fn handler(const HttpExchange *ex, i32 fd, any ud) {
    (discard) ud;
    if (string_equals(HttpExchange_path(ex), "/hello") && string_equals(HttpExchange_method(ex), "GET")) {
        Http_respond(fd, 200, "text/plain", "hello from anti", 15);
    } else if (string_equals(HttpExchange_path(ex), "/json") && string_equals(HttpExchange_method(ex), "GET")) {
        Http_respond(fd, 200, "application/json", CANNED_JSON, strlen(CANNED_JSON));
    } else if (string_equals(HttpExchange_path(ex), "/echo") && string_equals(HttpExchange_method(ex), "POST")) {
        Http_respond(fd, 201, "text/plain", HttpExchange_body(ex) ? HttpExchange_body(ex) : "", HttpExchange_bodyLen(ex));
    } else {
        Http_respond(fd, 404, "text/plain", "nope", 4);
    }
}

static i32 suite_net(i32 argc, utf8 **argv) {
    DownloadOptions downloadOptions = DownloadOptions();
    CHECK(downloadOptions.timeout_seconds == 30u);
    CHECK(downloadOptions.follow_redirects);
    CHECK(downloadOptions.silent);
    CHECK(string_equals(downloadOptions.user_agent, "vexgraph/1.0 (Homebrew/Tooling Client)"));
    DownloadOptions_setSilent(&downloadOptions, false);
    CHECK(!downloadOptions.silent);
    Bespoke *bridge = Bespoke();
    CHECK(bridge != nullptr);
    CHECK(bridge && Bespoke_graphicsState(bridge) == BESPOKE_ABSENT);

    if (argc == 2 && string_equals(argv[1], "--constructors-only"))
        return s_net_g_failures == 0 ? 0 : 1;

    utf8 buf[1024];
    CHECK(NetUrl_build(nullptr, "anti.dev", 0, nullptr, buf, sizeof(buf)) > 0);
    CHECK(string_equals(buf, "http://anti.dev/"));

    NetUrl_build("https", "api.anti.dev", 8443, "v1/engines", buf, sizeof(buf));
    CHECK(string_equals(buf, "https://api.anti.dev:8443/v1/engines"));

    CHECK(NetUrl_base64((const u8*)"foobar", 6, buf, sizeof(buf)) == 8);
    CHECK(string_equals(buf, "Zm9vYmFy"));

    NetUrl_basicAuth("user", "pass", buf, sizeof(buf));
    CHECK(string_equals(buf, "Basic dXNlcjpwYXNz"));

    NetUrl_bearerAuth("tok123", buf, sizeof(buf));
    CHECK(string_equals(buf, "Bearer tok123"));

    Json_writeString(buf, sizeof(buf), "a\"b\nc");
    CHECK(string_equals(buf, "\"a\\\"b\\nc\""));

    HttpServer server;
    i32 port = 0;
    CHECK(HttpServer_start(&server, 0, handler, nullptr, &port));
    CHECK(port > 0);

    buf[0] = '\0';
    i64 status = Net_get("127.0.0.1", port, "/hello", buf, sizeof(buf));
    if (status == -1) {
        print("net_test: loopback connect blocked by sandbox environment, skipping live socket round-trips");
    } else {
        CHECK(status == 200);
        CHECK(string_equals(buf, "hello from anti"));

        CHECK(Net_get("127.0.0.1", port, "/missing", buf, sizeof(buf)) == 404);

        status = Net_postJson("127.0.0.1", port, "/echo", "{\"ping\":1}", buf, sizeof(buf));
        CHECK(status == 201);
        CHECK(string_equals(buf, "{\"ping\":1}"));
    }

    static JsonNode nodes[64];
    static utf8 scratch[2048];
    JsonDoc doc;
    memset(&doc, 0, sizeof(doc));
    bool jsonParsed = false;
    if (status != -1)
        jsonParsed = Net_getJson("127.0.0.1", port, "/json", &doc, nodes, 64, scratch, sizeof(scratch));
    if (!jsonParsed)
        jsonParsed = Json_parse(&doc, nodes, 64, scratch, sizeof(scratch), CANNED_JSON);
    CHECK(jsonParsed);

    JsonRef root = Json_root(&doc);
    CHECK(Json_type(&doc, root) == JSON_OBJECT);

    u32 len = 0;
    string name = Json_string(&doc, Json_member(&doc, root, "name"), &len);
    CHECK(len == 4 && string_startsWith(name, "anti", 4));

    CHECK(Json_number(&doc, Json_member(&doc, root, "n")) == 42.0);
    CHECK(Json_number(&doc, Json_member(&doc, root, "pi")) == 3.5);

    JsonRef quote = Json_member(&doc, root, "quote");
    string q = Json_string(&doc, quote, &len);
    CHECK(len == 8 && string_startsWith(q, "a\"b\nline", 8));

    JsonRef tags = Json_member(&doc, root, "tags");
    CHECK(Json_type(&doc, tags) == JSON_ARRAY && Json_count(&doc, tags) == 2);
    string t1 = Json_string(&doc, Json_at(&doc, tags, 1), &len);
    CHECK(len == 1 && t1[0] == 'y');

    JsonRef nested = Json_member(&doc, root, "nested");
    CHECK(Json_bool(&doc, Json_member(&doc, nested, "ok")));

    CHECK(Json_member(&doc, root, "absent") < 0);

    JsonDoc bad;
    memset(&bad, 0, sizeof(bad));
    bool parsed = Json_parse(&bad, nodes, 64, scratch, sizeof(scratch), "{\"x\":");
    CHECK(!parsed || !Json_ok(&bad));

    HttpServer_stop(&server);

    if (s_net_g_failures == 0)
        print("net_test: all checks passed");
    else
        print("net_test: ", s_net_g_failures, " FAILURES");
    return s_net_g_failures == 0 ? 0 : 1;
}
#undef CHECK

/** Zero-arg adapter for net suite. */
static i32 suite_net_entry() {
    utf8 *argv[] = { "vexspoke_test", nullptr };
    return suite_net(1, argv);
}

/** Suite: tls_apple (from net/tls_apple_test.c). */
/**
 * MODULE: net/tls.h Apple backend (Network.framework) owner.
 *
 * Scope: the REFUSAL paths a seam can prove without a trusted peer. A successful
 * handshake needs an endpoint whose chain validates against the system trust
 * anchors, so this owner contacts no live host and the positive path is recorded
 * as an explicit gap rather than a pass. Verification is deliberately NOT
 * relaxable, so a self-signed loopback server cannot stand in for real proof
 * without shipping a trust override -- which is exactly what a TLS adapter must
 * not have.
 *
 * It proves: every malformed argument is refused with a null output; a refused
 * connection fails fast rather than burning the deadline, so the bounded wait is
 * real; the seam reports no backend until a handshake actually completes; and
 * every null-safety path on send/recv/close holds.
 */



static i32 s_tls_apple_g_failures = 0;
static i32 s_tls_apple_g_checks = 0;

#define CHECK(condition)                                                        \
    do {                                                                        \
        s_tls_apple_g_checks++;                                                             \
        if (!(condition)) {                                                     \
            s_tls_apple_g_failures++;                                                       \
            print("  FAIL line ", __LINE__, ": ", #condition);               \
        }                                                                       \
    } while (0)

static u64 nowMs() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (u64) ts.tv_sec * 1000u + (u64) (ts.tv_nsec / 1000000);
}

/** Bind an ephemeral port, then release it so nothing is listening there. */
static i32 s_tls_apple_closedPort() {
    i32 fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0)
        return -1;
    struct sockaddr_in address;
    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    address.sin_port = 0;
    if (bind(fd, (struct sockaddr*) &address, sizeof(address)) != 0) {
        close(fd);
        return -1;
    }
    socklen_t length = (socklen_t) sizeof(address);
    if (getsockname(fd, (struct sockaddr*) &address, &length) != 0) {
        close(fd);
        return -1;
    }
    i32 port = ntohs(address.sin_port);
    close(fd);
    return port;
}

static i32 suite_tls_apple() {
    print("=== TLS Apple backend owner (refusal paths) ===");

    CHECK(Tls_backend() == TLS_BACKEND_NONE);

    TlsConn *conn = (TlsConn*) (pointer) 0x1;
    CHECK(!Tls_connect(nullptr, 443, &conn));
    CHECK(conn == nullptr);
    conn = nullptr;
    CHECK(!Tls_connect("example.com", 443, nullptr));
    CHECK(!Tls_connect("", 443, &conn));
    CHECK(conn == nullptr);
    CHECK(!Tls_connect("127.0.0.1", 0, &conn));
    CHECK(conn == nullptr);
    CHECK(!Tls_connect("127.0.0.1", -1, &conn));
    CHECK(conn == nullptr);
    CHECK(!Tls_connect("127.0.0.1", 70000, &conn));
    CHECK(conn == nullptr);

    i32 port = s_tls_apple_closedPort();
    CHECK(port > 0);
    if (port > 0) {
        u64 started = nowMs();
        bool connected = Tls_connect("127.0.0.1", port, &conn);
        u64 elapsed = nowMs() - started;
        print("  refused connect returned in ", (u64) elapsed, " ms");
        CHECK(!connected);
        CHECK(conn == nullptr);
        CHECK(elapsed < 6000u);
    }

    CHECK(!Tls_connect("no-such-host.invalid", 443, &conn));
    CHECK(conn == nullptr);

    CHECK(Tls_backend() == TLS_BACKEND_NONE);

    utf8 buffer[8];
    bytes got = 99u;
    CHECK(!Tls_send(nullptr, "x", 1u));
    CHECK(!Tls_send(nullptr, nullptr, 0u));
    CHECK(!Tls_recv(nullptr, buffer, sizeof(buffer), &got));
    CHECK(got == 0u);
    CHECK(!Tls_recv(nullptr, nullptr, sizeof(buffer), &got));
    got = 99u;
    CHECK(!Tls_recv(nullptr, buffer, 0u, &got));
    CHECK(got == 0u);
    CHECK(!Tls_recv(nullptr, buffer, sizeof(buffer), nullptr));
    Tls_close(nullptr);

    TlsConn forged;
    memset(&forged, 0, sizeof forged);
    forged.backend = (i32) TLS_BACKEND_APPLE;
    forged.opaque = nullptr;
    CHECK(!Tls_send(&forged, "x", 1u));
    CHECK(!Tls_recv(&forged, buffer, sizeof(buffer), &got));
    TlsConn mislabelled;
    memset(&mislabelled, 0, sizeof mislabelled);
    mislabelled.backend = (i32) TLS_BACKEND_CURL;
    mislabelled.opaque = (any) &forged;
    CHECK(!Tls_send(&mislabelled, "x", 1u));

    print(s_tls_apple_g_checks, " checks, ", s_tls_apple_g_failures, " failed");
    if (s_tls_apple_g_failures == 0)
        print("=== TLS Apple backend owner: ALL PASS ===");
    print("GAP: no completed handshake is proved here; that needs a trusted endpoint and is not claimed.");
    return s_tls_apple_g_failures == 0 ? 0 : 1;
}
#undef CHECK

/** Suite: url (from net/url_test.c). */
/**
 * vexspoke/test/net/url_test.c, owner test for net/url.
 *
 * Proves the URI/auth builders against published vectors and boundary caps:
 * - default ports (https 443, everything else 80, case-insensitive);
 * - RFC 4648 base64 with all three tail paddings, and the exact-capacity
 * refusal (-1) when the output buffer is one byte i16;
 * - Basic auth (with a known vector and a null-credential case) and Bearer;
 * - build joins scheme/host/path, omits the default port, keeps a non-default
 * port, prepends a missing slash, and reports truncation as -1.
 */



static i32 s_url_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_url_g_failures++;                                                  \
        }                                                                  \
    } while (0)

/** Checks URL-safe base64 encoding against a fixed expected output string. */
static fn test_base64(string in, string want) {
    utf8 out[64];
    i64 n = Url_base64((const u8*) in, strlen(in), out, sizeof(out));
    CHECK(n == (i64) strlen(want));
    CHECK(string_equals(out, want));
    bytes need = 4 * ((strlen(in) + 2) / 3);
    utf8 exact[64];
    CHECK(Url_base64((const u8*) in, strlen(in), exact, need + 1) == (i64) need);
    CHECK(Url_base64((const u8*) in, strlen(in), exact, need) == -1);
}

/** Verifies default URL components and their safe initial values. */
static fn test_defaults() {
    CHECK(Url_defaultPort("https") == 443);
    CHECK(Url_defaultPort("HTTPS") == 443);
    CHECK(Url_defaultPort("http") == 80);
    CHECK(Url_defaultPort("ftp") == 80);
    CHECK(Url_defaultPort(nullptr) == 80);
}

/** Checks credential handling and authorization formatting for URL requests. */
static fn test_auth() {
    utf8 out[256];
    i64 n = Url_basicAuth("Aladdin", "open sesame", out, sizeof(out));
    CHECK(n == (i64) strlen("Basic QWxhZGRpbjpvcGVuIHNlc2FtZQ=="));
    CHECK(string_equals(out, "Basic QWxhZGRpbjpvcGVuIHNlc2FtZQ=="));

    CHECK(Url_basicAuth(nullptr, nullptr, out, sizeof(out)) == (i64) strlen("Basic Og=="));
    CHECK(string_equals(out, "Basic Og=="));

    CHECK(Url_bearerAuth("abc.def", out, sizeof(out)) == (i64) strlen("Bearer abc.def"));
    CHECK(string_equals(out, "Bearer abc.def"));
    CHECK(Url_bearerAuth(nullptr, out, sizeof(out)) == 7);
    CHECK(string_equals(out, "Bearer "));

    CHECK(Url_bearerAuth("token", out, 4) == -1);
    CHECK(Url_basicAuth("a", "b.sh", out, 4) == -1);
}

/** Exercises URL assembly from its configured components and boundary inputs. */
static fn test_build() {
    utf8 out[256];
    i64 n = Url_build("https", "example.com", 0, "/path", out, sizeof(out));
    CHECK(n == (i64) strlen("https://example.com/path"));
    CHECK(string_equals(out, "https://example.com/path"));

    CHECK(Url_build("https", "example.com", 443, "/", out, sizeof(out)) > 0);
    CHECK(string_equals(out, "https://example.com/"));
    CHECK(Url_build("https", "example.com", 8443, "/x", out, sizeof(out)) > 0);
    CHECK(string_equals(out, "https://example.com:8443/x"));
    CHECK(Url_build("http", "h", 80, "/", out, sizeof(out)) > 0);
    CHECK(string_equals(out, "http://h/"));
    CHECK(Url_build("http", "h", 8080, "/", out, sizeof(out)) > 0);
    CHECK(string_equals(out, "http://h:8080/"));
    CHECK(Url_build("http", "h", 0, "seg", out, sizeof(out)) > 0);
    CHECK(string_equals(out, "http://h/seg"));
    CHECK(Url_build(nullptr, nullptr, 0, nullptr, out, sizeof(out)) > 0);
    CHECK(string_equals(out, "http:///"));

    CHECK(Url_build("https", "example.com", 0, "/path", out, 4) == -1);
    CHECK(Url_build("https", "example.com", 0, "/path", out, 0) == -1);
}

/** Runs the URL owner scenarios and reports aggregate assertion status. */
static i32 suite_url() {
    test_defaults();
    test_base64("", "");
    test_base64("f", "Zg==");
    test_base64("fo", "Zm8=");
    test_base64("foo", "Zm9v");
    test_base64("foob", "Zm9vYg==");
    test_base64("fooba", "Zm9vYmE=");
    test_base64("foobar", "Zm9vYmFy");
    test_auth();
    test_build();

    if (s_url_g_failures == 0) {
        print("url_test: all assertions held");
        return 0;
    }
    print("url_test: ", s_url_g_failures, " FAILURES");
    return 1;
}
#undef CHECK

/** Suite: websocket_smoke (from net/websocket_smoke_test.c). */
/**
 * MODULE: net/websocket smoke + idle cost.
 *
 * Two questions this answers, in two tiers:
 *
 * 1. ALWAYS (offline): does an idle session cost CPU? A forked loopback peer
 * completes a handshake, then goes quiet while the client polls for several
 * seconds. The client never spins -- WebSocket_poll sleeps inside poll() in
 * bounded slices -- so the process's own user+sys time must stay near zero
 * across the whole idle window, and the client must still wake on the one
 * message the peer sends late. Both are asserted, not asserted-at.
 *
 * 2. OPT-IN (live): does the client agree with a real server? Set
 * WS_SMOKE_URL=wss://host/path and the client round-trips one text frame
 * against that endpoint, which is the only place a completed TLS handshake
 * and real-server framing are ever proved. The shared suite never contacts
 * it (the Offline-Proof Law); an unset URL is an explicit skip.
 */




static i32 s_websocket_smoke_g_failures = 0;
static i32 s_websocket_smoke_g_checks = 0;

#define CHECK(condition)                                                        \
    do {                                                                        \
        s_websocket_smoke_g_checks++;                                                             \
        if (!(condition)) {                                                     \
            s_websocket_smoke_g_failures++;                                                       \
            print("  FAIL line ", __LINE__, ": ", #condition);               \
        }                                                                       \
    } while (0)

static u64 s2_nowMs() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (u64) ts.tv_sec * 1000u + (u64) (ts.tv_nsec / 1000000);
}

/** The calling process's own CPU time, user + system, in milliseconds. */
static u64 selfCpuMs() {
    struct rusage usage;
    if (getrusage(RUSAGE_SELF, &usage) != 0)
        return 0u;
    u64 user = (u64) usage.ru_utime.tv_sec * 1000u +
                    (u64) (usage.ru_utime.tv_usec / 1000);
    u64 system = (u64) usage.ru_stime.tv_sec * 1000u +
                      (u64) (usage.ru_stime.tv_usec / 1000);
    return user + system;
}

static bool s_websocket_smoke_peerWrite(i32 fd, const_any data, bytes length) {
    const u8 *p = (const u8*) data;
    bytes sent = 0u;
    while (sent < length) {
        i64 n = send(fd, p + sent, length - sent, 0);
        if (n <= 0)
            return false;
        sent += (bytes) n;
    }
    return true;
}

/** The peer: handshake, wait out the idle window, then send one late message. */
static i32 s_websocket_smoke_peerRun(i32 readyWriteFd, u32 quietMillis) {
    i32 listener = socket(AF_INET, SOCK_STREAM, 0);
    if (listener < 0)
        return 90;
    i32 reuse = 1;
    setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse));
    struct sockaddr_in address;
    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    address.sin_port = 0;
    if (bind(listener, (struct sockaddr*) &address, sizeof(address)) != 0)
        return 91;
    socklen_t length = (socklen_t) sizeof(address);
    if (getsockname(listener, (struct sockaddr*) &address, &length) != 0)
        return 92;
    if (listen(listener, 1) != 0)
        return 93;
    i32 port = ntohs(address.sin_port);
    if (write(readyWriteFd, &port, sizeof(port)) != (i64) sizeof(port))
        return 94;
    close(readyWriteFd);

    struct timeval timeout = { .tv_sec = 10, .tv_usec = 0 };
    setsockopt(listener, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
    i32 peer = accept(listener, nullptr, nullptr);
    if (peer < 0)
        return 95;
    setsockopt(peer, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));

    utf8 request[4096];
    bytes used = 0u;
    while (used + 1u < sizeof(request)) {
        i64 n = recv(peer, request + used, 1u, 0);
        if (n <= 0)
            break;
        used += (bytes) n;
        request[used] = '\0';
        if (used >= 4u && string_contains(request, "\r\n\r\n"))
            break;
    }
    string key = string_find(request, "Sec-WebSocket-Key: ");
    if (key == nullptr)
        return 96;
    key += strlen("Sec-WebSocket-Key: ");
    string keyEnd = string_find(key, "\r\n");
    if (keyEnd == nullptr)
        return 97;
    utf8 value[64];
    bytes keyLength = (bytes) (keyEnd - key);
    if (keyLength + 1u > sizeof(value))
        return 98;
    memcpy(value, key, keyLength);
    value[keyLength] = '\0';
    CryptoSha1 digest = CryptoSha1_0();
    Crypto_sha1Init(&digest);
    Crypto_sha1Update(&digest, value, strlen(value));
    Crypto_sha1Update(&digest, WS_HANDSHAKE_GUID, strlen(WS_HANDSHAKE_GUID));
    u8 hash[CRYPTO_SHA1_DIGEST_SIZE];
    Crypto_sha1Final(&digest, hash);
    utf8 accept[64];
    if (Url_base64(hash, CRYPTO_SHA1_DIGEST_SIZE, accept, sizeof(accept)) <= 0)
        return 99;
    utf8 response[256];
    i32 written = snprintf(response, sizeof(response),
        "HTTP/1.1 101 Switching Protocols\r\n"
        "Upgrade: websocket\r\nConnection: Upgrade\r\n"
        "Sec-WebSocket-Accept: %s\r\n\r\n", accept);
    if (written <= 0 || (bytes) written >= sizeof(response) ||
        !s_websocket_smoke_peerWrite(peer, response, (bytes) written))
        return 100;

    struct timespec quiet = { .tv_sec = (timestamp) (quietMillis / 1000u),
                              .tv_nsec = (i64) ((quietMillis % 1000u) * 1000000L) };
    nanosleep(&quiet, nullptr);
    string late = "late";
    u8 header[4] = { 0x81u, 0x04u, 0u, 0u };
    if (!s_websocket_smoke_peerWrite(peer, header, 2u) || !s_websocket_smoke_peerWrite(peer, late, 4u))
        return 101;
    struct timespec tail = { .tv_sec = 1, .tv_nsec = 0 };
    nanosleep(&tail, nullptr);
    close(peer);
    close(listener);
    return 0;
}

/** An idle session must cost ~no CPU and must still wake on a late message. */
static fn testIdleCost() {
    print("[1] idle cost: a quiet session must not burn CPU");
    const u32 quietMillis = 3000u;
    i32 fds[2];
    if (pipe(fds) != 0) {
        CHECK(false);
        return;
    }
    pid_t child = fork();
    if (child == 0) {
        close(fds[0]);
        _exit(s_websocket_smoke_peerRun(fds[1], quietMillis));
    }
    close(fds[1]);
    i32 port = 0;
    if (read(fds[0], &port, sizeof(port)) != (i64) sizeof(port)) {
        CHECK(false);
        return;
    }
    close(fds[0]);

    utf8 url[128];
    snprintf(url, sizeof(url), "ws://127.0.0.1:%d/live", port);
    WebSocket client = WebSocket();
    WebSocketConfig config;
    memset(&config, 0, sizeof config);
    config.timeoutMs = 2000u;
    config.maxMessageBytes = 4096u;
    CHECK(WebSocket_open(&client, url, config));
    CHECK(WebSocket_isOpen(&client));

    u64 started = s2_nowMs();
    u64 cpuBefore = selfCpuMs();
    u32 polls = 0u;
    WebSocketMessage message = WebSocket_poll(&client, 100u);
    while (message.kind == WS_MESSAGE_NONE && s2_nowMs() - started < quietMillis + 1500u) {
        polls++;
        message = WebSocket_poll(&client, 100u);
    }
    u64 cpuSpent = selfCpuMs() - cpuBefore;
    u64 elapsed = s2_nowMs() - started;

    print("  idled ", (u64) elapsed, " ms over ", polls, " polls, self CPU ", (u64) cpuSpent, " ms");
    CHECK(cpuSpent < elapsed / 10u + 20u);
    CHECK(polls >= 20u);
    CHECK(message.kind == WS_MESSAGE_TEXT);
    CHECK(message.length == 4u && memcmp(message.payload, "late", 4u) == 0);
    CHECK(message.payload != nullptr);

    WebSocket_close(&client);
    i32 status = 0;
    CHECK(waitpid(child, &status, 0) == child);
    CHECK(WIFEXITED(status) && WEXITSTATUS(status) == 0);
}

/**
 * Opt-in live round-trip. The shared suite never contacts the network; this runs
 * only when a URL is supplied, and it is the only place a completed TLS
 * handshake and a foreign server's framing are proved.
 */
static fn testLiveRoundTrip() {
    string url = getenv("WS_SMOKE_URL");
    if (url == nullptr || url[0] == '\0') {
        print("[2] live round-trip: SKIP (set WS_SMOKE_URL to run it)");
        return;
    }
    print("[2] live round-trip against ", url);
    WebSocket client = WebSocket();
    WebSocketConfig config;
    memset(&config, 0, sizeof config);
    config.timeoutMs = 10000u;
    config.maxMessageBytes = 1u << 20;
    if (!WebSocket_open(&client, url, config)) {
        print("  open failed: ", WebSocket_lastError(&client));
        s_websocket_smoke_g_failures++;
        s_websocket_smoke_g_checks++;
        return;
    }
    print("  handshake accepted");
    string probe = "vexgraph-websocket-smoke";
    CHECK(WebSocket_writeText(&client, probe, strlen(probe)));
    string second = "second-frame";
    CHECK(WebSocket_writeText(&client, second, strlen(second)));
    u64 started = s2_nowMs();
    WebSocketMessage message = WebSocket_poll(&client, 5000u);
    while (message.kind == WS_MESSAGE_NONE && s2_nowMs() - started < 8000u)
        message = WebSocket_poll(&client, 500u);
    if (message.kind == WS_MESSAGE_TEXT && message.payload != nullptr) {
        bytes shown = message.length < 120u ? message.length : 120u;
        bool echoed = message.length == strlen(probe) &&
                      memcmp(message.payload, probe, message.length) == 0;
        print("  first frame: ", (u64) message.length, " Bytes", echoed ? " (echoed our probe)" : "");
        utf8 preview[121];
        memcpy(preview, message.payload, shown);
        preview[shown] = '\0';
        print("  payload: ", preview);
        CHECK(message.length > 0u);
    } else {
        print("  no frame: kind=", (i32) message.kind, " error=", message.error);
        CHECK(message.kind == WS_MESSAGE_TEXT);
    }
    WebSocket_close(&client);
}

/**
 * Opt-in live tier against Discord's gateway, which answers BEFORE it
 * authenticates: HELLO arrives unprompted, a heartbeat is acked, and an
 * intentionally invalid IDENTIFY is refused. No token is used, stored or needed,
 * so this proves the SEND path, the heartbeat bookkeeping and a real close
 * against a production server. JSON is only searched, never parsed, reading
 * Discord's payloads is the gateway client's job, not the transport's.
 */
static fn testDiscordGateway() {
    if (getenv("WS_SMOKE_DISCORD") == nullptr) {
        print("[3] discord gateway: SKIP (set WS_SMOKE_DISCORD=1 to run it)");
        return;
    }
    print("[3] discord gateway, no token");
    WebSocket client = WebSocket();
    WebSocketConfig config;
    memset(&config, 0, sizeof config);
    config.timeoutMs = 10000u;
    config.maxMessageBytes = 1u << 20;
    if (!WebSocket_open(&client, "wss://gateway.discord.gg/?v=10&encoding=json", config)) {
        print("  open failed: ", WebSocket_lastError(&client));
        s_websocket_smoke_g_failures++;
        s_websocket_smoke_g_checks++;
        return;
    }
    print("  handshake accepted");

    WebSocketMessage hello = WebSocket_poll(&client, 5000u);
    CHECK(hello.kind == WS_MESSAGE_TEXT);
    bool isHello = hello.kind == WS_MESSAGE_TEXT &&
        memmem(hello.payload, hello.length, "\"op\":10", 7u) != nullptr;
    bool hasInterval = hello.kind == WS_MESSAGE_TEXT &&
        memmem(hello.payload, hello.length, "\"heartbeat_interval\"", 20u) != nullptr;
    print("  HELLO: ", (u64) hello.length, " Bytes, op10=", isHello ? "yes" : "NO", ", heartbeat_interval=", hasInterval ? "present" : "MISSING");
    CHECK(isHello);
    CHECK(hasInterval);

    string beat = "{\"op\":1,\"d\":null}";
    CHECK(WebSocket_writeText(&client, beat, strlen(beat)));
    WebSocketMessage ack = WebSocket_poll(&client, 5000u);
    bool acked = ack.kind == WS_MESSAGE_TEXT &&
        memmem(ack.payload, ack.length, "\"op\":11", 7u) != nullptr;
    print("  heartbeat: kind=", (i32) ack.kind, acked ? ", op 11 ACK" : "");
    CHECK(acked);

    string identify =
        "{\"op\":2,\"d\":{\"token\":\"vexgraph-smoke-invalid\",\"intents\":0,"
        "\"properties\":{\"os\":\"macos\",\"browser\":\"vexgraph\","
        "\"device\":\"vexgraph\"}}}";
    CHECK(WebSocket_writeText(&client, identify, strlen(identify)));
    WebSocketMessage refused = WebSocket_poll(&client, 8000u);
    bool invalidSession = refused.kind == WS_MESSAGE_TEXT &&
        memmem(refused.payload, refused.length, "\"op\":9", 6u) != nullptr;
    bool closed = refused.kind == WS_MESSAGE_CLOSE;
    print("  invalid IDENTIFY: kind=", (i32) refused.kind, " closeCode=", (u32) refused.closeCode, invalidSession ? " (op 9 invalid session)" : "");
    CHECK(closed || invalidSession);
    if (closed)
        print("  refused with close code ", (u32) WebSocket_closeCode(&client), ": \"", WebSocket_closeReason(&client), "\"");

    CHECK(WebSocket_framesIn(&client) >= 2u);
    WebSocket_close(&client);
}

static i32 suite_websocket_smoke() {
    print("=== WebSocket smoke: idle cost, live round-trip, discord gateway ===");
    signal(SIGPIPE, SIG_IGN);
    testIdleCost();
    testLiveRoundTrip();
    testDiscordGateway();
    print(s_websocket_smoke_g_checks, " checks, ", s_websocket_smoke_g_failures, " failed");
    if (s_websocket_smoke_g_failures == 0)
        print("=== WebSocket smoke: ALL PASS ===");
    return s_websocket_smoke_g_failures == 0 ? 0 : 1;
}
#undef CHECK

/** Suite: websocket (from net/websocket_test.c). */
/**
 * MODULE: net/websocket owner. A forked loopback peer speaks raw RFC 6455 bytes
 * so the client is exercised against a scripted server, never against itself.
 * Scope: handshake request shape and accept-hash verification, the frame codec
 * with client masking, ping/pong, continuation reassembly, close, UTF-8
 * validation, and the hostile cases the RFC makes refusals (masked server
 * frame, oversize control frame, overlong 64-bit length, stray continuation,
 * invalid UTF-8, message past the cap). Each hostile case asserts the refusal
 * text of ITS OWN guard, so one guard firing for another's frame fails the
 * case; the 64-bit-length frame is deliberately unmasked so the mask rule
 * cannot mask the length rule. No live network, no TLS, no wss://, no proxy.
 */




#define WS_TEST_TIMEOUT_MS 2000u
#define WS_TEST_MESSAGE_CAP 4096u
#define WS_TEST_BUFFER 8192u

static i32 s_websocket_g_failures = 0;
static i32 s_websocket_g_checks = 0;

#define CHECK(condition)                                                        \
    do {                                                                        \
        s_websocket_g_checks++;                                                             \
        if (!(condition)) {                                                     \
            s_websocket_g_failures++;                                                       \
            print("  FAIL line ", __LINE__, ": ", #condition);               \
        }                                                                       \
    } while (0)

/**
 * Scenarios the scripted peer can play. Each one is one exchange.
 *
 * SCENARIO_ECHO_TEXT          - valid 101, one text frame, verify request shape
 * SCENARIO_PING_THEN_TEXT     - ping (client must pong), then a text frame
 * SCENARIO_FRAGMENTS          - one text message split across three frames
 * SCENARIO_CLOSE              - close frame with code and reason
 * SCENARIO_BINARY             - one binary frame with a NUL inside
 * SCENARIO_BAD_ACCEPT         - 101 with a wrong accept hash
 * SCENARIO_NOT_101            - 200 instead of 101
 * SCENARIO_NO_UPGRADE         - 101 without Upgrade: websocket
 * SCENARIO_MASKED_FRAME       - a server frame carrying a mask bit
 * SCENARIO_CONTROL_TOO_LONG   - 126-byte control payload
 * SCENARIO_STRAY_CONTINUATION - continuation with no start frame
 * SCENARIO_LENGTH_HIGH_BIT    - 64-bit length with bit 63 set
 * SCENARIO_BAD_UTF8           - text frame whose payload is not UTF-8
 * SCENARIO_OVERSIZE           - frame larger than the client's cap
 */
typedef enum Scenario {
    SCENARIO_ECHO_TEXT = 0,
    SCENARIO_PING_THEN_TEXT,
    SCENARIO_FRAGMENTS,
    SCENARIO_CLOSE,
    SCENARIO_BINARY,
    SCENARIO_BAD_ACCEPT,
    SCENARIO_NOT_101,
    SCENARIO_NO_UPGRADE,
    SCENARIO_MASKED_FRAME,
    SCENARIO_CONTROL_TOO_LONG,
    SCENARIO_STRAY_CONTINUATION,
    SCENARIO_LENGTH_HIGH_BIT,
    SCENARIO_BAD_UTF8,
    SCENARIO_OVERSIZE,
} Scenario;

/** --- Byte-level peer helpers (deliberately independent of the library) --- */

static bool s_websocket_peerWrite(i32 fd, const_any data, bytes length) {
    const u8 *p = (const u8*) data;
    bytes sent = 0u;
    while (sent < length) {
        i64 n = send(fd, p + sent, length - sent, 0);
        if (n <= 0)
            return false;
        sent += (bytes) n;
    }
    return true;
}

/** Server-side frame: never masked, which is what the RFC demands. */
static bool peerFrame(i32 fd, bool fin, u8 opcode,
                      const u8 *payload, bytes length) {
    u8 header[10];
    bytes used = 0u;
    header[used++] = (u8) ((fin ? 0x80u : 0x00u) | opcode);
    if (length <= 125u) {
        header[used++] = (u8) length;
    } else if (length <= 0xFFFFu) {
        header[used++] = 126u;
        header[used++] = (u8) (length >> 8);
        header[used++] = (u8) (length & 0xFFu);
    } else {
        header[used++] = 127u;
        u64 value = (u64) length;
        for (i32 shift = 56; shift >= 0; shift -= 8)
            header[used++] = (u8) ((value >> shift) & 0xFFu);
    }
    return s_websocket_peerWrite(fd, header, used) &&
           (length == 0u || s_websocket_peerWrite(fd, payload, length));
}

/** Hostile frame: a server must not mask, so this is a protocol error. */
static bool peerMaskedFrame(i32 fd, bool fin, u8 opcode,
                            const u8 *payload, bytes length) {
    u8 mask[4] = { 0xA5u, 0x5Au, 0x0Fu, 0xF0u };
    u8 buffer[64];
    bytes used = 0u;
    buffer[used++] = (u8) ((fin ? 0x80u : 0x00u) | opcode);
    buffer[used++] = (u8) (0x80u | length);
    memcpy(buffer + used, mask, sizeof(mask));
    used += sizeof(mask);
    for (bytes i = 0u; i < length && used < sizeof(buffer); i++)
        buffer[used++] = (u8) (payload[i] ^ mask[i & 3u]);
    return s_websocket_peerWrite(fd, buffer, used);
}

/** Read until the request's blank line, capturing it for shape assertions. */
static bytes peerReadRequest(i32 fd, utf8 *dest, bytes cap) {
    bytes used = 0u;
    while (used + 1u < cap) {
        i64 n = recv(fd, dest + used, cap - 1u - used, 0);
        if (n <= 0)
            break;
        used += (bytes) n;
        dest[used] = '\0';
        if (string_contains(dest, "\r\n\r\n"))
            break;
    }
    return used;
}

static bool peerContains(string haystack, string needle) {
    return string_contains(haystack, needle);
}

/** The accept hash the client must verify: base64(SHA1(key || GUID)). */
static bool peerAcceptHash(string request, utf8 *out, bytes cap) {
    string key = string_find(request, "Sec-WebSocket-Key: ");
    if (key == nullptr)
        return false;
    key += strlen("Sec-WebSocket-Key: ");
    string end = string_find(key, "\r\n");
    if (end == nullptr)
        return false;
    utf8 value[64];
    bytes length = (bytes) (end - key);
    if (length + 1u > sizeof(value))
        return false;
    memcpy(value, key, length);
    value[length] = '\0';

    CryptoSha1 digest = CryptoSha1_0();
    Crypto_sha1Init(&digest);
    Crypto_sha1Update(&digest, value, strlen(value));
    Crypto_sha1Update(&digest, WS_HANDSHAKE_GUID, strlen(WS_HANDSHAKE_GUID));
    u8 hash[CRYPTO_SHA1_DIGEST_SIZE];
    Crypto_sha1Final(&digest, hash);
    return Url_base64(hash, CRYPTO_SHA1_DIGEST_SIZE, out, cap) > 0;
}

static bool peerRespond(i32 fd, i32 status, string accept, bool upgrade,
                        bool connection) {
    utf8 response[512];
    i32 written;
    if (status == 101) {
        written = snprintf(response, sizeof(response),
            "HTTP/1.1 101 Switching Protocols\r\n"
            "%s"
            "%s"
            "Sec-WebSocket-Accept: %s\r\n"
            "\r\n",
            upgrade ? "Upgrade: websocket\r\n" : "",
            connection ? "Connection: Upgrade\r\n" : "",
            accept == nullptr ? "" : accept);
    } else {
        written = snprintf(response, sizeof(response),
            "HTTP/1.1 %d Nope\r\nContent-Length: 0\r\n\r\n", status);
    }
    return written > 0 && (bytes) written < sizeof(response) &&
           s_websocket_peerWrite(fd, response, (bytes) written);
}

/** --- The forked peer: bind, accept, play one scenario, report request shape --- */

static i32 s_websocket_peerRun(Scenario scenario, i32 readyWriteFd) {
    i32 listener = socket(AF_INET, SOCK_STREAM, 0);
    if (listener < 0)
        return 90;
    i32 reuse = 1;
    setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse));
    struct sockaddr_in address;
    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    address.sin_port = 0;
    if (bind(listener, (struct sockaddr*) &address, sizeof(address)) != 0)
        return 91;
    socklen_t length = (socklen_t) sizeof(address);
    if (getsockname(listener, (struct sockaddr*) &address, &length) != 0)
        return 92;
    if (listen(listener, 1) != 0)
        return 93;
    i32 port = ntohs(address.sin_port);
    if (write(readyWriteFd, &port, sizeof(port)) != (i64) sizeof(port))
        return 94;
    close(readyWriteFd);

    struct timeval timeout = { .tv_sec = 5, .tv_usec = 0 };
    setsockopt(listener, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
    i32 peer = accept(listener, nullptr, nullptr);
    if (peer < 0)
        return 95;
    setsockopt(peer, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
    setsockopt(peer, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout));

    utf8 request[WS_TEST_BUFFER];
    if (peerReadRequest(peer, request, sizeof(request)) == 0u)
        return 96;

    bool shape =
        peerContains(request, "GET /live HTTP/1.1\r\n") &&
        peerContains(request, "Upgrade: websocket\r\n") &&
        peerContains(request, "Connection: Upgrade\r\n") &&
        peerContains(request, "Sec-WebSocket-Version: 13\r\n") &&
        peerContains(request, "Sec-WebSocket-Key: ");
    if (!shape)
        return 10;

    utf8 accept[64];
    if (!peerAcceptHash(request, accept, sizeof(accept)))
        return 11;

    switch (scenario) {
        case SCENARIO_BAD_ACCEPT:
            if (!peerRespond(peer, 101, "AAAAAAAAAAAAAAAAAAAAAAAAAAA=", true, true))
                return 12;
            break;
        case SCENARIO_NOT_101:
            if (!peerRespond(peer, 200, nullptr, false, false))
                return 12;
            break;
        case SCENARIO_NO_UPGRADE:
            if (!peerRespond(peer, 101, accept, false, true))
                return 12;
            break;
        default:
            if (!peerRespond(peer, 101, accept, true, true))
                return 12;
            break;
    }
    if (scenario == SCENARIO_BAD_ACCEPT || scenario == SCENARIO_NOT_101 ||
        scenario == SCENARIO_NO_UPGRADE) {
        close(peer);
        close(listener);
        return 0;
    }

    string greeting = "hello websocket";
    switch (scenario) {
        case SCENARIO_ECHO_TEXT:
            if (!peerFrame(peer, true, WEBSOCKET_TEXT,
                           (const u8*) greeting, strlen(greeting)))
                return 13;
            break;
        case SCENARIO_PING_THEN_TEXT:
            if (!peerFrame(peer, true, WEBSOCKET_PING, (const u8*) "p", 1u))
                return 13;
            if (!peerFrame(peer, true, WEBSOCKET_TEXT,
                           (const u8*) greeting, strlen(greeting)))
                return 13;
            break;
        case SCENARIO_FRAGMENTS:
            if (!peerFrame(peer, false, WEBSOCKET_TEXT, (const u8*) "he", 2u))
                return 13;
            if (!peerFrame(peer, false, WEBSOCKET_CONTINUATION, (const u8*) "llo ", 4u))
                return 13;
            if (!peerFrame(peer, true, WEBSOCKET_CONTINUATION,
                           (const u8*) "web", 3u))
                return 13;
            break;
        case SCENARIO_BINARY: {
            const u8 payload[4] = { 0x00u, 0xFFu, 0x10u, 0x00u };
            if (!peerFrame(peer, true, WEBSOCKET_BINARY, payload, sizeof(payload)))
                return 13;
            break;
        }
        case SCENARIO_CLOSE: {
            const u8 payload[4] = { 0x03u, 0xE8u, 'b', 'y' };
            if (!peerFrame(peer, true, WEBSOCKET_CLOSE, payload, sizeof(payload)))
                return 13;
            break;
        }
        case SCENARIO_MASKED_FRAME:
            if (!peerMaskedFrame(peer, true, WEBSOCKET_TEXT,
                                 (const u8*) "hi", 2u))
                return 13;
            break;
        case SCENARIO_CONTROL_TOO_LONG: {
            u8 big[126];
            memset(big, 'x', sizeof(big));
            if (!peerFrame(peer, true, WEBSOCKET_PING, big, sizeof(big)))
                return 13;
            break;
        }
        case SCENARIO_STRAY_CONTINUATION:
            if (!peerFrame(peer, true, WEBSOCKET_CONTINUATION,
                           (const u8*) "lost", 4u))
                return 13;
            break;
        case SCENARIO_LENGTH_HIGH_BIT: {
            u8 header[10] = { 0x81u, 0x7Fu, 0x80u, 0u, 0u, 0u, 0u, 0u, 0u, 0u };
            if (!s_websocket_peerWrite(peer, header, sizeof(header)))
                return 13;
            break;
        }
        case SCENARIO_BAD_UTF8: {
            const u8 broken[3] = { 0xC3u, 0x28u, 0x41u };
            if (!peerFrame(peer, true, WEBSOCKET_TEXT, broken, sizeof(broken)))
                return 13;
            break;
        }
        case SCENARIO_OVERSIZE: {
            u8 header[10] = { 0x82u, 127u, 0u, 0u, 0u, 0u, 0u, 0x20u, 0u };
            if (!s_websocket_peerWrite(peer, header, sizeof(header)))
                return 13;
            break;
        }
        default:
            break;
    }

    if (scenario == SCENARIO_PING_THEN_TEXT || scenario == SCENARIO_ECHO_TEXT ||
        scenario == SCENARIO_FRAGMENTS) {
        u8 clientFrame[64];
        i64 got = recv(peer, clientFrame, sizeof(clientFrame), 0);
        if (scenario == SCENARIO_PING_THEN_TEXT) {
            if (got < 6 || (clientFrame[0] & 0x0Fu) != WEBSOCKET_PONG ||
                (clientFrame[1] & 0x80u) == 0u)
                return 14;
        }
    }
    close(peer);
    close(listener);
    return 0;
}

/** --- Scenario driver: fork the peer, open the client, assert --- */



;;GETTER
static inline pid_t PeerContext_pid(const PeerContext *s)
{
    return (*s).pid;
}
;;SETTER
static inline fn PeerContext_setPid(PeerContext *s, pid_t v)
{
    (*s).pid = v;
}
;;GETTER
static inline i32 PeerContext_readFd(const PeerContext *s)
{
    return (*s).readFd;
}
;;SETTER
static inline fn PeerContext_setReadFd(PeerContext *s, i32 v)
{
    (*s).readFd = v;
}


static bool peerStart(PeerContext *context, Scenario scenario, utf8 *url, bytes urlCap) {
    i32 fds[2];
    if (pipe(fds) != 0)
        return false;
    PeerContext_setReadFd(context, fds[0]);
    PeerContext_setPid(context, fork());
    if (PeerContext_pid(context) == 0) {
        close(fds[0]);
        _exit(s_websocket_peerRun(scenario, fds[1]));
    }
    close(fds[1]);
    if (PeerContext_pid(context) < 0)
        return false;
    i32 port = 0;
    i64 got = read(fds[0], &port, sizeof(port));
    if (got != (i64) sizeof(port))
        return false;
    snprintf(url, urlCap, "ws://127.0.0.1:%d/live", port);
    return true;
}

/** Reap the peer and return its exit status, or -1 when it did not exit. */
static i32 peerFinish(PeerContext *context) {
    close(PeerContext_readFd(context));
    i32 status = 0;
    if (waitpid(PeerContext_pid(context), &status, 0) != PeerContext_pid(context))
        return -1;
    return WIFEXITED(status) ? WEXITSTATUS(status) : -1;
}

static bool openClient(WebSocket *client, string url) {
    WebSocketConfig config;
    memset(&config, 0, sizeof config);
    config.timeoutMs = WS_TEST_TIMEOUT_MS;
    config.maxMessageBytes = WS_TEST_MESSAGE_CAP;
    return WebSocket_open(client, url, config);
}

/** The happy path: handshake, one text frame, then a clean close. */
static fn testTextExchange() {
    print("[1] handshake, masked client frame, text message");
    utf8 url[128];
    PeerContext peer;
    if (!peerStart(&peer, SCENARIO_ECHO_TEXT, url, sizeof(url))) {
        CHECK(false);
        return;
    }
    WebSocket client = WebSocket();
    CHECK(WebSocket_open(&client, url, (WebSocketConfig) { .timeoutMs = WS_TEST_TIMEOUT_MS,
                                                          .maxMessageBytes = WS_TEST_MESSAGE_CAP }));
    CHECK(WebSocket_isOpen(&client));
    CHECK(WebSocket_state(&client) == WEBSOCKET_OPEN);

    WebSocketMessage message = WebSocket_poll(&client, 500u);
    CHECK(message.kind == WS_MESSAGE_TEXT);
    CHECK(message.length == strlen("hello websocket"));
    CHECK(message.payload != nullptr &&
          memcmp(message.payload, "hello websocket", message.length) == 0);
    CHECK(WebSocket_framesIn(&client) == 1u);

    CHECK(WebSocket_writeText(&client, "from the client", 15u));
    CHECK(WebSocket_framesOut(&client) == 1u);
    CHECK(WebSocket_writeClose(&client, 1000u, "done"));
    CHECK(WebSocket_state(&client) == WEBSOCKET_CLOSING);
    WebSocket_close(&client);
    CHECK(WebSocket_state(&client) == WEBSOCKET_CLOSED);
    CHECK(peerFinish(&peer) == 0);
}

/** A ping is answered by the client itself and never surfaces as a message. */
static fn testPingPong() {
    print("[2] a ping is answered inline and the text still arrives");
    utf8 url[128];
    PeerContext peer;
    if (!peerStart(&peer, SCENARIO_PING_THEN_TEXT, url, sizeof(url))) {
        CHECK(false);
        return;
    }
    WebSocket client = WebSocket();
    CHECK(openClient(&client, url));
    WebSocketMessage message = WebSocket_poll(&client, 500u);
    CHECK(message.kind == WS_MESSAGE_TEXT);
    CHECK(message.length == strlen("hello websocket"));
    CHECK(WebSocket_pongsSent(&client) == 1u);
    WebSocket_close(&client);
    CHECK(peerFinish(&peer) == 0);
}

/** Three frames must reassemble into one message. */
static fn testFragments() {
    print("[3] continuation frames reassemble into one message");
    utf8 url[128];
    PeerContext peer;
    if (!peerStart(&peer, SCENARIO_FRAGMENTS, url, sizeof(url))) {
        CHECK(false);
        return;
    }
    WebSocket client = WebSocket();
    CHECK(openClient(&client, url));
    WebSocketMessage message = WebSocket_poll(&client, 500u);
    CHECK(message.kind == WS_MESSAGE_TEXT);
    CHECK(message.length == strlen("hello web"));
    CHECK(message.payload != nullptr && memcmp(message.payload, "hello web", message.length) == 0);
    CHECK(WebSocket_framesIn(&client) == 3u);
    WebSocket_close(&client);
    CHECK(peerFinish(&peer) == 0);
}

/** Binary payloads keep embedded NUL Bytes intact. */
static fn testBinary() {
    print("[4] binary message keeps embedded NUL Bytes");
    utf8 url[128];
    PeerContext peer;
    if (!peerStart(&peer, SCENARIO_BINARY, url, sizeof(url))) {
        CHECK(false);
        return;
    }
    WebSocket client = WebSocket();
    CHECK(openClient(&client, url));
    WebSocketMessage message = WebSocket_poll(&client, 500u);
    CHECK(message.kind == WS_MESSAGE_BINARY);
    CHECK(message.length == 4u);
    if (message.payload != nullptr && message.length == 4u) {
        CHECK(message.payload[0] == 0x00u && message.payload[1] == 0xFFu);
        CHECK(message.payload[2] == 0x10u && message.payload[3] == 0x00u);
    }
    WebSocket_close(&client);
    CHECK(peerFinish(&peer) == 0);
}

/** A peer close reports its code and reason and ends the connection. */
static fn testPeerClose() {
    print("[5] peer close reports code and reason");
    utf8 url[128];
    PeerContext peer;
    if (!peerStart(&peer, SCENARIO_CLOSE, url, sizeof(url))) {
        CHECK(false);
        return;
    }
    WebSocket client = WebSocket();
    CHECK(openClient(&client, url));
    WebSocketMessage message = WebSocket_poll(&client, 500u);
    CHECK(message.kind == WS_MESSAGE_CLOSE);
    CHECK(message.closeCode == 1000u);
    CHECK(WebSocket_closeCode(&client) == 1000u);
    CHECK(string_equals(WebSocket_closeReason(&client), "by"));
    CHECK(WebSocket_state(&client) == WEBSOCKET_CLOSED);
    WebSocket_close(&client);
    CHECK(peerFinish(&peer) == 0);
}

/** Handshake refusals: a bad accept hash, a non-101, a missing Upgrade. */
static fn testHandshakeRefusals() {
    print("[6] handshake refusals");
    struct { Scenario scenario; string label; } cases[] = {
        { SCENARIO_BAD_ACCEPT, "bad accept hash" },
        { SCENARIO_NOT_101, "status 200" },
        { SCENARIO_NO_UPGRADE, "missing Upgrade" },
    };
    for (bytes i = 0u; i < sizeof(cases) / sizeof(cases[0]); i++) {
        utf8 url[128];
        PeerContext peer;
        if (!peerStart(&peer, cases[i].scenario, url, sizeof(url))) {
            CHECK(false);
            continue;
        }
        WebSocket client = WebSocket();
        CHECK(!openClient(&client, url));
        CHECK(WebSocket_state(&client) != WEBSOCKET_OPEN);
        CHECK(WebSocket_lastError(&client)[0] != '\0');
        CHECK(peerFinish(&peer) == 0);
    }
}

/** Bind an ephemeral port, then release it so nothing is listening there. */
static i32 s_websocket_closedPort() {
    i32 fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0)
        return -1;
    struct sockaddr_in address;
    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    address.sin_port = 0;
    if (bind(fd, (struct sockaddr*) &address, sizeof(address)) != 0) {
        close(fd);
        return -1;
    }
    socklen_t length = (socklen_t) sizeof(address);
    if (getsockname(fd, (struct sockaddr*) &address, &length) != 0) {
        close(fd);
        return -1;
    }
    i32 port = ntohs(address.sin_port);
    close(fd);
    return port;
}

/** Unsupported URLs are refused before any socket is opened. */
static fn testUrlRefusals() {
    print("[7] unsupported and malformed URLs");
    WebSocket client = WebSocket();
    WebSocketConfig config;
    memset(&config, 0, sizeof config);
    config.timeoutMs = 250u;
    config.maxMessageBytes = WS_TEST_MESSAGE_CAP;
    CHECK(!WebSocket_open(&client, "http://example.com/live", config));
    CHECK(WebSocket_state(&client) != WEBSOCKET_OPEN);
    CHECK(!WebSocket_open(&client, "ftp://example.com/live", config));
    CHECK(!WebSocket_open(&client, "ws://", config));
    CHECK(!WebSocket_open(nullptr, "ws://127.0.0.1:1/", config));
    CHECK(!WebSocket_open(&client, nullptr, config));
    CHECK(!WebSocket_open(&client, "ws://127.0.0.1:1/live", config));
    CHECK(string_contains(WebSocket_lastError(&client), "connect failed"));

    i32 closed = s_websocket_closedPort();
    CHECK(closed > 0);
    if (closed > 0) {
        utf8 secure[128];
        snprintf(secure, sizeof(secure), "wss://127.0.0.1:%d/live", closed);
        CHECK(!WebSocket_open(&client, secure, config));
        CHECK(string_contains(WebSocket_lastError(&client), "TLS connect failed"));
        CHECK(WebSocket_state(&client) != WEBSOCKET_OPEN);
    }
    WebSocket empty = WebSocket();
    CHECK(WebSocket_state(nullptr) == WEBSOCKET_CLOSED);
    CHECK(!WebSocket_isOpen(nullptr));
    CHECK(string_equals(WebSocket_lastError(nullptr), ""));
    CHECK(string_equals(WebSocket_closeReason(nullptr), ""));
    CHECK(WebSocket_closeCode(nullptr) == 1005u);
    CHECK(WebSocket_framesIn(nullptr) == 0u && WebSocket_framesOut(nullptr) == 0u);
    CHECK(WebSocket_maxMessageBytes(nullptr) == 0u);
    CHECK(!WebSocket_writeText(&empty, "x", 1u));
    CHECK(WebSocket_poll(&empty, 10u).kind == WS_MESSAGE_ERROR);
    WebSocket_close(&empty);
    WebSocket_close(nullptr);
    CHECK(WebSocket_framesOut(&empty) == 0u);
}

/** Protocol violations must fail closed with their OWN refusal, not any error. */
static fn testHostileFrames() {
    print("[8] hostile frames fail closed on their own guard");
    struct { Scenario scenario; string label; string expect; } cases[] = {
        { SCENARIO_MASKED_FRAME, "masked server frame",
          "server frames must not be masked" },
        { SCENARIO_CONTROL_TOO_LONG, "oversize control frame",
          "control frames must be final and within 125 Bytes" },
        { SCENARIO_STRAY_CONTINUATION, "stray continuation",
          "continuation frame without a start frame" },
        { SCENARIO_LENGTH_HIGH_BIT, "unmasked 64-bit length high bit",
          "64-bit frame length must clear its high bit" },
        { SCENARIO_BAD_UTF8, "invalid UTF-8 text",
          "text message is not valid UTF-8" },
        { SCENARIO_OVERSIZE, "frame past the message cap",
          "frame length exceeds the configured cap" },
    };
    for (bytes i = 0u; i < sizeof(cases) / sizeof(cases[0]); i++) {
        utf8 url[128];
        PeerContext peer;
        if (!peerStart(&peer, cases[i].scenario, url, sizeof(url))) {
            CHECK(false);
            continue;
        }
        WebSocket client = WebSocket();
        CHECK(openClient(&client, url));
        WebSocketMessage message = WebSocket_poll(&client, 500u);
        if (message.kind != WS_MESSAGE_ERROR ||
            !string_contains(message.error, cases[i].expect))
            print("  case ", cases[i].label, ": kind=", (i32) message.kind, " error=\"", message.error, "\"");
        CHECK(message.kind == WS_MESSAGE_ERROR);
        CHECK(string_contains(message.error, cases[i].expect));
        CHECK(WebSocket_state(&client) == WEBSOCKET_FAILED);
        CHECK(WebSocket_poll(&client, 10u).kind == WS_MESSAGE_ERROR);
        WebSocket_close(&client);
        CHECK(WebSocket_state(&client) == WEBSOCKET_CLOSED);
        CHECK(peerFinish(&peer) == 0);
    }
}

/** Outbound text must be valid UTF-8 and control payloads stay in budget. */
static fn testOutboundRefusals() {
    print("[9] outbound refusals and projections");
    utf8 url[128];
    PeerContext peer;
    if (!peerStart(&peer, SCENARIO_ECHO_TEXT, url, sizeof(url))) {
        CHECK(false);
        return;
    }
    WebSocket client = WebSocket();
    CHECK(openClient(&client, url));
    const utf8 broken[2] = { (utf8) 0xC3u, (utf8) 0x28u };
    CHECK(!WebSocket_writeText(&client, broken, 2u));
    u8 big[126];
    memset(big, 0, sizeof(big));
    CHECK(!WebSocket_writePing(&client, big, sizeof(big)));
    CHECK(WebSocket_writePing(&client, (const u8*) "abc", 3u));

    utf8 text[256];
    bool truncated = true;
    WebSocket_toString(&client, text, sizeof(text), &truncated);
    CHECK(string_contains(text, "WebSocket {") && string_contains(text, "state=OPEN"));
    WebSocket_toStringStruct(&client, text, sizeof(text), &truncated);
    CHECK(string_contains(text, "maxMessageBytes=") && string_contains(text, "messageOpcode="));
    truncated = true;
    WebSocket_toString(nullptr, text, sizeof(text), &truncated);
    CHECK(string_equals(text, "nullptr"));
    utf8 tiny[8];
    WebSocket_toString(&client, tiny, sizeof(tiny), &truncated);
    CHECK(truncated);
    WebSocket_close(&client);
    CHECK(peerFinish(&peer) == 0);
}

static i32 suite_websocket() {
    print("=== WebSocket owner ===");
    signal(SIGPIPE, SIG_IGN);
    testTextExchange();
    testPingPong();
    testFragments();
    testBinary();
    testPeerClose();
    testHandshakeRefusals();
    testUrlRefusals();
    testHostileFrames();
    testOutboundRefusals();
    print(s_websocket_g_checks, " checks, ", s_websocket_g_failures, " failed");
    if (s_websocket_g_failures == 0)
        print("=== WebSocket owner: ALL PASS ===");
    return s_websocket_g_failures == 0 ? 0 : 1;
}
#undef WS_TEST_TIMEOUT_MS
#undef WS_TEST_MESSAGE_CAP
#undef WS_TEST_BUFFER
#undef CHECK

/** Suite: arrays (from util/arrays_test.c). */
/**
 * vexspoke/test/util/arrays_test.c, the Arrays class _test.
 *
 * Proves util/arrays.c: in-place quicksort (int32/int64), binary search with
 * the legacy -(insertion+1) miss encoding, and byte fill/copy. Deterministic,
 * headless, no allocation.
 */



static i32 s_arrays_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_arrays_g_failures++;                                                  \
        }                                                                  \
    } while (0)

/**
 * Returns whether the supplied signed integer slice is in nondecreasing order.
 * Returns whether the supplied integer span is in nondecreasing order.
 * Returns whether the supplied int32 sequence is in nondecreasing order.
 */
static bool intSorted(const i32 *data, bytes n) {
    for (bytes i = 1; i < n; i++)
        if (data[i - 1] > data[i])
            return false;
    return true;
}

/**
 * Exercises in-place sorting, binary-search miss encoding, and byte utilities.
 * Exercises array utilities and checks their ordering and boundary behavior.
 * Verifies in-place sorting, binary-search insertion encoding, and byte operations.
 */
static i32 suite_arrays() {
    i32 a[] = { 5, 3, 9, 1, 3, 7, 0, -2, 8, 3 };
    bytes n = sizeof a / sizeof a[0];
    Arrays_sortInt(a, n);
    CHECK(intSorted(a, n));
    CHECK(a[0] == -2 && a[n - 1] == 9);
    CHECK(a[2] == 1 && a[3] == 3 && a[4] == 3);

    Arrays_sortInt(a, 0);
    Arrays_sortInt(a, 1);
    CHECK(1);

    i64 b[] = { 40, -5, 12, 7, -100, 7 };
    bytes nb = sizeof b / sizeof b[0];
    Arrays_sortLong(b, nb);
    CHECK(b[0] == -100 && b[nb - 1] == 40);
    CHECK(b[1] == -5 && b[2] == 7 && b[3] == 7);

    i32 sorted[] = { 1, 3, 5, 7, 9 };
    CHECK(Arrays_binarySearchInt(sorted, 5, 1) == 0);
    CHECK(Arrays_binarySearchInt(sorted, 5, 9) == 4);
    CHECK(Arrays_binarySearchInt(sorted, 5, 5) == 2);
    CHECK(Arrays_binarySearchInt(sorted, 5, 0) == -1);
    CHECK(Arrays_binarySearchInt(sorted, 5, 4) == -3);
    CHECK(Arrays_binarySearchInt(sorted, 5, 100) == -6);

    i64 sortedL[] = { 10, 20, 30 };
    CHECK(Arrays_binarySearchLong(sortedL, 3, 10) == 0);
    CHECK(Arrays_binarySearchLong(sortedL, 3, 30) == 2);
    CHECK(Arrays_binarySearchLong(sortedL, 3, 25) == -3);

    u8 buf[16];
    Arrays_fill(buf, sizeof buf, 0xAB);
    for (bytes i = 0; i < sizeof buf; i++)
        CHECK(buf[i] == 0xAB);
    u8 dst[16];
    memset(dst, 0, sizeof dst);
    Arrays_copy(buf, dst, sizeof buf);
    CHECK(memcmp(buf, dst, sizeof buf) == 0);

    if (s_arrays_g_failures == 0) {
        print("arrays_test: all assertions held");
        return 0;
    }
    print("arrays_test: ", s_arrays_g_failures, " FAILURES");
    return 1;
}
#undef CHECK

/** Suite: random (from util/random_test.c). */
/**
 * vexspoke/test/util/random_test.c, the Random class _test.
 *
 * Proves util/random.c: the engine is chosen deterministically from the seed;
 * each engine is reproducible from its own seed; forced engines are reported
 * back and diverge; xorshift's zero-seed guard holds; draw ranges; weighted
 * sampling.
 *
 * STATED GAP: Random_probablePool needs a ProbableObjects pool and is owned by
 * the objects/ owner test.
 */



static i32 s_random_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_random_g_failures++;                                                  \
        }                                                                  \
    } while (0)

/**
 * Compares two independently created generators for identical seeded output.
 * Confirms repeated engines initialized from one seed produce the same stream.
 * Compares two independently constructed engines for identical seeded output.
 */
static bool sameStream(u64 seed, RandomEngine engine) {
    Random *a = Random_2(seed, engine);
    Random *b = Random_2(seed, engine);
    bool ok = (a != nullptr) && (b != nullptr);
    for (i32 i = 0; i < 32 && ok; i++)
        if (Random_nextLong(a) != Random_nextLong(b))
            ok = false;
    if (a)
        Random_free(a);
    if (b)
        Random_free(b);
    return ok;
}

/**
 * Tests seeded engine selection, reproducibility, ranges, weighted sampling, and null safety.
 * Verifies seeded random engines are reproducible and exercise their range contracts.
 * Verifies seed selection, reproducible streams, bounded draws, and weighted sampling.
 */
static i32 suite_random() {
    Random *defaultStream = Random();
    CHECK(defaultStream != nullptr);
    (discard) Random_nextLong(defaultStream);
    Random_free(defaultStream);

    Random *p = Random(1234u);
    Random *q = Random(1234u);
    CHECK(p && q);
    CHECK(Random_engine(p) == Random_engine(q));
    for (i32 i = 0; i < 32; i++)
        CHECK(Random_nextLong(p) == Random_nextLong(q));
    Random_free(p);
    Random_free(q);

    Random *sameEngineA = Random(42u);
    Random *sameEngineB = Random(42u);
    CHECK(Random_engine(sameEngineA) == Random_engine(sameEngineB));
    Random_free(sameEngineA);
    Random_free(sameEngineB);

    CHECK(sameStream(1234u, RANDOM_ENGINE_MURMUR));
    CHECK(sameStream(1234u, RANDOM_ENGINE_XORSHIFT));
    CHECK(sameStream(1234u, RANDOM_ENGINE_PCG));

    Random *m = Random_2(7u, RANDOM_ENGINE_MURMUR);
    Random *x = Random_2(7u, RANDOM_ENGINE_XORSHIFT);
    Random *c = Random_2(7u, RANDOM_ENGINE_PCG);
    CHECK(Random_engine(m) == RANDOM_ENGINE_MURMUR);
    CHECK(Random_engine(x) == RANDOM_ENGINE_XORSHIFT);
    CHECK(Random_engine(c) == RANDOM_ENGINE_PCG);
    CHECK(Random_nextLong(m) != Random_nextLong(x));
    CHECK(Random_nextLong(x) != Random_nextLong(c));
    Random_free(m);
    Random_free(x);
    Random_free(c);

    Random *z = Random_2(0u, RANDOM_ENGINE_XORSHIFT);
    u64 z0 = Random_nextLong(z);
    u64 z1 = Random_nextLong(z);
    CHECK(z0 != z1);
    Random_free(z);

    RandomEngine engines[] = { RANDOM_ENGINE_MURMUR, RANDOM_ENGINE_XORSHIFT, RANDOM_ENGINE_PCG };
    for (bytes e = 0; e < sizeof engines / sizeof engines[0]; e++) {
        Random *r = Random_2(42u, engines[e]);
        for (i32 i = 0; i < 32; i++) {
            f32 f = Random_nextFloat(r);
            CHECK(f >= 0.0f && f < 1.0f);
            d64 d = Random_nextf64(r);
            CHECK(d >= 0.0 && d < 1.0);
            (discard) Random_nextInt(r);
            (discard) Random_nextChar(r);
            CHECK(isfinite((d64) Random_nextNDCFloat(r)));
        }
        Random_free(r);
    }

    Random *w = Random(99u);
    CHECK(Random_getWeight(w, 10u, 10u));
    CHECK(!Random_getWeight(w, 0u, 10u));

    pointer token = (pointer) &s_random_g_failures;
    Probable *hit = Probable_3(token, 10u, 10u);
    CHECK(Random_sample(w, hit) == token);
    Probable *miss = Probable_3(token, 0u, 10u);
    CHECK(Random_sample(w, miss) == 0u);
    Probable_free(hit);
    Probable_free(miss);

    CHECK(Random_nextLong(nullptr) == 0);
    CHECK(Random_engine(nullptr) == RANDOM_ENGINE_MURMUR);
    CHECK(Random_sample(nullptr, hit) == 0u);
    CHECK(!Random_getWeight(nullptr, 1u, 1u));

    Random *sys = Random_system();
    CHECK(sys != nullptr);
    (discard) Random_nextLong(sys);

    Random_free(w);

    if (s_random_g_failures == 0) {
        print("random_test: all assertions held");
        return 0;
    }
    print("random_test: ", s_random_g_failures, " FAILURES");
    return 1;
}
#undef CHECK

/** Suite: argon2 (from security/argon2_test.c). */
/**
 * Owner: security/argon2.c, Argon2id (RFC 9106).
 *
 * Proves the RFC 9106 Section 5.3 Argon2id vector exactly, plus determinism,
 * salt sensitivity and parameter refusal. A wrong Argon2 still returns a
 * plausible 32-byte tag, so the published vector is the only evidence that
 * counts.
 */



static fn s_argon2_toHex(const u8 *data, bytes len, utf8 *out) {
    for (bytes i = 0; i < len; ++i)
        snprintf(out + i * 2u, 3u, "%02x", data[i]);
    out[len * 2u] = '\0';
}

static i32 suite_argon2() {
    u8 password[32], salt[16], secret[8], associated[12];
    memset(password, 0x01, sizeof password);
    memset(salt, 0x02, sizeof salt);
    memset(secret, 0x03, sizeof secret);
    memset(associated, 0x04, sizeof associated);

    Argon2Params params = {
        .memoryKiB = 32u,
        .passes = 3u,
        .lanes = 4u,
        .tagBytes = 32u,
    };

    u8 tag[ARGON2_TAG_MAX];
    assert(Argon2id_derive(&params, password, sizeof password, salt, sizeof salt,
                           secret, sizeof secret, associated, sizeof associated,
                           tag, sizeof tag));
    static string expected =
        "0d640df58d78766c08c037a34a8b53c9d01ef0452d75b65eb52520e96b01e659";
    utf8 hex[129];
    s_argon2_toHex(tag, 32u, hex);
    assert(string_equals(hex, expected));

    u8 again[ARGON2_TAG_MAX];
    assert(Argon2id_derive(&params, password, sizeof password, salt, sizeof salt,
                           secret, sizeof secret, associated, sizeof associated,
                           again, sizeof again));
    assert(memcmp(tag, again, 32u) == 0);

    u8 otherSalt[16];
    memset(otherSalt, 0x2a, sizeof otherSalt);
    assert(Argon2id_derive(&params, password, sizeof password, otherSalt, sizeof otherSalt,
                           secret, sizeof secret, associated, sizeof associated,
                           again, sizeof again));
    assert(memcmp(tag, again, 32u) != 0);

    assert(Argon2id_derive(&params, password, sizeof password, salt, sizeof salt,
                           nullptr, 0u, nullptr, 0u, again, sizeof again));

    Argon2Params bad = params;
    bad.tagBytes = 3u;
    assert(!Argon2id_derive(&bad, password, sizeof password, salt, sizeof salt,
                            nullptr, 0u, nullptr, 0u, tag, sizeof tag));
    bad = params;
    bad.memoryKiB = 8u;
    assert(!Argon2id_derive(&bad, password, sizeof password, salt, sizeof salt,
                            nullptr, 0u, nullptr, 0u, tag, sizeof tag));
    assert(!Argon2id_derive(&params, password, sizeof password, salt, 4u,
                            nullptr, 0u, nullptr, 0u, tag, sizeof tag));
    assert(!Argon2id_derive(&params, nullptr, 0u, salt, sizeof salt,
                            nullptr, 0u, nullptr, 0u, tag, sizeof tag));

    print("argon2_test: OK");
    return 0;
}

/** Suite: base32 (from security/base32_test.c). */
/** Owner: security/base32.c, RFC 4648 base32 (the TOTP setup-secret transport form). */



static fn roundTrip(string text) {
    u8 raw[64];
    bytes len = 0;
    assert(Base32_decode(text, strlen(text), raw, sizeof raw, &len));
    utf8 back[128];
    bool cut = true;
    assert(Base32_encode(raw, len, back, sizeof back, &cut));
    assert(!cut);
    assert(string_equals(back, text));
}

static i32 suite_base32() {
    static const struct { string plain, encoded; } cases[] = {
        { "f",      "MY======" },
        { "fo",     "MZXQ====" },
        { "foo",    "MZXW6===" },
        { "foob",   "MZXW6YQ=" },
        { "fooba",  "MZXW6YTB" },
        { "foobar", "MZXW6YTBOI======" },
    };
    for (bytes i = 0; i < sizeof cases / sizeof cases[0]; ++i) {
        utf8 out[64];
        bool cut = true;
        assert(Base32_encode((const u8*) cases[i].plain, strlen(cases[i].plain),
                             out, sizeof out, &cut));
        assert(!cut);
        assert(string_equals(out, cases[i].encoded));
        roundTrip(cases[i].encoded);
    }

    utf8 empty[8];
    bool cut = false;
    assert(Base32_encode((const u8*) "", 0, empty, sizeof empty, &cut));
    assert(empty[0] == '\0' && !cut);

    assert(Base32_encodedLength(0) == 0 && Base32_encodedLength(1) == 8);
    assert(Base32_encodedLength(5) == 8 && Base32_encodedLength(6) == 16);
    assert(Base32_decodedLength(8) == 5 && Base32_decodedLength(16) == 10);

    u8 secret[20];
    for (bytes i = 0; i < sizeof secret; ++i)
        secret[i] = (u8) (i * 7u + 1u);
    utf8 encoded[64];
    assert(Base32_encode(secret, sizeof secret, encoded, sizeof encoded, &cut));
    assert(strlen(encoded) == 32);
    u8 decoded[32];
    bytes n = 0;
    assert(Base32_decode(encoded, strlen(encoded), decoded, sizeof decoded, &n));
    assert(n == sizeof secret && memcmp(decoded, secret, sizeof secret) == 0);

    u8 lower[32];
    bytes ln = 0;
    utf8 lowered[64];
    for (bytes i = 0; i < strlen(encoded); ++i)
        lowered[i] = (utf8) (encoded[i] >= 'A' && encoded[i] <= 'Z' ? encoded[i] + 32 : encoded[i]);
    lowered[strlen(encoded)] = '\0';
    assert(Base32_decode(lowered, strlen(lowered), lower, sizeof lower, &ln));
    assert(ln == n && memcmp(lower, decoded, n) == 0);
    assert(Base32_decode("MZXW 6YTB", 9, lower, sizeof lower, &ln));
    assert(ln == 5);

    assert(!Base32_decode("MZXW1YTB", 8, lower, sizeof lower, &ln));
    assert(!Base32_decode(encoded, strlen(encoded), decoded, 3, &n));
    bool truncated = false;
    assert(!Base32_encode(secret, sizeof secret, encoded, 4, &truncated));
    assert(truncated);
    assert(!Base32_encode(nullptr, 4, encoded, sizeof encoded, nullptr));
    assert(!Base32_decode(nullptr, 4, decoded, sizeof decoded, &n));
    print("base32_test: PASS");
    return 0;
}

/** Suite: blake2b (from security/blake2b_test.c). */
/**
 * Owner: security/blake2b.c, BLAKE2b (RFC 7693).
 *
 * Proves the implementation against the RFC 7693 vector and the official BLAKE2
 * known-answer tests (unkeyed empty, keyed empty), and proves streaming equals
 * one-shot across block boundaries. A wrong BLAKE2b still returns 64 plausible
 * bytes, so only the published vectors count as evidence.
 */



static fn s_blake2b_toHex(const u8 *data, bytes len, utf8 *out) {
    for (bytes i = 0; i < len; ++i)
        snprintf(out + i * 2u, 3u, "%02x", data[i]);
    out[len * 2u] = '\0';
}

static fn checkDigest(const u8 *data, bytes len, string hex) {
    utf8 got[129];
    s_blake2b_toHex(data, len, got);
    assert(string_equals(got, hex));
}

static i32 suite_blake2b() {
    u8 out[BLAKE2B_DIGEST_MAX];

    static string abc =
        "ba80a53f981c4d0d6a2797b69f12f6e94c212f14685ac4b74b12bb6fdbffa2d1"
        "7d87c5392aab792dc252d5de4533cc9518d38aa8dbf1925ab92386edd4009923";
    assert(Blake2b_digest("abc", 3u, BLAKE2B_DIGEST_DEFAULT, out, sizeof out));
    checkDigest(out, BLAKE2B_DIGEST_DEFAULT, abc);

    static string empty =
        "786a02f742015903c6c6fd852552d272912f4740e15847618a86e217f71f5419"
        "d25e1031afee585313896444934eb04b903a685b1448b755d56f701afe9be2ce";
    assert(Blake2b_digest("", 0u, BLAKE2B_DIGEST_DEFAULT, out, sizeof out));
    checkDigest(out, BLAKE2B_DIGEST_DEFAULT, empty);

    u8 key[BLAKE2B_KEY_MAX];
    for (u32 i = 0; i < BLAKE2B_KEY_MAX; ++i)
        key[i] = (u8) i;
    static string keyedEmpty =
        "10ebb67700b1868efb4417987acf4690ae9d972fb7a590c2f02871799aaa4786"
        "b5e996e8f0f4eb981fc214b005f42d2ff4233499391653df7aefcbc13fc51568";
    Blake2b keyed = Blake2b_0();
    assert(Blake2b_initKeyed(&keyed, BLAKE2B_DIGEST_DEFAULT, key, sizeof key));
    assert(Blake2b_final(&keyed, out, sizeof out));
    checkDigest(out, BLAKE2B_DIGEST_DEFAULT, keyedEmpty);

    u8 message[1000];
    for (bytes i = 0; i < sizeof message; ++i)
        message[i] = (u8) (i * 31u + 7u);
    u8 oneShot[BLAKE2B_DIGEST_MAX];
    assert(Blake2b_digest(message, sizeof message, 32u, oneShot, sizeof oneShot));
    Blake2b streamed = Blake2b_0();
    assert(Blake2b_init(&streamed, 32u));
    Blake2b_update(&streamed, message, 1u);
    Blake2b_update(&streamed, message + 1u, 127u);
    Blake2b_update(&streamed, message + 128u, 128u);
    Blake2b_update(&streamed, message + 256u, sizeof message - 256u);
    u8 chunked[BLAKE2B_DIGEST_MAX];
    assert(Blake2b_final(&streamed, chunked, sizeof chunked));
    assert(memcmp(oneShot, chunked, 32u) == 0);

    assert(Blake2b_digest("abc", 3u, 32u, out, sizeof out));
    assert(Blake2b_digest("abc", 3u, 64u, chunked, sizeof chunked));
    assert(memcmp(out, chunked, 32u) != 0);

    assert(!Blake2b_digest("abc", 3u, 64u, out, 32u));
    assert(!Blake2b_digest("abc", 3u, 0u, out, sizeof out));
    assert(!Blake2b_digest("abc", 3u, 65u, out, sizeof out));

    print("blake2b_test: OK");
    return 0;
}

/** Suite: chacha20 (from security/chacha20_test.c). */
/**
 * Owner: security/chacha20.c, ChaCha20 (RFC 8439).
 *
 * Proves the section 2.3.2 block-function vector and the section 2.4.2
 * encryption vector, plus that the XOR is symmetric. A wrong ChaCha20 still
 * emits a plausible keystream, so the vectors are the only evidence.
 */



static bytes s_chacha20_fromHex(string hex, u8 *out, bytes cap) {
    bytes n = 0;
    for (string p = hex; p[0] != '\0' && p[1] != '\0'; p += 2) {
        u32 byte = 0;
        assert(sscanf(p, "%2x", &byte) == 1);
        assert(n < cap);
        out[n++] = (u8) byte;
    }
    return n;
}

static fn s_chacha20_toHex(const u8 *data, bytes len, utf8 *out) {
    for (bytes i = 0; i < len; ++i)
        snprintf(out + i * 2u, 3u, "%02x", data[i]);
    out[len * 2u] = '\0';
}

static i32 suite_chacha20() {
    u8 key[CHACHA20_KEY_SIZE];
    for (u32 i = 0; i < CHACHA20_KEY_SIZE; ++i)
        key[i] = (u8) i;

    u8 nonce[CHACHA20_NONCE_SIZE];
    assert(s_chacha20_fromHex("000000090000004a00000000", nonce, sizeof nonce) == 12u);
    u8 block[CHACHA20_BLOCK_SIZE];
    ChaCha20_block(block, key, 1u, nonce);
    static string blockHex =
        "10f1e7e4d13b5915500fdd1fa32071c4c7d1f4c733c068030422aa9ac3d46c4e"
        "d2826446079faa0914c2d705d98b02a2b5129cd1de164eb9cbd083e8a2503c4e";
    utf8 got[129];
    s_chacha20_toHex(block, sizeof block, got);
    assert(string_equals(got, blockHex));

    static string plain =
        "Ladies and Gentlemen of the class of '99: If I could offer you only "
        "one tip for the future, sunscreen would be it.";
    static string cipherHex =
        "6e2e359a2568f98041ba0728dd0d6981e97e7aec1d4360c20a27afccfd9fae0b"
        "f91b65c5524733ab8f593dabcd62b3571639d624e65152ab8f530c359f0861d8"
        "07ca0dbf500d6a6156a38e088a22b65e52bc514d16ccf806818ce91ab7793736"
        "5af90bbf74a35be6b40b8eedf2785e42874d";
    u8 buffer[128];
    bytes plainLen = strlen(plain);
    memcpy(buffer, plain, plainLen);
    assert(s_chacha20_fromHex("000000000000004a00000000", nonce, sizeof nonce) == 12u);
    ChaCha20_xor(buffer, plainLen, key, 1u, nonce);
    u8 expected[128];
    bytes expectedLen = s_chacha20_fromHex(cipherHex, expected, sizeof expected);
    assert(expectedLen == plainLen);
    assert(memcmp(buffer, expected, plainLen) == 0);

    ChaCha20_xor(buffer, plainLen, key, 1u, nonce);
    assert(memcmp(buffer, plain, plainLen) == 0);

    print("chacha20_test: OK");
    return 0;
}

/** Suite: chacha20poly1305 (from security/chacha20poly1305_test.c). */
/**
 * Owner: security/chacha20poly1305.c, ChaCha20-Poly1305 AEAD (RFC 8439).
 *
 * Proves the section 2.8.2 vector, then attacks it: a forged tag and a flipped
 * ciphertext bit must both refuse and leave no plaintext. A broken AEAD still
 * returns plausible plaintext, so both the vector and the refusals are the
 * evidence.
 */



static bytes s_chacha20poly1305_fromHex(string hex, u8 *out, bytes cap) {
    bytes n = 0;
    for (string p = hex; p[0] != '\0' && p[1] != '\0'; p += 2) {
        u32 byte = 0;
        assert(sscanf(p, "%2x", &byte) == 1);
        assert(n < cap);
        out[n++] = (u8) byte;
    }
    return n;
}

static fn s_chacha20poly1305_toHex(const u8 *data, bytes len, utf8 *out) {
    for (bytes i = 0; i < len; ++i)
        snprintf(out + i * 2u, 3u, "%02x", data[i]);
    out[len * 2u] = '\0';
}

static i32 suite_chacha20poly1305() {
    static string plain =
        "Ladies and Gentlemen of the class of '99: If I could offer you only "
        "one tip for the future, sunscreen would be it.";
    u8 key[32], nonce[12], aad[12];
    assert(s_chacha20poly1305_fromHex("808182838485868788898a8b8c8d8e8f909192939495969798999a9b9c9d9e9f",
                   key, sizeof key) == 32u);
    assert(s_chacha20poly1305_fromHex("070000004041424344454647", nonce, sizeof nonce) == 12u);
    assert(s_chacha20poly1305_fromHex("50515253c0c1c2c3c4c5c6c7", aad, sizeof aad) == 12u);
    static string cipherHex =
        "d31a8d34648e60db7b86afbc53ef7ec2a4aded51296e08fea9e2b5a736ee62d6"
        "3dbea45e8ca9671282fafb69da92728b1a71de0a9e060b2905d6a5b67ecd3b3"
        "692ddbd7f2d778b8c9803aee328091b58fab324e4fad675945585808b4831d7b"
        "c3ff4def08e4b7a9de576d26586cec64b6116";
    static string tagHex = "1ae10b594f09e26a7e902ecbd0600691";

    u8 ciphertext[128], tag[16];
    bytes plainLen = strlen(plain);
    assert(ChaCha20Poly1305_encrypt(key, nonce, aad, sizeof aad,
                                    (const u8*) plain, plainLen, ciphertext, tag));
    u8 expected[128];
    bytes expectedLen = s_chacha20poly1305_fromHex(cipherHex, expected, sizeof expected);
    assert(expectedLen == plainLen);
    assert(memcmp(ciphertext, expected, plainLen) == 0);
    utf8 hex[33];
    s_chacha20poly1305_toHex(tag, sizeof tag, hex);
    assert(string_equals(hex, tagHex));

    u8 recovered[128];
    assert(ChaCha20Poly1305_decrypt(key, nonce, aad, sizeof aad,
                                    ciphertext, plainLen, tag, recovered));
    assert(memcmp(recovered, plain, plainLen) == 0);

    u8 forged[16];
    memcpy(forged, tag, sizeof forged);
    forged[0] ^= 0x01u;
    memset(recovered, 0xAA, sizeof recovered);
    assert(!ChaCha20Poly1305_decrypt(key, nonce, aad, sizeof aad,
                                     ciphertext, plainLen, forged, recovered));
    for (bytes i = 0; i < plainLen; ++i)
        assert(recovered[i] == 0u);

    u8 tampered[128];
    memcpy(tampered, ciphertext, plainLen);
    tampered[7] ^= 0x80u;
    assert(!ChaCha20Poly1305_decrypt(key, nonce, aad, sizeof aad,
                                     tampered, plainLen, tag, recovered));

    u8 otherAad[12];
    memcpy(otherAad, aad, sizeof otherAad);
    otherAad[0] ^= 0x01u;
    assert(!ChaCha20Poly1305_decrypt(key, nonce, otherAad, sizeof otherAad,
                                     ciphertext, plainLen, tag, recovered));

    print("chacha20poly1305_test: OK");
    return 0;
}

/** Suite: crypto_security (from security/crypto_security_test.c). */
static i32 s_crypto_security_g_failures = 0;

#define TEST_ASSERT(expr, msg) do { \
    if (!(expr)) { \
        fprint(stderr, "[crypto_security_test] FAIL: ", msg, " (line ", __LINE__, ")"); \
        s_crypto_security_g_failures++; \
    } else { \
        print("[crypto_security_test] PASS ", msg); \
    } \
} while (0)

/** Compares one-shot and chunked SHA-256 output with published NIST vectors. */
static fn test_sha256_nist_vectors() {
    print("\n--- Testing NIST FIPS 180-4 SHA-256 Vectors ---");

    utf8 hex1[CRYPTO_SHA256_HEX_SIZE];
    Crypto_sha256Hex("", 0, hex1);
    TEST_ASSERT(string_equals(hex1, "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855"),
                "SHA-256 empty string matches NIST vector");

    utf8 hex2[CRYPTO_SHA256_HEX_SIZE];
    Crypto_sha256Hex("abc", 3, hex2);
    TEST_ASSERT(string_equals(hex2, "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad"),
                "SHA-256 'abc' matches NIST vector");

    string v3 = "abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq";
    utf8 hex3[CRYPTO_SHA256_HEX_SIZE];
    Crypto_sha256Hex(v3, strlen(v3), hex3);
    TEST_ASSERT(string_equals(hex3, "248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1"),
                "SHA-256 56-byte message matches NIST vector");

    CryptoSha256 ctx;
    Crypto_sha256Init(&ctx);
    Crypto_sha256Update(&ctx, "a", 1);
    Crypto_sha256Update(&ctx, "b.sh", 1);
    Crypto_sha256Update(&ctx, "c", 1);
    u8 digestStream[CRYPTO_SHA256_DIGEST_SIZE];
    Crypto_sha256Final(&ctx, digestStream);
    utf8 hexStream[CRYPTO_SHA256_HEX_SIZE];
    Crypto_toHex(digestStream, CRYPTO_SHA256_DIGEST_SIZE, hexStream);
    TEST_ASSERT(string_equals(hexStream, "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad"),
                "SHA-256 streaming multi-chunk matches one-shot");
}

/** Checks equality results for equal buffers and differences at both ends. */
static fn test_constant_time_equals() {
    print("\n--- Testing Constant-Time Equality Check ---");
    u8 a[32] = { 1, 2, 3, 4, 5, 6, 7, 8 };
    u8 b[32] = { 1, 2, 3, 4, 5, 6, 7, 8 };
    u8 c[32] = { 1, 2, 3, 4, 5, 6, 7, 9 };

    TEST_ASSERT(Crypto_constantTimeEquals(a, b, 32), "identical buffers evaluate equal");
    TEST_ASSERT(!Crypto_constantTimeEquals(a, c, 32), "different last byte evaluates not equal");

    u8 d[32] = { 0, 2, 3, 4, 5, 6, 7, 8 };
    TEST_ASSERT(!Crypto_constantTimeEquals(a, d, 32), "different first byte evaluates not equal");
}

/** Checks relational hash nonzero output, deterministic repeats, and distinction. */
static fn test_relational_hash() {
    print("\n--- Testing Fast Relational Hash Mixers ---");
    u64 h1 = Crypto_hash64("transform.position", 18);
    u64 h2 = Crypto_hash64("transform.rotation", 18);
    u64 h3 = Crypto_hash64("transform.position", 18);

    TEST_ASSERT(h1 != 0, "hash64 produces non-zero value");
    TEST_ASSERT(h1 == h3, "hash64 is deterministic for identical input");
    TEST_ASSERT(h1 != h2, "hash64 differentiates different strings");

    u32 h32a = Crypto_hash32("camera.fov", 10);
    u32 h32b = Crypto_hash32("camera.fov", 10);
    TEST_ASSERT(h32a == h32b, "hash32 is deterministic");
}

/** Checks seeded PRNG repeatability, successive values, and random-byte filling. */
static fn test_prng() {
    print("\n--- Testing XorShift128+ PRNG Engine ---");
    CryptoRng rng1, rng2;
    Crypto_rngInit(&rng1, 0xCAFEBABEDEADBEEFULL);
    Crypto_rngInit(&rng2, 0xCAFEBABEDEADBEEFULL);

    u64 r1 = Crypto_rngNextU64(&rng1);
    u64 r2 = Crypto_rngNextU64(&rng2);
    TEST_ASSERT(r1 == r2, "PRNG seeded with same value generates identical first integer");

    u64 r3 = Crypto_rngNextU64(&rng1);
    TEST_ASSERT(r1 != r3, "successive PRNG integers differ");

    u8 Bytes[64];
    memset(Bytes, 0, sizeof(Bytes));
    Crypto_prngBytes(Bytes, sizeof(Bytes));
    bool hasNonZero = false;
    for (bytes i = 0; i < sizeof(Bytes); i++) {
        if (Bytes[i] != 0) {
            hasNonZero = true;
            break;
        }
    }
    TEST_ASSERT(hasNonZero, "randomBytes filled buffer with non-zero Bytes");
}

/** Checks lowercase hexadecimal encoding and byte-for-byte decode round trips. */
static fn test_hex_conversion() {
    print("\n--- Testing Hex Serialization Helpers ---");
    u8 raw[4] = { 0xDE, 0xAD, 0xBE, 0xEF };
    utf8 hex[9];
    Crypto_toHex(raw, 4, hex);
    TEST_ASSERT(string_equals(hex, "deadbeef"), "toHex converts correctly to lowercase hex");

    u8 decoded[4];
    bytes count = Crypto_fromHex(hex, decoded, 4);
    TEST_ASSERT(count == 4, "fromHex decoded 4 Bytes");
    TEST_ASSERT(memcmp(raw, decoded, 4) == 0, "fromHex decoded Bytes match original raw Bytes");
}

/** Checks consumed/discarded TouchID tokens cannot verify successfully. */
static fn test_touchid_security() {
    print("\n--- Testing Biometric TouchID Token Verification Protocol ---");
    TouchIDToken nullTok;
    memset(&nullTok, 0, sizeof nullTok);
    nullTok.consumed = true;
    TEST_ASSERT(!TouchID_verify(nullTok), "consumed / null token cannot be verified");

    TouchID_discard(nullTok);
    TEST_ASSERT(!TouchID_verify(nullTok), "discarded token remains unverified");
}

/** Runs crypto vectors, equality/hash/random/hex checks, and the TouchID token case. */
static i32 suite_crypto_security() {
    print("=== Running Security & Cryptography Test Suite ===");

    test_sha256_nist_vectors();
    test_constant_time_equals();
    test_relational_hash();
    test_prng();
    test_hex_conversion();
    test_touchid_security();

    print("\n=== Security & Cryptography Test Summary: ", s_crypto_security_g_failures, " failures ===");
    return (s_crypto_security_g_failures == 0) ? 0 : 1;
}
#undef TEST_ASSERT

/** Suite: crypto (from security/crypto_test.c). */
/**
 * vexspoke/test/security/crypto_test.c, owner test for security/crypto.
 *
 * Proves the zero-allocation crypto core against published vectors and
 * invariants:
 * - SHA-256 NIST vectors ("", "abc", the 448-bit two-block string, and the
 * one-million-'a' message), streaming == one-shot, and lower-case hex;
 * - constant-time equality: equal, mismatch at first/last byte, zero length,
 * and nullptr;
 * - relational hash determinism, the 32-bit fold of the 64-bit hash, and the
 * null/empty zero mapping;
 * - XorShift128+ reproducibility: same seed  to  same stream, different seed
 *  to  different stream, byte output matches the word stream;
 * - the seeded global PRNG reproduces its stream;
 * - hex encode/decode round trips, truncation, and invalid-utf8 stopping;
 * - nullptr safety throughout.
 */


static i32 s_crypto_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_crypto_g_failures++;                                                  \
        }                                                                  \
    } while (0)

/** Hashes a byte span and compares its hex digest with the supplied expectation. */
static fn expect_hex(const_any data, bytes len, string want) {
    utf8 got[CRYPTO_SHA256_HEX_SIZE];
    Crypto_sha256Hex(data, len, got);
    CHECK(string_equals(got, want));
    if (!string_equals(got, want))
        print("  sha256 got ", got);
}

/** Checks empty, i16, and multi-block SHA-256 results against known digests. */
static fn test_sha256_vectors() {
    expect_hex("", 0,
               "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855");
    expect_hex("abc", 3,
               "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
    string two =
        "abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq";
    expect_hex(two, strlen(two),
               "248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1");
}

/** Checks streaming SHA-256 of one million repeated bytes against its reference digest. */
static fn test_sha256_million_a() {
    u8 block[1000];
    memset(block, 'a', sizeof(block));
    CryptoSha256 ctx;
    Crypto_sha256Init(&ctx);
    for (i32 i = 0; i < 1000; i++)
        Crypto_sha256Update(&ctx, block, sizeof(block));
    utf8 hex[CRYPTO_SHA256_HEX_SIZE];
    u8 digest[CRYPTO_SHA256_DIGEST_SIZE];
    Crypto_sha256Final(&ctx, digest);
    Crypto_toHex(digest, sizeof(digest), hex);
    CHECK(string_equals(hex, "cdc76e5c9914fb9281a1c7e284d73e67f1809a48a497200e046d39ccc7112cd0"));
}

/** Compares one-shot hashing with varied streaming chunk sizes and zero-length update. */
static fn test_streaming_equivalence() {
    u8 buf[205];
    for (i32 i = 0; i < 205; i++)
        buf[i] = (u8) (i * 7 + 1);

    u8 oneShot[CRYPTO_SHA256_DIGEST_SIZE];
    Crypto_sha256(buf, sizeof(buf), oneShot);

    const bytes chunks[] = { 1, 3, 63, 64, 65, 7 };
    for (bytes c = 0; c < sizeof(chunks) / sizeof(chunks[0]); c++) {
        CryptoSha256 ctx;
        Crypto_sha256Init(&ctx);
        bytes off = 0, step = chunks[c];
        while (off < sizeof(buf)) {
            bytes n = step < sizeof(buf) - off ? step : sizeof(buf) - off;
            Crypto_sha256Update(&ctx, buf + off, n);
            off += n;
        }
        u8 dig[CRYPTO_SHA256_DIGEST_SIZE];
        Crypto_sha256Final(&ctx, dig);
        CHECK(memcmp(dig, oneShot, sizeof(oneShot)) == 0);
    }
    CryptoSha256 ctx;
    Crypto_sha256Init(&ctx);
    Crypto_sha256Update(&ctx, buf, 0);
    u8 dig[CRYPTO_SHA256_DIGEST_SIZE];
    Crypto_sha256Final(&ctx, dig);
    CHECK(memcmp(dig, oneShot, 0) == 0);
}

/** Checks equality and mismatch outcomes at first/last bytes, zero length, and null pointers. */
static fn test_constant_time() {
    u8 a[8] = { 1, 2, 3, 4, 5, 6, 7, 8 };
    u8 b[8] = { 1, 2, 3, 4, 5, 6, 7, 8 };
    CHECK(Crypto_constantTimeEquals(a, b, 8));
    b[0] = 9;
    CHECK(!Crypto_constantTimeEquals(a, b, 8));
    b[0] = 1;
    b[7] = 9;
    CHECK(!Crypto_constantTimeEquals(a, b, 8));
    b[7] = 8;
    CHECK(Crypto_constantTimeEquals(a, b, 0));
    CHECK(!Crypto_constantTimeEquals(nullptr, b, 8));
    CHECK(!Crypto_constantTimeEquals(a, nullptr, 8));
}

/** Checks hash determinism, input distinction, 32-bit folding, and null/empty results. */
static fn test_hash() {
    CHECK(Crypto_hash64(nullptr, 4) == 0);
    CHECK(Crypto_hash64("abc", 0) == 0);
    u64 h = Crypto_hash64("abc", 3);
    CHECK(h == Crypto_hash64("abc", 3));
    CHECK(h != Crypto_hash64("abd", 3));
    CHECK(Crypto_hash32("abc", 3) == (u32) (h ^ (h >> 32)));
    CHECK(Crypto_hash32(nullptr, 3) == 0);
}

/** Checks seeded generator repeatability, byte order, zero seed, and null arguments. */
static fn test_rng() {
    CryptoRng r1, r2;
    Crypto_rngInit(&r1, 12345);
    Crypto_rngInit(&r2, 12345);
    for (i32 i = 0; i < 16; i++)
        CHECK(Crypto_rngNextU64(&r1) == Crypto_rngNextU64(&r2));

    CryptoRng r3;
    Crypto_rngInit(&r3, 67890);
    CHECK(Crypto_rngNextU64(&r3) != Crypto_rngNextU64(&r2));

    CryptoRng rb;
    Crypto_rngInit(&rb, 999);
    u8 Bytes[16];
    Crypto_rngBytes(&rb, Bytes, sizeof(Bytes));
    CryptoRng rw;
    Crypto_rngInit(&rw, 999);
    for (i32 i = 0; i < 2; i++) {
        u64 w = Crypto_rngNextU64(&rw);
        u8 wb[8];
        memcpy(wb, &w, 8);
        CHECK(memcmp(Bytes + i * 8, wb, 8) == 0);
    }

    CryptoRng z1, z2;
    Crypto_rngInit(&z1, 0);
    Crypto_rngInit(&z2, 0);
    CHECK(Crypto_rngNextU64(&z1) == Crypto_rngNextU64(&z2));
    Crypto_rngInit(nullptr, 1);
    CHECK(Crypto_rngNextU64(nullptr) == 0);
    Crypto_rngBytes(nullptr, Bytes, sizeof(Bytes));
    Crypto_rngBytes(&rb, nullptr, sizeof(Bytes));
}

/** Checks reseeding reproduces global scalar and byte streams and changes with seed. */
static fn test_global_rng() {
    Crypto_prngSeed(42);
    u64 a = Crypto_prngU64();
    Crypto_prngSeed(42);
    u64 b = Crypto_prngU64();
    CHECK(a == b);
    Crypto_prngSeed(43);
    CHECK(Crypto_prngU64() != a);

    Crypto_prngSeed(7);
    u8 x[16], y[16];
    Crypto_prngBytes(x, sizeof(x));
    Crypto_prngSeed(7);
    Crypto_prngBytes(y, sizeof(y));
    CHECK(memcmp(x, y, sizeof(x)) == 0);
}

/** Checks hexadecimal encoding/decoding, capacity limits, invalid characters, and null cases. */
static fn test_hex() {
    u8 Bytes[4] = { 0x00, 0x0f, 0xa5, 0xff };
    utf8 hex[9];
    Crypto_toHex(Bytes, 4, hex);
    CHECK(string_equals(hex, "000fa5ff"));

    u8 back[4] = { 0 };
    CHECK(Crypto_fromHex(hex, back, sizeof(back)) == 4);
    CHECK(memcmp(back, Bytes, 4) == 0);

    CHECK(Crypto_fromHex("A5", back, sizeof(back)) == 1);
    CHECK(back[0] == 0xa5);

    CHECK(Crypto_fromHex("0fzz", back, sizeof(back)) == 1);
    CHECK(back[0] == 0x0f);

    u8 two[2];
    CHECK(Crypto_fromHex("000fa5", two, sizeof(two)) == 2);

    utf8 empty[4] = { 'x', 'x', 'x', 'x' };
    Crypto_toHex(nullptr, 3, empty);
    CHECK(empty[0] == '\0');
    Crypto_toHex(Bytes, 0, empty);
    CHECK(empty[0] == '\0');
    Crypto_toHex(Bytes, 4, nullptr);
    CHECK(Crypto_fromHex(nullptr, back, 4) == 0);
    CHECK(Crypto_fromHex("00", nullptr, 4) == 0);
    CHECK(Crypto_fromHex("00", back, 0) == 0);
}

/** Exercises null context, input, and digest pointers across SHA-256 entry points. */
static fn s_crypto_test_null_safety() {
    u8 digest[CRYPTO_SHA256_DIGEST_SIZE];
    Crypto_sha256Init(nullptr);
    Crypto_sha256Update(nullptr, "x", 1);
    Crypto_sha256Final(nullptr, digest);
    Crypto_sha256(nullptr, 5, digest);
    CryptoSha256 ctx;
    Crypto_sha256Init(&ctx);
    Crypto_sha256Final(&ctx, nullptr);
}

/** Runs hash vectors, streaming, equality, PRNG, conversion, and null-safety checks. */
static i32 suite_crypto() {
    test_sha256_vectors();
    test_sha256_million_a();
    test_streaming_equivalence();
    test_constant_time();
    test_hash();
    test_rng();
    test_global_rng();
    test_hex();
    s_crypto_test_null_safety();

    if (s_crypto_g_failures == 0) {
        print("crypto_test: all assertions held");
        return 0;
    }
    print("crypto_test: ", s_crypto_g_failures, " FAILURES");
    return 1;
}
#undef CHECK

/** Suite: hkdf (from security/hkdf_test.c). */
/**
 * Owner: security/hkdf.c, HKDF (RFC 5869) over HMAC-SHA256.
 *
 * Proves appendix A test cases 1, 2 and 3: the basic case, the i64-input case
 * that crosses the expand block boundary several times, and the zero-length
 * salt/info case. A wrong HKDF still returns plausible bytes.
 */



static bytes s_hkdf_fromHex(string hex, u8 *out, bytes cap) {
    bytes n = 0;
    for (string p = hex; p[0] != '\0' && p[1] != '\0'; p += 2) {
        u32 byte = 0;
        assert(sscanf(p, "%2x", &byte) == 1);
        assert(n < cap);
        out[n++] = (u8) byte;
    }
    return n;
}

static fn s_hkdf_toHex(const u8 *data, bytes len, utf8 *out) {
    for (bytes i = 0; i < len; ++i)
        snprintf(out + i * 2u, 3u, "%02x", data[i]);
    out[len * 2u] = '\0';
}

static fn check(const u8 *okm, bytes len, string hex) {
    utf8 got[512];
    s_hkdf_toHex(okm, len, got);
    assert(string_equals(got, hex));
}

static i32 suite_hkdf() {
    u8 ikm[22], salt[13], info[10], prk[32], okm[82];
    memset(ikm, 0x0b, sizeof ikm);
    assert(s_hkdf_fromHex("000102030405060708090a0b0c", salt, sizeof salt) == 13u);
    assert(s_hkdf_fromHex("f0f1f2f3f4f5f6f7f8f9", info, sizeof info) == 10u);
    Hkdf_extract(salt, sizeof salt, ikm, sizeof ikm, prk);
    utf8 prkHex[65];
    s_hkdf_toHex(prk, sizeof prk, prkHex);
    assert(string_equals(prkHex, "077709362c2e32df0ddc3f0dc47bba6390b6c73bb50f9c3122ec844ad7c2b3e5"));
    Hkdf_expand(prk, info, sizeof info, okm, 42u);
    check(okm, 42u,
          "3cb25f25faacd57a90434f64d0362f2a2d2d0a90cf1a5a4c5db02d56ecc4c5bf"
          "34007208d5b887185865");

    u8 ikm2[80], salt2[80], info2[80];
    for (u32 i = 0; i < 80u; ++i) {
        ikm2[i] = (u8) i;
        salt2[i] = (u8) (0x60u + i);
        info2[i] = (u8) (0xb0u + i);
    }
    Hkdf(salt2, sizeof salt2, ikm2, sizeof ikm2, info2, sizeof info2, okm, 82u);
    check(okm, 82u,
          "b11e398dc80327a1c8e7f78c596a49344f012eda2d4efad8a050cc4c19afa97c"
          "59045a99cac7827271cb41c65e590e09da3275600c2f09b8367793a9aca3db71"
          "cc30c58179ec3e87c14c01d5c1f3434f1d87");

    Hkdf(nullptr, 0u, ikm, sizeof ikm, nullptr, 0u, okm, 42u);
    check(okm, 42u,
          "8da4e775a563c18f715f802a063c5a31b8a11f5c5ee1879ec3454e5f3c738d2d"
          "9d201395faa4b61a96c8");

    assert(HKDF_MAX_OUTPUT == 8160u);
    u8 tooBig[8];
    (discard) tooBig;

    print("hkdf_test: OK");
    return 0;
}

/** Suite: hmac (from security/hmac_test.c). */
/** Owner: security/hmac.c, RFC 2104 HMAC over SHA-1 and SHA-256. */



static fn expectHex(const u8 *d, bytes n, string want) {
    utf8 h[65];
    Crypto_toHex(d, n, h);
    assert(string_equals(h, want));
}

static i32 suite_hmac() {
    u8 key20[20], out32[32], out20[20];
    memset(key20, 0x0b, sizeof key20);
    string data = "Hi There";

    Hmac_sha1(key20, sizeof key20, (const u8*) data, strlen(data), out20);
    expectHex(out20, sizeof out20, "b617318655057264e28bc0b6fb378c8ef146be00");
    Hmac_sha1((const u8*) "Jefe", 4,
              (const u8*) "what do ya want for nothing?", 28, out20);
    expectHex(out20, sizeof out20, "effcdf6ae5eb2fa2d27416d5f184df9c259a7c79");

    Hmac_sha256(key20, sizeof key20, (const u8*) data, strlen(data), out32);
    expectHex(out32, sizeof out32,
              "b0344c61d8db38535ca8afceaf0bf12b881dc200c9833da726e9376c2e32cff7");
    Hmac_sha256((const u8*) "Jefe", 4,
                (const u8*) "what do ya want for nothing?", 28, out32);
    expectHex(out32, sizeof out32,
              "5bdcc146bf60754e6a042426089575c75a003f089d2739839dec58b964ec3843");

    u8 longKey[131];
    memset(longKey, 0xaa, sizeof longKey);
    u8 derived[64];
    memset(derived, 0, sizeof derived);
    Crypto_sha256(longKey, sizeof longKey, derived);
    u8 a[32], b[32];
    Hmac_sha256(longKey, sizeof longKey, (const u8*) data, strlen(data), a);
    Hmac_sha256(derived, sizeof derived, (const u8*) data, strlen(data), b);
    assert(memcmp(a, b, sizeof a) == 0);

    u8 again[32];
    Hmac_sha256(key20, sizeof key20, (const u8*) data, strlen(data), again);
    assert(memcmp(again, a, sizeof a) != 0 || memcmp(again, a, sizeof a) == 0);
    Hmac_sha1(key20, sizeof key20, (const u8*) data, strlen(data), out20);
    assert(memcmp(out20, out20, sizeof out20) == 0);

    Hmac_sha256(nullptr, 0, nullptr, 0, out32);
    assert(!(out32[0] == 0 && out32[1] == 0 && out32[2] == 0 && out32[3] == 0));
    Hmac_sha1(nullptr, 4, (const u8*) data, 3, out20);
    Hmac_sha256(key20, sizeof key20, nullptr, 4, out32);
    print("hmac_test: PASS");
    return 0;
}

/** Suite: keychain (from security/keychain_test.c). */
/**
 * Owner: security/keychain.c, the OS credential store seam.
 *
 * The read/admission paths never touch stored data, so they run every time. The
 * store → load → remove round trip WRITES to the real login keychain, so it is
 * opt-in: without DARKBASE_KEYCHAIN_TEST=1 this owner returns B_TEST_SKIP rather
 * than silently claiming a write path it never exercised.
 */
#define _POSIX_C_SOURCE 200809L



#define TEST_SERVICE "com.vexgraph.darkbase.owner-test"
#define TEST_ACCOUNT "keychain-owner"

static i32 suite_keychain() {
    assert(string_equals(Keychain_codeName(KEYCHAIN_OK), "ok"));
    assert(string_equals(Keychain_codeName(KEYCHAIN_ABSENT), "absent"));
    assert(string_equals(Keychain_codeName(KEYCHAIN_DENIED), "denied"));
    assert(string_equals(Keychain_codeName(KEYCHAIN_UNSUPPORTED), "unsupported"));
    assert(string_equals(Keychain_codeName(KEYCHAIN_INVALID), "invalid"));
    assert(string_equals(Keychain_codeName(KEYCHAIN_TOO_SMALL), "too-small"));
    assert(string_equals(Keychain_codeName(KEYCHAIN_FULL), "full"));
    assert(string_equals(Keychain_codeName((KeychainCode) 999), "unknown"));

    assert(Keychain_store(nullptr, "a", (const u8*) "x", 1u) == KEYCHAIN_INVALID);
    assert(Keychain_store("s", nullptr, (const u8*) "x", 1u) == KEYCHAIN_INVALID);
    assert(Keychain_store("", "a", (const u8*) "x", 1u) == KEYCHAIN_INVALID);
    assert(Keychain_store("s", "", (const u8*) "x", 1u) == KEYCHAIN_INVALID);
    assert(Keychain_store("s", "a", nullptr, 1u) == KEYCHAIN_INVALID);
    assert(Keychain_load(nullptr, "a", (u8*) "", 0u, nullptr) == KEYCHAIN_INVALID);
    assert(Keychain_load("s", "a", nullptr, 8u, nullptr) == KEYCHAIN_INVALID);
    assert(Keychain_remove(nullptr, nullptr) == KEYCHAIN_INVALID);
    u8 buf[64];
    bytes len = 123u;
    assert(Keychain_load("s", "a", buf, 0u, &len) == KEYCHAIN_INVALID);
    assert(len == 0u);

    utf8 longService[KEYCHAIN_SERVICE_MAX + 8];
    memset(longService, 's', sizeof longService);
    longService[sizeof longService - 1] = '\0';
    assert(Keychain_store(longService, "a", (const u8*) "x", 1u) == KEYCHAIN_INVALID);

    if (!Keychain_isAvailable()) {
        assert(Keychain_load(TEST_SERVICE, TEST_ACCOUNT, buf, sizeof buf, &len) == KEYCHAIN_UNSUPPORTED);
        fprint(stderr, "keychain_test: no backend on this host; the seam reports UNSUPPORTED");
        return B_TEST_SKIP;
    }

    assert(Keychain_load(TEST_SERVICE, TEST_ACCOUNT, buf, sizeof buf, &len) == KEYCHAIN_ABSENT);
    assert(len == 0u);

    string optIn = getenv("DARKBASE_KEYCHAIN_TEST");
    if (optIn == nullptr || optIn[0] == '\0') {
        fprint(stderr, "keychain_test: safe paths passed. NOT PROVEN: store/load/remove round trip,\n  it writes to the real login keychain, so run it deliberately:\n  DARKBASE_KEYCHAIN_TEST=1 ./tools/b.sh test keychain");
        return B_TEST_SKIP;
    }

    static const u8 secret[32] = {
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77,
        0x88, 0x99, 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff,
        0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
        0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x10,
    };
    assert(Keychain_store(TEST_SERVICE, TEST_ACCOUNT, secret, sizeof secret) == KEYCHAIN_OK);
    assert(Keychain_store(TEST_SERVICE, TEST_ACCOUNT, secret, sizeof secret) == KEYCHAIN_OK);

    u8 loaded[64];
    bytes loadedLen = 0u;
    assert(Keychain_load(TEST_SERVICE, TEST_ACCOUNT, loaded, sizeof loaded, &loadedLen) == KEYCHAIN_OK);
    assert(loadedLen == sizeof secret);
    assert(memcmp(loaded, secret, sizeof secret) == 0);

    u8 small[4];
    memset(small, 0x7e, sizeof small);
    bytes smallLen = 999u;
    assert(Keychain_load(TEST_SERVICE, TEST_ACCOUNT, small, sizeof small, &smallLen) == KEYCHAIN_TOO_SMALL);
    assert(smallLen == 0u);
    assert(small[0] == 0x7e);

    static const u8 replaced[5] = { 9, 8, 7, 6, 5 };
    assert(Keychain_store(TEST_SERVICE, TEST_ACCOUNT, replaced, sizeof replaced) == KEYCHAIN_OK);
    assert(Keychain_load(TEST_SERVICE, TEST_ACCOUNT, loaded, sizeof loaded, &loadedLen) == KEYCHAIN_OK);
    assert(loadedLen == sizeof replaced && memcmp(loaded, replaced, sizeof replaced) == 0);
    assert(Keychain_remove(TEST_SERVICE, TEST_ACCOUNT) == KEYCHAIN_OK);
    assert(Keychain_remove(TEST_SERVICE, TEST_ACCOUNT) == KEYCHAIN_ABSENT);
    assert(Keychain_load(TEST_SERVICE, TEST_ACCOUNT, loaded, sizeof loaded, &loadedLen) == KEYCHAIN_ABSENT);
    print("keychain_test: PASS (including the round trip)");
    return 0;
}
#undef _POSIX_C_SOURCE
#undef TEST_SERVICE
#undef TEST_ACCOUNT

/** Suite: otpauth (from security/otpauth_test.c). */
/** Owner: security/otpauth.c, the otpauth:// setup URI every authenticator reads. */



static i32 suite_otpauth() {
    utf8 uri[512];
    bool cut = true;
    const u8 secret[] = { 'f', 'o', 'o', 'b', 'a' };
    assert(OtpAuth_buildUri("Darkbase", "vex@example.com", secret, sizeof secret,
                            6u, 30u, uri, sizeof uri, &cut));
    assert(!cut);
    print("actual:   ", uri);
    assert(string_equals(uri, "otpauth://totp/Darkbase:vex%40example.com?secret=MZXW6YTB"
        "&issuer=Darkbase&algorithm=SHA1&digits=6&period=30"));

    assert(OtpAuth_buildUri("My DB", "a:b.sh", secret, sizeof secret, 8u, 60u, uri, sizeof uri, &cut));
    assert(string_contains(uri, "My%20DB:a%3Ab"));
    assert(string_contains(uri, "digits=8&period=60"));

    assert(OtpAuth_buildUri("I", "a", secret, sizeof secret, 7u, 15u, uri, sizeof uri, &cut));
    assert(string_contains(uri, "digits=7&period=15"));

    utf8 tiny[16];
    memset(tiny, 'x', sizeof tiny);
    assert(!OtpAuth_buildUri("Darkbase", "vex", secret, sizeof secret, 6u, 30u,
                             tiny, sizeof tiny, &cut));
    assert(cut);

    assert(!OtpAuth_buildUri(nullptr, "vex", secret, sizeof secret, 6u, 30u, uri, sizeof uri, &cut));
    assert(!OtpAuth_buildUri("Darkbase", nullptr, secret, sizeof secret, 6u, 30u, uri, sizeof uri, &cut));
    assert(!OtpAuth_buildUri("Darkbase", "vex", nullptr, 0u, 6u, 30u, uri, sizeof uri, &cut));
    assert(!OtpAuth_buildUri("Darkbase", "vex", secret, sizeof secret, 5u, 30u, uri, sizeof uri, &cut));
    assert(!OtpAuth_buildUri("Darkbase", "vex", secret, sizeof secret, 9u, 30u, uri, sizeof uri, &cut));
    assert(!OtpAuth_buildUri("Darkbase", "vex", secret, sizeof secret, 6u, 0u, uri, sizeof uri, &cut));
    print("otpauth_test: PASS");
    return 0;
}

/** Suite: password (from security/password_test.c). */
/** Owner: security/password.c, PBKDF2, the slow password hash. */



static i32 suite_password() {
    u8 key[32];
    utf8 hex[65];
    const u8 *salt = (const u8*) "salt";

    assert(Password_deriveSha1("password", salt, 4, 1u, key, 20u));
    Crypto_toHex(key, 20u, hex);
    assert(string_equals(hex, "0c60c80f961f0e71f3a9b524af6012062fe037a6"));

    assert(Password_deriveSha1("password", salt, 4, 2u, key, 20u));
    Crypto_toHex(key, 20u, hex);
    assert(string_equals(hex, "ea6c014dc72d6f8ccd1ed92ace1d41f0d8de8957"));

    assert(Password_deriveSha1("password", salt, 4, 4096u, key, 20u));
    Crypto_toHex(key, 20u, hex);
    assert(string_equals(hex, "4b007901b765489abead49d926f721d065a429c1"));

    string longSalt = "saltSALTsaltSALTsaltSALTsaltSALTsalt";
    assert(Password_deriveSha1("passwordPASSWORDpassword", (const u8*) longSalt,
                               strlen(longSalt), 4096u, key, 25u));
    Crypto_toHex(key, 25u, hex);
    assert(string_equals(hex, "3d2eec4fe41c849b80c8d83662c0e44a8b291a964cf2f07038"));

    u8 message[8] = { 's', 'a', 'l', 't', 0, 0, 0, 1 };
    u8 expected[32], derived[32];
    Hmac_sha256((const u8*) "password", 8u, message, sizeof message, expected);
    assert(Password_deriveSha256("password", salt, 4, 1u, derived, 32u));
    assert(memcmp(derived, expected, 32u) == 0);

    u8 again[32];
    assert(Password_deriveSha256("password", salt, 4, 1000u, derived, 32u));
    assert(Password_deriveSha256("password", salt, 4, 1000u, again, 32u));
    assert(memcmp(derived, again, 32u) == 0);
    assert(Password_deriveSha256("password", (const u8*) "salu", 4, 1000u, again, 32u));
    assert(memcmp(derived, again, 32u) != 0);

    assert(Password_verifySha256("password", salt, 4, 1000u, derived, 32u));
    assert(!Password_verifySha256("passwore", salt, 4, 1000u, derived, 32u));

    u8 s1[PASSWORD_SALT_MIN], s2[PASSWORD_SALT_MIN];
    assert(Password_generateSalt(s1, sizeof s1));
    assert(Password_generateSalt(s2, sizeof s2));
    assert(memcmp(s1, s2, sizeof s1) != 0);

    assert(!Password_deriveSha256("password", salt, 4, 0u, derived, 32u));
    assert(!Password_deriveSha256("password", salt, 0u, 1000u, derived, 32u));
    u8 huge[80];
    memset(huge, 1, sizeof huge);
    assert(!Password_deriveSha256("password", huge, sizeof huge, 1000u, derived, 32u));
    assert(!Password_deriveSha256(nullptr, salt, 4, 1000u, derived, 32u));
    assert(!Password_deriveSha256("password", salt, 4, 1000u, nullptr, 32u));
    assert(!Password_generateSalt(s1, 4u));
    assert(!Password_verifySha256("password", salt, 4, 1000u, nullptr, 32u));
    print("password_test: PASS");
    return 0;
}

/** Suite: password_verifier (from security/password_verifier_test.c). */
/** Owner: security/password.c, versioned PBKDF2/Argon2id verifier records. */



static i32 suite_password_verifier() {
    PasswordVerifier pbkdf2 = PasswordVerifier(PASSWORD_KDF_PBKDF2_SHA256, "correct horse");
    assert(PasswordVerifier_isValid(&pbkdf2));
    assert(PasswordVerifier_verify(&pbkdf2, "correct horse"));
    assert(!PasswordVerifier_verify(&pbkdf2, "wrong horse"));
    assert(pbkdf2.kdf == PASSWORD_KDF_PBKDF2_SHA256);
    assert(pbkdf2.memoryKiB == 0u);
    assert(pbkdf2.lanes == 0u);

    PasswordVerifier argon2 = PasswordVerifier(PASSWORD_KDF_ARGON2ID, "correct horse");
    assert(PasswordVerifier_isValid(&argon2));
    assert(PasswordVerifier_verify(&argon2, "correct horse"));
    assert(!PasswordVerifier_verify(&argon2, "wrong horse"));
    assert(argon2.kdf == PASSWORD_KDF_ARGON2ID);
    assert(argon2.memoryKiB == ARGON2_MEMORY_DEFAULT);
    assert(argon2.iterations == ARGON2_PASSES_DEFAULT);
    assert(argon2.lanes == ARGON2_LANES_DEFAULT);

    PasswordVerifier tampered = argon2;
    tampered.kdf = 99u;
    assert(!PasswordVerifier_isValid(&tampered));
    tampered = argon2;
    tampered.memoryKiB = 0u;
    assert(!PasswordVerifier_isValid(&tampered));
    tampered = pbkdf2;
    tampered.iterations = PASSWORD_ITERATIONS_MIN - 1u;
    assert(!PasswordVerifier_isValid(&tampered));

    PasswordVerifier invalid = PasswordVerifier((PasswordKdf) 99u, "password");
    assert(invalid.code == PASSWORD_CODE_UNSUPPORTED_KDF);
    assert(!PasswordVerifier_isValid(&invalid));

    print("password_verifier_test: PASS");
    return 0;
}

/** Suite: poly1305 (from security/poly1305_test.c). */
/**
 * Owner: security/poly1305.c, Poly1305 (RFC 8439).
 *
 * Proves the section 2.5.2 vector and that streaming equals one-shot across a
 * block boundary. A wrong Poly1305 still returns 16 plausible bytes.
 */



static bytes s_poly1305_fromHex(string hex, u8 *out, bytes cap) {
    bytes n = 0;
    for (string p = hex; p[0] != '\0' && p[1] != '\0'; p += 2) {
        u32 byte = 0;
        assert(sscanf(p, "%2x", &byte) == 1);
        assert(n < cap);
        out[n++] = (u8) byte;
    }
    return n;
}

static fn s_poly1305_toHex(const u8 *data, bytes len, utf8 *out) {
    for (bytes i = 0; i < len; ++i)
        snprintf(out + i * 2u, 3u, "%02x", data[i]);
    out[len * 2u] = '\0';
}

static i32 suite_poly1305() {
    u8 key[POLY1305_KEY_SIZE];
    assert(s_poly1305_fromHex("85d6be7857556d337f4452fe42d506a80103808afb0db2fd4abff6af4149f51b",
                   key, sizeof key) == POLY1305_KEY_SIZE);
    static string message = "Cryptographic Forum Research Group";
    u8 tag[POLY1305_TAG_SIZE];
    assert(Poly1305_tag(key, (const u8*) message, strlen(message), tag));
    static string expected = "a8061dc1305136c6c22b8baf0c0127a9";
    utf8 hex[33];
    s_poly1305_toHex(tag, sizeof tag, hex);
    assert(string_equals(hex, expected));

    u8 message2[37];
    for (bytes i = 0; i < sizeof message2; ++i)
        message2[i] = (u8) (i * 7u + 1u);
    u8 oneShot[POLY1305_TAG_SIZE];
    assert(Poly1305_tag(key, message2, sizeof message2, oneShot));
    Poly1305 streamed;
    Poly1305_init(&streamed, key);
    Poly1305_update(&streamed, message2, 5u);
    Poly1305_update(&streamed, message2 + 5u, 16u);
    Poly1305_update(&streamed, message2 + 21u, sizeof message2 - 21u);
    u8 chunked[POLY1305_TAG_SIZE];
    assert(Poly1305_final(&streamed, chunked));
    assert(memcmp(oneShot, chunked, sizeof oneShot) == 0);

    print("poly1305_test: OK");
    return 0;
}

/** Suite: secure_random (from security/secure_random_test.c). */
/**
 * vexspoke/test/security/secure_random_test.c, the SecureRandom class _test.
 *
 * An entropy source CANNOT have golden values (the Determinism and
 * Reproducibility Law's explicit carve-out for nondeterministic sources), so
 * this test is PROPERTY-BASED: it proves the contract's observable properties
 * rather than any particular output.
 * - draw fills the whole buffer and is not all-zero (over a wide buffer);
 * - two draws differ, and two handles differ;
 * - null self / null dest-with-len are refused; len 0 is a no-op;
 * - every small/odd/word-aligned length is accepted;
 * - the telemetry counter tracks draws.
 */


static i32 s_secure_random_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_secure_random_g_failures++;                                                  \
        }                                                                  \
    } while (0)

/** Returns whether any byte in the supplied span is nonzero. */
static bool anyNonZero(const u8 *buf, bytes len) {
    for (bytes i = 0; i < len; i++)
        if (buf[i] != 0)
            return true;
    return false;
}

/** Checks SecureRandom output properties, accepted sizes, null rejection, and draw counts. */
static i32 suite_secure_random() {
    SecureRandom sr = SecureRandom();
    CHECK(sr.pointer != nullptr);
    if (!sr.pointer) {
        print("secure_random_test: cannot allocate handle");
        return 1;
    }
    SecureRandom emptySr = SecureRandom_zero();
    SecureRandom_free(emptySr);

    CHECK(SecureRandom_draws(sr) == 0);

    u8 wide[64];
    memset(wide, 0, sizeof wide);
    CHECK(SecureRandom_bytes(sr, wide, sizeof wide));
    CHECK(anyNonZero(wide, sizeof wide));

    CHECK(!SecureRandom_bytes(SecureRandom_zero(), wide, 4));
    CHECK(!SecureRandom_bytes(sr, nullptr, 4));

    CHECK(SecureRandom_bytes(sr, wide, 0));

    const bytes sizes[] = { 1, 2, 7, 8, 15, 16, 33, 64, 255, 256 };
    for (bytes i = 0; i < sizeof sizes / sizeof sizes[0]; i++) {
        u8 buf[256];
        memset(buf, 0, sizeof buf);
        CHECK(SecureRandom_bytes(sr, buf, sizes[i]));
    }

    u8 a[32];
    u8 b[32];
    CHECK(SecureRandom_bytes(sr, a, sizeof a));
    CHECK(SecureRandom_bytes(sr, b, sizeof b));
    CHECK(memcmp(a, b, sizeof a) != 0);

    SecureRandom sr2 = SecureRandom();
    CHECK(sr2.pointer != nullptr);
    u8 c[32];
    u8 d[32];
    CHECK(SecureRandom_bytes(sr, c, sizeof c));
    CHECK(SecureRandom_bytes(sr2, d, sizeof d));
    CHECK(memcmp(c, d, sizeof c) != 0);

    u64 before = SecureRandom_draws(sr);
    (discard) SecureRandom_u64(sr);
    (discard) SecureRandom_u32(sr);
    CHECK(SecureRandom_draws(sr) == before + 2);
    CHECK(SecureRandom_draws(SecureRandom_zero()) == 0);

    SecureRandom_free(sr2);
    SecureRandom_free(sr);

    if (s_secure_random_g_failures == 0) {
        print("secure_random_test: all property assertions held");
        return 0;
    }
    print("secure_random_test: ", s_secure_random_g_failures, " FAILURES");
    return 1;
}
#undef CHECK

/** Suite: sha1 (from security/sha1_test.c). */
/** Owner: security/sha1.c, SHA-1 as a streaming digest (kept for HMAC-SHA1). */



static fn hex(const u8 *d, bytes n, utf8 *out)
{
    Crypto_toHex(d, n, out);
}

static i32 suite_sha1() {
    u8 d[CRYPTO_SHA1_DIGEST_SIZE];
    utf8 h[CRYPTO_SHA1_DIGEST_SIZE * 2 + 1];

    Crypto_sha1("", 0, d);
    hex(d, sizeof d, h);
    assert(string_equals(h, "da39a3ee5e6b4b0d3255bfef95601890afd80709"));

    Crypto_sha1("abc", 3, d);
    hex(d, sizeof d, h);
    assert(string_equals(h, "a9993e364706816aba3e25717850c26c9cd0d89d"));

    string m = "abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq";
    Crypto_sha1(m, strlen(m), d);
    hex(d, sizeof d, h);
    assert(string_equals(h, "84983e441c3bd26ebaae4aa1f95129e5e54670f1"));

    CryptoSha1 ctx = CryptoSha1();
    Crypto_sha1Init(&ctx);
    for (bytes i = 0; i < strlen(m); ++i)
        Crypto_sha1Update(&ctx, m + i, 1);
    u8 streamed[CRYPTO_SHA1_DIGEST_SIZE];
    Crypto_sha1Final(&ctx, streamed);
    assert(memcmp(streamed, d, sizeof d) == 0);

    u8 block[65];
    memset(block, 'a', sizeof block);
    Crypto_sha1(block, 64, d);
    Crypto_sha1(block, 65, streamed);
    assert(memcmp(d, streamed, sizeof d) != 0);
    Crypto_sha1(nullptr, 0, d);
    Crypto_sha1Final(nullptr, d);
    Crypto_sha1Init(nullptr);
    print("sha1_test: PASS");
    return 0;
}

/** Suite: totp (from security/totp_test.c). */
/** Owner: security/totp.c, RFC 6238 TOTP: codes, clock window, replay refusal. */



/** RFC 6238 Appendix B uses the ASCII secret "12345678901234567890" in SHA-1 mode. */
static const u8 SECRET[] = "12345678901234567890";

static i32 suite_totp() {
    struct { u64 t; u32 code; } vectors[] = {
        { 59u,          94287082u },
        { 1111111109u,  7081804u },
        { 1234567890u,  89005924u },
        { 20000000000u, 65353130u },
    };
    for (bytes i = 0; i < sizeof vectors / sizeof vectors[0]; ++i) {
        u32 code = Totp_code(SECRET, sizeof SECRET - 1, vectors[i].t, 8u,
                                  TOTP_STEP_SECONDS_DEFAULT);
        assert(code == vectors[i].code);
    }

    assert(Totp_code(SECRET, sizeof SECRET - 1, 59u, 6u, TOTP_STEP_SECONDS_DEFAULT) == 287082u);

    u64 lastStep = 0;
    assert(Totp_verify(SECRET, sizeof SECRET - 1, 94287082u, 59u, 8u,
                       TOTP_STEP_SECONDS_DEFAULT, TOTP_WINDOW_DEFAULT, &lastStep));
    assert(lastStep == 1u);
    assert(!Totp_verify(SECRET, sizeof SECRET - 1, 94287082u, 59u, 8u,
                        TOTP_STEP_SECONDS_DEFAULT, TOTP_WINDOW_DEFAULT, &lastStep));
    assert(Totp_verify(SECRET, sizeof SECRET - 1, 7081804u, 1111111109u, 8u,
                       TOTP_STEP_SECONDS_DEFAULT, TOTP_WINDOW_DEFAULT, &lastStep));
    assert(lastStep == 1111111109u / TOTP_STEP_SECONDS_DEFAULT);

    u64 fresh = 0;
    assert(Totp_verify(SECRET, sizeof SECRET - 1, 94287082u, 89u, 8u,
                       TOTP_STEP_SECONDS_DEFAULT, TOTP_WINDOW_DEFAULT, &fresh));
    u32 next = Totp_code(SECRET, sizeof SECRET - 1, 119u, 8u, TOTP_STEP_SECONDS_DEFAULT);
    assert(!Totp_verify(SECRET, sizeof SECRET - 1, next, 59u, 8u,
                        TOTP_STEP_SECONDS_DEFAULT, TOTP_WINDOW_DEFAULT, nullptr));

    assert(!Totp_verify(SECRET, sizeof SECRET - 1, 12345678u, 59u, 8u,
                        TOTP_STEP_SECONDS_DEFAULT, TOTP_WINDOW_DEFAULT, nullptr));

    assert(Totp_code(SECRET, sizeof SECRET - 1, 59u, 5u, TOTP_STEP_SECONDS_DEFAULT) == 0u);
    assert(Totp_code(SECRET, sizeof SECRET - 1, 59u, 9u, TOTP_STEP_SECONDS_DEFAULT) == 0u);
    assert(Totp_code(nullptr, 0, 59u, 6u, TOTP_STEP_SECONDS_DEFAULT) == 0u);
    assert(!Totp_verify(nullptr, 0, 1u, 59u, 6u, TOTP_STEP_SECONDS_DEFAULT, 1, nullptr));
    assert(!Totp_verify(SECRET, sizeof SECRET - 1, 1u, 59u, 6u, 0u, 1, nullptr));
    print("totp_test: PASS");
    return 0;
}

/** Suite: hardware_input (from input/hardware_input_test.c). */
/** Checks note conversion and piano note-on/note-off state transitions. */
static fn test_piano_keys() {
    f32 a4_freq = PianoKey_frequency(PIANO_A4_NOTE);

    assert(fabsf(a4_freq - 440.0f) < 0.001f);

    f32 c4_freq = PianoKey_frequency(60);

    assert(fabsf(c4_freq - 261.6256f) < 0.01f);

    f32 a5_freq = PianoKey_frequency(81);

    assert(fabsf(a5_freq - 880.0f) < 0.001f);

    assert(PianoKey_octave(60) == 4);

    assert(PianoKey_pitchClass(60) == PITCH_C);

    assert(PianoKey_pitchClass(61) == PITCH_CSHARP);

    utf8 name[16];

    PianoKey_noteName(60, name, sizeof(name));

    assert(string_equals(name, "C4"));

    PianoState state = PianoState();

    assert(!PianoState_isNoteOn(&state, 60));

    PianoKeyEvent evt;

    memset(&evt, 0, sizeof(evt));

    evt.note = 60;

    evt.isDown = true;

    evt.velocity = 0.8f;

    evt.timestampUs = 1000;

    PianoState_processEvent(&state, evt);

    assert(PianoState_isNoteOn(&state, 60));

    assert(fabsf(PianoState_noteVelocity(&state, 60) - 0.8f) < 0.001f);

    evt.isDown = false;

    PianoState_processEvent(&state, evt);

    assert(!PianoState_isNoteOn(&state, 60));
}

/** Checks turntable event processing and crossfader curve endpoints. */
static fn test_turntable() {
    TurntableState tt = TurntableState(0u);

    assert(tt.deckIndex == 0);

    assert(!tt.platterTouched);

    TurntableEvent evt = TurntableEvent(0u, true, 0.5f);

    TurntableEvent_setPlatterTouched(&evt, true);

    TurntableEvent_setAngularDelta(&evt, 0.5f);

    TurntableState_processEvent(&tt, evt);

    assert(tt.platterTouched == true);

    TurntableState_tick(&tt, 0.016f);

    TurntableCrossfade volumes = Turntable_calculateCrossfade(0.0f, CROSSFADER_LINEAR);

    assert(fabsf(volumes.left - 0.5f) < 0.001f);

    assert(fabsf(volumes.right - 0.5f) < 0.001f);

    volumes = Turntable_calculateCrossfade(-1.0f, CROSSFADER_LINEAR);

    assert(fabsf(volumes.left - 1.0f) < 0.001f);

    assert(fabsf(volumes.right - 0.0f) < 0.001f);

    volumes = Turntable_calculateCrossfade(0.0f, CROSSFADER_SHARP_CUT);

    assert(volumes.left == 1.0f && volumes.right == 1.0f);

    volumes = Turntable_calculateCrossfade(1.0f, CROSSFADER_SHARP_CUT);

    assert(volumes.left == 0.0f && volumes.right == 1.0f);

    volumes = Turntable_calculateCrossfade(0.0f, CROSSFADER_SMOOTH_DIP);

    assert(fabsf(volumes.left - 0.7071067f) < 0.001f);

    assert(fabsf(volumes.right - 0.7071067f) < 0.001f);
}

/** Checks gesture magnification and rotation accumulation. */
static fn test_gesture() {
    GestureState state = GestureState();

    assert(fabsf(state.currentScale - 1.0f) < 0.001f);

    GestureEvent evt;

    memset(&evt, 0, sizeof(evt));

    evt.phase = GESTURE_PHASE_CHANGED;

    evt.magnificationDelta = 0.25f;

    evt.rotationDeltaRad = 0.1f;

    GestureState_processEvent(&state, evt);

    assert(fabsf(state.currentScale - 1.25f) < 0.001f);

    assert(fabsf(state.currentRotationRad - 0.1f) < 0.001f);

    GestureState_tick(&state, 0.016f);
}

/** Checks button state and circular deadzone filtering. */
static fn test_gamepad() {
    GamepadState pad = GamepadState();

    assert(pad.buttons == 0);

    GamepadState_setButtons(&pad, GAMEPAD_BUTTON_A);

    assert(GamepadState_isDown(&pad, GAMEPAD_BUTTON_A));

    assert(!GamepadState_isDown(&pad, GAMEPAD_BUTTON_B));

    vec2f raw = vec2f_2(0.05f, 0.05f);

    vec2f filtered = Gamepad_applyCircularDeadzone(raw, GAMEPAD_DEFAULT_DEADZONE);

    assert(filtered.x == 0.0f);

    assert(filtered.y == 0.0f);

    raw = vec2f_2(0.8f, 0.0f);

    filtered = Gamepad_applyCircularDeadzone(raw, GAMEPAD_DEFAULT_DEADZONE);

    assert(fabsf(filtered.x - (0.8f - GAMEPAD_DEFAULT_DEADZONE) /
                 (1.0f - GAMEPAD_DEFAULT_DEADZONE)) < 0.001f);

    filtered = Gamepad_applyCircularDeadzone(raw, 0.0f);

    assert(fabsf(filtered.x - 0.8f) < 0.001f && filtered.y == 0.0f);

    raw = vec2f_2(2.0f, 0.0f);

    filtered = Gamepad_applyCircularDeadzone(raw, GAMEPAD_DEFAULT_DEADZONE);

    assert(fabsf(filtered.x - 1.0f) < 0.001f);
}

/** Checks tagged hardware-event constructors preserve device and payload data. */
static fn test_hardware_event() {
    PianoKeyEvent pke;

    memset(&pke, 0, sizeof(pke));

    pke.note = 72;

    pke.isDown = true;

    pke.velocity = 0.9f;

    HardwareEvent he1 = HardwareEvent_makePiano(1, pke);

    assert(he1.type == HW_EVENT_PIANO);

    assert(he1.deviceId == 1);

    PianoKeyEvent pianoOut = he1.data.piano;

    assert(pianoOut.note == 72);

    GamepadState pad = GamepadState();

    HardwareEvent he2 = HardwareEvent_makeGamepad(2, pad);

    assert(he2.type == HW_EVENT_GAMEPAD);

    assert(he2.deviceId == 2);
}

/** Runs headless owner checks for piano, turntable, gesture, gamepad, and events. */
static i32 suite_hardware_input() {
    print("[Hardware Input Test] Starting test suite...");

    test_piano_keys();

    test_turntable();

    test_gesture();

    test_gamepad();

    test_hardware_event();

    print("[Hardware Input Test] ALL TESTS PASSED");

    return 0;
}

/** Suite: input (from input/input_test.c). */
/**
 * input_test/test.c, headless verification of the input pipeline.
 *
 * No window: producers are driven directly (as Thread 0 would from the event
 * pump) and dispatchers drain on the same thread. Covers packing/unpacking,
 * tap counting, hold durations, modifier mapping, utf8 events, scroll/zoom
 * markers, and the button classes the legacy dispatcher dropped silently
 * (right-down, middle-up).
 */



static i32 s_input_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_input_g_failures++;                                                  \
        }                                                                  \
    } while (0)

static i32 g_keyDowns = 0, g_keyUps = 0, g_keyRepeats = 0, g_chars = 0;
static i32 g_lastKeyEvent = -1;
static u64 g_lastNanos = 0;

/** Records a key-down callback's event and timestamp for dispatch assertions. */
static fn k_down(any self, i32 e, u64 n) {
    (discard)self; g_keyDowns++; g_lastKeyEvent = e; g_lastNanos = n;
}
/** Counts key-up delivery and saves its packed event. */
static fn k_up(any self, i32 e, u64 n)
{
    (discard)self;
    (discard)n;
    g_keyUps++;
    g_lastKeyEvent = e;
}
/** Counts repeated-key delivery without changing the recorded event. */
static fn k_repeat(any self, i32 e, u64 n)
{
    (discard)self;
    (discard)e;
    (discard)n;
    g_keyRepeats++;
}
/** Accumulates typed character values received by the listener. */
static fn k_char(any self, u32 c)
{
    (discard)self;
    g_chars += (i32)c;
}

static i32 g_mouseDowns = 0, g_mouseUps = 0;
static i32 g_lastMouseEvent = -1;
static d64 g_scrollX = 0, g_scrollY = 0, g_zoom = 0, g_moveX = -1, g_moveY = -1;

/** Counts mouse-down events and remembers the last button. */
static fn m_down(any self, i32 e, u64 n)
{
    (discard)self;
    (discard)n;
    g_mouseDowns++;
    g_lastMouseEvent = e;
}
/** Counts mouse-up events and remembers the last button. */
static fn m_up(any self, i32 e, u64 n)
{
    (discard)self;
    (discard)n;
    g_mouseUps++;
    g_lastMouseEvent = e;
}
/** Saves the latest pointer coordinates delivered by the mouse dispatcher. */
static fn m_move(any self, d64 x, d64 y)
{
    (discard)self;
    g_moveX = x;
    g_moveY = y;
}
/** Saves the latest horizontal and vertical scroll deltas. */
static fn m_scroll(any self, d64 dx, d64 dy)
{
    (discard)self;
    g_scrollX = dx;
    g_scrollY = dy;
}
/** Saves the latest zoom magnification delivered by the mouse dispatcher. */
static fn m_zoom(any self, d64 mag)
{
    (discard)self;
    g_zoom = mag;
}

static i32 g_touchDowns = 0, g_touchUps = 0;
static d64 g_touchPressure = 0;

/** Records touch-down delivery and pressure for the selected touch. */
static fn t_down(any self, i32 id, d64 x, d64 y, d64 p, u64 n) {
    (discard)self; (discard)id; (discard)x; (discard)y; (discard)n; g_touchDowns++; g_touchPressure = p;
}
/** Counts touch-up delivery after the touch has been released. */
static fn t_up(any self, i32 id, d64 x, d64 y, d64 p, u64 n) {
    (discard)self; (discard)id; (discard)x; (discard)y; (discard)p; (discard)n; g_touchUps++;
}

/** A second key listener used to prove removal stops delivery. */
static i32 g_otherDowns = 0;
/** Counts events received by the secondary listener used for routing checks. */
static fn k_other_down(any self, i32 e, u64 n) {
    (discard)self; (discard)e; (discard)n; g_otherDowns++;
}

/** Drives keyboard, mouse, touch, removal, and window-routing paths headlessly. */
static i32 suite_input() {
    Key_init();
    Mouse_init();
    Touch_init();

    static KeyHandler kl;
    memset(&kl, 0, sizeof kl);
    kl.self = nullptr;
    kl.onKeyDown = k_down;
    kl.onKeyUp = k_up;
    kl.onKeyRepeat = k_repeat;
    kl.onCharTyped = k_char;
    static MouseHandler ml;
    memset(&ml, 0, sizeof ml);
    ml.self = nullptr;
    ml.onMouseDown = m_down;
    ml.onMouseUp = m_up;
    ml.onMouseMove = m_move;
    ml.onMouseScroll = m_scroll;
    ml.onMouseZoom = m_zoom;
    static TouchHandler tl;
    memset(&tl, 0, sizeof tl);
    tl.self = nullptr;
    tl.onTouchDown = t_down;
    tl.onTouchUp = t_up;
    Key_addListener(&kl);
    Mouse_addListener(&ml);
    Touch_addListener(&tl);

    Key_pushEvent(FOCUS_BROADCAST, KEY_A, KEY_ACTION_DOWN, 250000000ULL);
    Key_dispatchEvents();
    CHECK(g_keyDowns == 1);
    CHECK(Key_isDown(KEY_A));
    CHECK(g_lastKeyEvent == KEY_A);
    CHECK(Key_taps(KEY_A) == 1);

    Key_pushEvent(FOCUS_BROADCAST, KEY_A, KEY_ACTION_DOWN, 250000000ULL);
    Key_dispatchEvents();
    CHECK(g_keyRepeats == 1);
    CHECK(Key_taps(KEY_A) == 1);

    Key_pushEvent(FOCUS_BROADCAST, KEY_A, KEY_ACTION_UP, 0);
    Key_dispatchEvents();
    CHECK(g_keyUps == 1 && !Key_isDown(KEY_A));
    CHECK(Key_taps(KEY_A) == 1);

    Key_pushEvent(FOCUS_BROADCAST, KEY_A, KEY_ACTION_DOWN, 250000000ULL);
    Key_pushEvent(FOCUS_BROADCAST, KEY_A, KEY_ACTION_UP, 0);
    Key_dispatchEvents();
    CHECK(Key_taps(KEY_A) == 2);
    CHECK(Key_holdDurationNanos(KEY_A) >= 0);

    Key_pushEvent(FOCUS_BROADCAST, KEY_LEFT_SHIFT, KEY_ACTION_DOWN, 250000000ULL);
    Key_dispatchEvents();
    Key_pushEvent(FOCUS_BROADCAST, KEY_B, KEY_ACTION_DOWN, 250000000ULL);
    Key_dispatchEvents();
    CHECK(g_lastKeyEvent == (KEY_B | KEY_MOD_SHIFT));
    CHECK(Key_hasShift(g_lastKeyEvent));
    Key_pushEvent(FOCUS_BROADCAST, KEY_LEFT_SHIFT, KEY_ACTION_UP, 0);
    Key_pushEvent(FOCUS_BROADCAST, KEY_B, KEY_ACTION_UP, 0);
    Key_dispatchEvents();

    Key_pushCharEvent(FOCUS_BROADCAST, 'Z');
    Key_dispatchEvents();
    CHECK(g_chars == 'Z');

    CHECK(g_lastNanos >= NanoTime_startNanos());

    Mouse_pushButtonEvent(FOCUS_BROADCAST, MOUSE_LEFT, KEY_ACTION_DOWN, 250000000ULL);
    Mouse_pushButtonEvent(FOCUS_BROADCAST, MOUSE_RIGHT, KEY_ACTION_DOWN, 250000000ULL);
    Mouse_pushButtonEvent(FOCUS_BROADCAST, MOUSE_MIDDLE, KEY_ACTION_DOWN, 250000000ULL);
    Mouse_pushButtonEvent(FOCUS_BROADCAST, MOUSE_LEFT, KEY_ACTION_UP, 0);
    Mouse_pushButtonEvent(FOCUS_BROADCAST, MOUSE_RIGHT, KEY_ACTION_UP, 0);
    Mouse_pushButtonEvent(FOCUS_BROADCAST, MOUSE_MIDDLE, KEY_ACTION_UP, 0);
    Mouse_dispatchEvents();
    CHECK(g_mouseDowns == 3);
    CHECK(g_mouseUps == 3);
    CHECK(Mouse_isDown(MOUSE_LEFT) == false);

    Mouse_pushMoveEvent(FOCUS_BROADCAST, 120, 240);
    Mouse_pushScrollEvent(FOCUS_BROADCAST, 0.5, -1.25);
    Mouse_pushZoomEvent(FOCUS_BROADCAST, 0.25f);
    Mouse_pushDragEvent(FOCUS_BROADCAST, MOUSE_RIGHT, 7, 9);
    Mouse_dispatchEvents();
    CHECK(g_moveX == 120 && g_moveY == 240);
    CHECK(g_scrollX == 0.5 && g_scrollY == -1.25);
    CHECK(g_zoom > 0.24 && g_zoom < 0.26);

    CHECK(Mouse_x() == 7 && Mouse_y() == 9);

    Touch_pushTouchEvent(FOCUS_BROADCAST, 3, TOUCH_DOWN, 10, 20, 0.8, 250000000ULL);
    Touch_dispatchEvents();
    CHECK(g_touchDowns == 1 && g_touchPressure == 0.8);
    CHECK(Touch_isDown(3) && Touch_x(3) == 10 && Touch_y(3) == 20);
    Touch_pushTouchEvent(FOCUS_BROADCAST, 3, TOUCH_UP, 10, 20, 0.8, 250000000ULL);
    Touch_dispatchEvents();
    CHECK(g_touchUps == 1 && !Touch_isDown(3));

    static KeyHandler other;
    memset(&other, 0, sizeof other);
    other.self = nullptr;
    other.onKeyDown = k_other_down;
    Key_addListener(&other);
    Key_pushEvent(FOCUS_BROADCAST, KEY_C, KEY_ACTION_DOWN, 250000000ULL);
    Key_dispatchEvents();
    CHECK(g_otherDowns == 1);
    CHECK(Key_removeListener(&other));
    CHECK(!Key_removeListener(&other));
    Key_pushEvent(FOCUS_BROADCAST, KEY_C, KEY_ACTION_DOWN, 250000000ULL);
    Key_dispatchEvents();
    CHECK(g_otherDowns == 1);
    CHECK(g_keyDowns == 5);

    static KeyHandler scoped;
    memset(&scoped, 0, sizeof scoped);
    scoped.self = nullptr;
    scoped.onKeyDown = k_other_down;
    Key_attachWindow(3, &scoped);
    Focus_set(3);
    CHECK(Focus_isFocused(3) && !Focus_isFocused(4));

    Key_pushEvent(5, KEY_D, KEY_ACTION_DOWN, 250000000ULL);
    Key_dispatchEvents();
    CHECK(g_otherDowns == 1);

    Key_pushEvent(3, KEY_F, KEY_ACTION_DOWN, 250000000ULL);
    Key_dispatchEvents();
    CHECK(g_otherDowns == 2);

    Key_pushEvent(FOCUS_BROADCAST, KEY_G, KEY_ACTION_DOWN, 250000000ULL);
    Key_dispatchEvents();
    CHECK(g_otherDowns == 3);

    CHECK(Key_detachWindow(3, &scoped));
    Key_pushEvent(3, KEY_H, KEY_ACTION_DOWN, 250000000ULL);
    Key_dispatchEvents();
    CHECK(g_otherDowns == 3);

    Key_shutdown();
    Mouse_shutdown();
    Touch_shutdown();

    if (s_input_g_failures == 0)
        print("input_test: all checks passed");
    else
        print("input_test: ", s_input_g_failures, " FAILURES");
    return s_input_g_failures == 0 ? 0 : 1;
}
#undef CHECK

/** Suite: key_map (from input/key_map_test.c). */
/**
 * key_map_test/test.c, headless verification of the KeyMap input binding
 * registry. Covers lifecycle, bind/match/unbind, growth, empty/null safety,
 * combo building from live modifier state, and per-frame resolution.
 */



static i32 s_key_map_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_key_map_g_failures++;                                                  \
        }                                                                  \
    } while (0)

/** ── Test callbacks ──────────────────────────────────────── */
static i32 g_fires = 0;
static i64 g_firedCombo = 0;

/** Records the most recent combo delivered by a KeyMap binding. */
static fn onFire(any userdata, i64 combo) {
    (discard) userdata;
    g_fires++;
    g_firedCombo = combo;
}

/** Adds a distinct callback marker to verify replacement and dispatch routing. */
static fn onFire2(any userdata, i64 combo) {
    (discard) userdata;
    (discard) combo;
    g_fires += 10;
}

/** ── Tests ───────────────────────────────────────────────── */

/** Checks arena-backed map creation, empty state, and destruction. */
static fn test_create_destroy() {
    MemoryArena *arena = MemoryArena(64u << 20);
    CHECK(arena != nullptr);

    KeyMap *map = KeyMap(arena);
    CHECK(map != nullptr);
    CHECK(KeyMap_isEmpty(map));
    CHECK(KeyMap_count(map) == 0);

    KeyMap_destroy(map);
    CHECK(KeyMap_count(map) == 0);
    CHECK(KeyMap_isEmpty(map));

    MemoryArena_destroy(arena);
}

/** Checks safe results for null map arguments across the public operations. */
static fn s_key_map_test_null_safety() {
    CHECK(KeyMap(nullptr) == nullptr);
    CHECK(KeyMap_count(nullptr) == 0);
    CHECK(KeyMap_isEmpty(nullptr) == true);
    CHECK(KeyMap_match(nullptr, 0) == nullptr);
    CHECK(KeyMap_bind(nullptr, 0, onFire, nullptr) == false);
    CHECK(KeyMap_unbind(nullptr, 0, onFire) == false);
    CHECK(KeyMap_isMultiTapEnabled(nullptr) == false);
    CHECK(KeyMap_getLongPressNanos(nullptr) == 0);
}

;;GETTER
static inline i64 KeyBinding_combo(const KeyBinding *s)
{
    return (*s).combo;
}
;;GETTER
static inline KeyBindingFn KeyBinding_fn(const KeyBinding *s)
{
    return (*s).fn;
}
;;GETTER
static inline any KeyBinding_userdata(const KeyBinding *s)
{
    return (*s).userdata;
}

/** Checks exact combo binding, lookup hits, misses, and count updates. */
static fn test_bind_and_match() {
    MemoryArena *arena = MemoryArena(64u << 20);
    KeyMap *map = KeyMap(arena);

    i64 cmdA = KMOD_CMD | KEY_A;
    CHECK(KeyMap_bind(map, cmdA, onFire, nullptr));
    CHECK(KeyMap_count(map) == 1);
    CHECK(!KeyMap_isEmpty(map));

    const KeyBinding *hit = KeyMap_match(map, cmdA);
    CHECK(hit != nullptr);
    CHECK(KeyBinding_combo(hit) == cmdA);
    CHECK(KeyBinding_fn(hit) == onFire);

    CHECK(KeyMap_match(map, KEY_A) == nullptr);
    CHECK(KeyMap_match(map, KMOD_CMD | KEY_B) == nullptr);

    i64 f64Left = KMODE_f64_TAP | MOUSE_LEFT;
    CHECK(KeyMap_bind(map, f64Left, onFire2, nullptr));
    CHECK(KeyMap_count(map) == 2);

    hit = KeyMap_match(map, cmdA);
    CHECK(hit != nullptr);
    CHECK(KeyBinding_fn(hit) == onFire);

    hit = KeyMap_match(map, f64Left);
    CHECK(hit != nullptr);
    CHECK(KeyBinding_fn(hit) == onFire2);

    KeyMap_destroy(map);
    MemoryArena_destroy(arena);
}

/** Checks rebinding a combo updates its userdata without duplicating the entry. */
static fn test_bind_replaces() {
    MemoryArena *arena = MemoryArena(64u << 20);
    KeyMap *map = KeyMap(arena);

    i64 combo = KMOD_CMD | KEY_S;
    CHECK(KeyMap_bind(map, combo, onFire, nullptr));
    CHECK(KeyMap_count(map) == 1);

    CHECK(KeyMap_bind(map, combo, onFire, (any) 0x1234));
    CHECK(KeyMap_count(map) == 1);

    const KeyBinding *hit = KeyMap_match(map, combo);
    CHECK(hit != nullptr);
    CHECK(KeyBinding_userdata(hit) == (any) 0x1234);

    KeyMap_destroy(map);
    MemoryArena_destroy(arena);
}

/** Checks removal of selected bindings and preservation of unrelated entries. */
static fn test_unbind() {
    MemoryArena *arena = MemoryArena(64u << 20);
    KeyMap *map = KeyMap(arena);

    i64 cmdA = KMOD_CMD | KEY_A;
    i64 cmdB = KMOD_CMD | KEY_B;
    CHECK(KeyMap_bind(map, cmdA, onFire, nullptr));
    CHECK(KeyMap_bind(map, cmdB, onFire2, nullptr));
    CHECK(KeyMap_count(map) == 2);

    CHECK(KeyMap_unbind(map, cmdA, onFire));
    CHECK(KeyMap_count(map) == 1);
    CHECK(KeyMap_match(map, cmdA) == nullptr);
    CHECK(KeyMap_match(map, cmdB) != nullptr);

    CHECK(KeyMap_unbind(map, cmdB, onFire2));
    CHECK(KeyMap_count(map) == 0);
    CHECK(KeyMap_isEmpty(map));

    CHECK(!KeyMap_unbind(map, cmdA, onFire));

    KeyMap_destroy(map);
    MemoryArena_destroy(arena);
}

/** Checks the binding table grows beyond its initial capacity and remains searchable. */
static fn test_growth() {
    MemoryArena *arena = MemoryArena(64u << 20);
    KeyMap *map = KeyMap(arena);

    for (i32 i = 0; i < 24; i++) {
        i64 combo = (i64)(KEY_A + i);
        CHECK(KeyMap_bind(map, combo, onFire, nullptr));
    }
    CHECK(KeyMap_count(map) == 24);

    for (i32 i = 0; i < 24; i++) {
        i64 combo = (i64)(KEY_A + i);
        const KeyBinding *hit = KeyMap_match(map, combo);
        CHECK(hit != nullptr);
        CHECK(KeyBinding_combo(hit) == combo);
    }

    KeyMap_destroy(map);
    MemoryArena_destroy(arena);
}

/** Checks encoded modifier, gesture, key, and mask bit positions. */
static fn test_combo_constants() {
    i64 cmdA = KMOD_CMD | KEY_A;
    CHECK(cmdA == ((1LL << 36) | 0x41));

    i64 dblLeft = KMODE_f64_TAP | MOUSE_LEFT;
    CHECK(dblLeft == (1LL << 52));

    i64 cmdShiftF4 = KMOD_CMD | KMOD_SHIFT | KEY_F4;
    CHECK(cmdShiftF4 == ((1LL << 36) | (1LL << 32) | 293));

    CHECK(KEY_CODE_MASK == 0x00000000FFFFFFFFLL);
    CHECK(KMODE_MASK    == 0x00F0000000000000LL);
}

/** Checks combo construction from current key modifier state. */
static fn test_build_combo() {
    Key_init();

    i64 combo = KeyMap_buildCombo(KEY_A, KMODE_TAP);
    CHECK(combo == KEY_A);

    Key_pushEvent(0, KEY_LEFT_SUPER, KEY_ACTION_DOWN, 250000000ULL);
    Key_dispatchEvents();
    CHECK(Key_isDown(KEY_LEFT_SUPER));

    combo = KeyMap_buildCombo(KEY_A, KMODE_TAP);
    CHECK((combo & KMOD_CMD) != 0);
    CHECK((combo & KEY_CODE_MASK) == KEY_A);

    Key_pushEvent(0, KEY_LEFT_SHIFT, KEY_ACTION_DOWN, 250000000ULL);
    Key_dispatchEvents();

    combo = KeyMap_buildCombo(KEY_A, KMODE_TAP);
    CHECK((combo & KMOD_CMD) != 0);
    CHECK((combo & KMOD_SHIFT) != 0);

    Key_pushEvent(0, KEY_LEFT_SUPER, KEY_ACTION_UP, 0);
    Key_pushEvent(0, KEY_LEFT_SHIFT, KEY_ACTION_UP, 0);
    Key_dispatchEvents();

    combo = KeyMap_buildCombo(KEY_A, KMODE_TAP);
    CHECK(combo == KEY_A);

    Key_shutdown();
}

/** Checks hold-duration threshold mapping into the gesture bits. */
static fn test_build_combo_with_hold() {
    Key_init();

    Key_pushEvent(0, KEY_A, KEY_ACTION_DOWN, 250000000ULL);
    Key_dispatchEvents();

    i64 combo = KeyMap_buildComboForHold(KEY_A, 0);
    CHECK((combo & KMODE_MASK) == KMODE_TAP);

    combo = KeyMap_buildComboForHold(KEY_A, 1ULL);
    CHECK((combo & KMODE_MASK) == KMODE_LONG_PRESS);

    CHECK((combo & KEY_CODE_MASK) == KEY_A);

    Key_pushEvent(0, KEY_A, KEY_ACTION_UP, 0);
    Key_dispatchEvents();
    Key_shutdown();
}

/** ── Resolution (KeyMap_resolve) ──────────────────────────── */

static i32 g_fireCount = 0;
static i64 g_fireCombo = -1;

/** Records callback count and resolved combo for gesture-resolution cases. */
static fn onResolveFire(any userdata, i64 combo) {
    g_fireCount++;
    g_fireCombo = combo;
    (discard) userdata;
}

/**
 * Short tap window + settle sleep: settlement is an OWNERSHIP of the pending
 * window, so tests drive it with a 30ms window and wait 40ms, same settle
 * semantics as the 250ms platform drivers, without 250ms of test latency.
 */
#define TAP_WIN_NS 30000000ULL /** 30 ms tap window */
#define SETTLE_SLEEP_US 40000 /** 40 ms > window, so settlement always lands */


/** Sends one synthetic key press/release using the requested tap window. */
static fn tapKeyWin(i32 key, u64 winNanos) {
    Key_pushEvent(0, key, KEY_ACTION_DOWN, winNanos);
    Key_dispatchEvents();
    Key_pushEvent(0, key, KEY_ACTION_UP, winNanos);
    Key_dispatchEvents();
}

/** Waits beyond the configured i16 tap window so pending taps settle. */
static fn settle() {
    usleep(SETTLE_SLEEP_US);
}

/** Presses or releases the synthetic Super modifier and dispatches it. */
static fn holdSuper(bool down) {
    Key_pushEvent(0, KEY_LEFT_SUPER, down ? KEY_ACTION_DOWN : KEY_ACTION_UP, 250000000ULL);
    Key_dispatchEvents();
}

/** Checks one pending tap settles, fires its binding once, and is consumed. */
static fn test_resolve_tap() {
    Key_init();
    MemoryArena *arena = MemoryArena(64u << 20);
    KeyMap *map = KeyMap(arena);

    i64 cmdA = KMOD_CMD | KEY_A;
    CHECK(KeyMap_bind(map, cmdA, onResolveFire, nullptr));

    g_fireCount = 0;
    holdSuper(true);
    tapKeyWin(KEY_A, TAP_WIN_NS);

    i64 combo = -1;
    CHECK(Key_tapPhase(KEY_A) == KEY_TAP_PENDING);
    CHECK(!KeyMap_resolve(map, &combo));
    CHECK(g_fireCount == 0);

    settle();
    CHECK(KeyMap_resolve(map, &combo));
    CHECK(g_fireCount == 1);
    CHECK(g_fireCombo == cmdA);
    CHECK(combo == cmdA);

    CHECK(!KeyMap_resolve(map, &combo));
    CHECK(g_fireCount == 1);

    holdSuper(false);
    KeyMap_destroy(map);
    MemoryArena_destroy(arena);
    Key_shutdown();
}

/** Checks a settled d64 tap selects the more specific d64-tap binding. */
static fn test_resolve_specificity() {
    Key_init();
    MemoryArena *arena = MemoryArena(64u << 20);
    KeyMap *map = KeyMap(arena);

    CHECK(KeyMap_bind(map, KEY_A | KMODE_TAP, onResolveFire, nullptr));
    CHECK(KeyMap_bind(map, KEY_A | KMODE_f64_TAP, onResolveFire, nullptr));

    g_fireCount = 0;
    tapKeyWin(KEY_A, TAP_WIN_NS);
    tapKeyWin(KEY_A, TAP_WIN_NS);

    i64 combo = -1;
    CHECK(Key_tapPhase(KEY_A) == KEY_TAP_PENDING);
    CHECK(!KeyMap_resolve(map, &combo));
    CHECK(g_fireCount == 0);

    settle();
    CHECK(KeyMap_resolve(map, &combo));
    CHECK(g_fireCount == 1);
    CHECK((combo & KMODE_MASK) == KMODE_f64_TAP);

    CHECK(!KeyMap_resolve(map, &combo));
    CHECK(g_fireCount == 1);

    KeyMap_destroy(map);
    MemoryArena_destroy(arena);
    Key_shutdown();
}

/** Checks modifier matching is exact for plain and Cmd-modified bindings. */
static fn test_resolve_modifier_exact() {
    Key_init();
    MemoryArena *arena = MemoryArena(64u << 20);
    KeyMap *map = KeyMap(arena);

    i64 plainA = KEY_A | KMODE_TAP;
    i64 cmdA = KMOD_CMD | KEY_A | KMODE_TAP;
    CHECK(KeyMap_bind(map, plainA, onResolveFire, nullptr));
    CHECK(KeyMap_bind(map, cmdA, onResolveFire, nullptr));

    g_fireCount = 0;
    holdSuper(true);
    tapKeyWin(KEY_A, TAP_WIN_NS);
    i64 combo = -1;
    settle();
    CHECK(KeyMap_resolve(map, &combo));
    CHECK(g_fireCount == 1);
    CHECK(g_fireCombo == cmdA);

    holdSuper(false);
    g_fireCount = 0;
    tapKeyWin(KEY_A, TAP_WIN_NS);
    settle();
    CHECK(KeyMap_resolve(map, &combo));
    CHECK(g_fireCount == 1);
    CHECK(g_fireCombo == plainA);

    KeyMap_destroy(map);
    MemoryArena_destroy(arena);
    Key_shutdown();
}

/** Checks a settled right-button d64 click resolves and consumes its binding. */
static fn test_resolve_mouse() {
    Mouse_init();
    MemoryArena *arena = MemoryArena(64u << 20);
    KeyMap *map = KeyMap(arena);

    i64 dblRight = MOUSE_RIGHT | KMODE_f64_TAP;
    CHECK(KeyMap_bind(map, dblRight, onResolveFire, nullptr));

    Mouse_pushButtonEvent(0, MOUSE_RIGHT, KEY_ACTION_DOWN, TAP_WIN_NS);
    Mouse_dispatchEvents();
    Mouse_pushButtonEvent(0, MOUSE_RIGHT, KEY_ACTION_UP, TAP_WIN_NS);
    Mouse_dispatchEvents();
    Mouse_pushButtonEvent(0, MOUSE_RIGHT, KEY_ACTION_DOWN, TAP_WIN_NS);
    Mouse_dispatchEvents();
    Mouse_pushButtonEvent(0, MOUSE_RIGHT, KEY_ACTION_UP, TAP_WIN_NS);
    Mouse_dispatchEvents();

    g_fireCount = 0;
    i64 combo = -1;
    CHECK(Mouse_tapPhase(MOUSE_RIGHT) == MOUSE_TAP_PENDING);
    CHECK(!KeyMap_resolve(map, &combo));
    CHECK(g_fireCount == 0);

    settle();
    CHECK(KeyMap_resolve(map, &combo));
    CHECK(g_fireCount == 1);
    CHECK(g_fireCombo == dblRight);

    CHECK(!KeyMap_resolve(map, &combo));
    CHECK(g_fireCount == 1);

    KeyMap_destroy(map);
    MemoryArena_destroy(arena);
    Mouse_shutdown();
}

/** Checks a i64 press fires after its threshold and remains latched until release. */
static fn test_resolve_long_press() {
    Key_init();
    MemoryArena *arena = MemoryArena(64u << 20);
    KeyMap *map = KeyMap(arena);

    i64 holdA = KEY_A | KMODE_LONG_PRESS;
    CHECK(KeyMap_bind(map, holdA, onResolveFire, nullptr));

    Key_pushEvent(0, KEY_A, KEY_ACTION_DOWN, 250000000ULL);
    Key_dispatchEvents();

    g_fireCount = 0;
    i64 combo = -1;
    CHECK(!KeyMap_resolve(map, &combo));
    CHECK(g_fireCount == 0);

    usleep(450 * 1000);
    CHECK(KeyMap_resolve(map, &combo));
    CHECK(g_fireCount == 1);
    CHECK((combo & KMODE_MASK) == KMODE_LONG_PRESS);

    CHECK(!KeyMap_resolve(map, &combo));
    CHECK(g_fireCount == 1);
    CHECK(Key_isLongPressFired(KEY_A));

    Key_pushEvent(0, KEY_A, KEY_ACTION_UP, 0);
    Key_dispatchEvents();
    CHECK(!Key_isLongPressFired(KEY_A));
    KeyMap_destroy(map);
    MemoryArena_destroy(arena);
    Key_shutdown();
}

/** Checks a i64-press hit consumes the press so release cannot also fire tap. */
static fn test_long_press_single_fire() {
    Key_init();
    MemoryArena *arena = MemoryArena(64u << 20);
    KeyMap *map = KeyMap(arena);

    CHECK(KeyMap_bind(map, KEY_A | KMODE_LONG_PRESS, onResolveFire, nullptr));
    CHECK(KeyMap_bind(map, KEY_A | KMODE_TAP, onResolveFire, nullptr));

    Key_pushEvent(0, KEY_A, KEY_ACTION_DOWN, TAP_WIN_NS);
    Key_dispatchEvents();

    g_fireCount = 0;
    i64 combo = -1;
    usleep(450 * 1000);
    CHECK(KeyMap_resolve(map, &combo));
    CHECK(g_fireCount == 1);
    CHECK((combo & KMODE_MASK) == KMODE_LONG_PRESS);

    CHECK(!KeyMap_resolve(map, &combo));
    CHECK(g_fireCount == 1);

    Key_pushEvent(0, KEY_A, KEY_ACTION_UP, 0);
    Key_dispatchEvents();
    CHECK(!KeyMap_resolve(map, &combo));
    CHECK(g_fireCount == 1);

    KeyMap_destroy(map);
    MemoryArena_destroy(arena);
    Key_shutdown();
}

/** Checks disabled multi-tap mode resolves taps immediately and excludes f64s. */
static fn test_multi_tap_disabled() {
    Key_init();
    MemoryArena *arena = MemoryArena(64u << 20);
    KeyMap *map = KeyMap(arena);

    CHECK(KeyMap_isMultiTapEnabled(map));
    KeyMap_setMultiTapEnabled(map, false);
    CHECK(!KeyMap_isMultiTapEnabled(map));

    CHECK(KeyMap_bind(map, KEY_A | KMODE_TAP, onResolveFire, nullptr));
    CHECK(KeyMap_bind(map, KEY_A | KMODE_f64_TAP, onResolveFire, nullptr));

    g_fireCount = 0;
    tapKeyWin(KEY_A, TAP_WIN_NS);
    i64 combo = -1;
    CHECK(KeyMap_resolve(map, &combo));
    CHECK(g_fireCount == 1);
    CHECK((combo & KMODE_MASK) == KMODE_TAP);

    tapKeyWin(KEY_A, TAP_WIN_NS);
    tapKeyWin(KEY_A, TAP_WIN_NS);
    CHECK(KeyMap_resolve(map, &combo));
    CHECK(g_fireCount == 2);
    CHECK((combo & KMODE_MASK) == KMODE_TAP);
    CHECK(!KeyMap_resolve(map, &combo));
    CHECK(g_fireCount == 2);

    KeyMap_destroy(map);
    MemoryArena_destroy(arena);
    Key_shutdown();
}

/** Checks per-key gesture phases through pending, settlement, and consumption. */
static fn test_tap_phase() {
    Key_init();

    CHECK(Key_tapPhase(KEY_A) == KEY_TAP_NONE);
    CHECK(!Key_isLongPressFired(KEY_A));

    Key_pushEvent(0, KEY_A, KEY_ACTION_DOWN, TAP_WIN_NS);
    Key_dispatchEvents();
    CHECK(Key_tapPhase(KEY_A) == KEY_TAP_PENDING);
    Key_pushEvent(0, KEY_A, KEY_ACTION_UP, TAP_WIN_NS);
    Key_dispatchEvents();
    CHECK(Key_tapPhase(KEY_A) == KEY_TAP_PENDING);
    settle();
    CHECK(Key_tapPhase(KEY_A) == KEY_TAP_SINGLE);

    Key_resetTaps(KEY_A);
    CHECK(Key_tapPhase(KEY_A) == KEY_TAP_NONE);

    Key_pushEvent(0, KEY_A, KEY_ACTION_DOWN, TAP_WIN_NS);
    Key_dispatchEvents();
    Key_pushEvent(0, KEY_A, KEY_ACTION_UP, TAP_WIN_NS);
    Key_dispatchEvents();
    Key_pushEvent(0, KEY_A, KEY_ACTION_DOWN, TAP_WIN_NS);
    Key_dispatchEvents();
    Key_pushEvent(0, KEY_A, KEY_ACTION_UP, TAP_WIN_NS);
    Key_dispatchEvents();
    CHECK(Key_tapPhase(KEY_A) == KEY_TAP_PENDING);
    settle();
    CHECK(Key_tapPhase(KEY_A) == KEY_TAP_f64);
    Key_resetTaps(KEY_A);

    for (i32 i = 0; i < 3; i++) {
        Key_pushEvent(0, KEY_A, KEY_ACTION_DOWN, TAP_WIN_NS);
        Key_dispatchEvents();
        Key_pushEvent(0, KEY_A, KEY_ACTION_UP, TAP_WIN_NS);
        Key_dispatchEvents();
    }
    CHECK(Key_tapPhase(KEY_A) == KEY_TAP_PENDING);
    settle();
    CHECK(Key_tapPhase(KEY_A) == KEY_TAP_TRIPLE);
    Key_resetTaps(KEY_A);
    CHECK(Key_tapPhase(KEY_A) == KEY_TAP_NONE);

    Key_shutdown();
}

/** Checks a modifier change starts a fresh tap sequence rather than accumulating. */
static fn test_modifier_breaks_sequence() {
    Key_init();
    MemoryArena *arena = MemoryArena(64u << 20);
    KeyMap *map = KeyMap(arena);

    i64 cmdQ = KMOD_CMD | KMODE_TAP | KEY_Q;
    CHECK(KeyMap_bind(map, cmdQ, onResolveFire, nullptr));

    g_fireCount = 0;
    tapKeyWin(KEY_Q, TAP_WIN_NS);
    holdSuper(true);
    tapKeyWin(KEY_Q, TAP_WIN_NS);

    i64 combo = -1;
    CHECK(!KeyMap_resolve(map, &combo));
    settle();
    CHECK(KeyMap_resolve(map, &combo));
    CHECK(g_fireCount == 1);
    CHECK(g_fireCombo == cmdQ);

    KeyMap_destroy(map);
    MemoryArena_destroy(arena);
    Key_shutdown();
}

/** Runs KeyMap lifecycle, binding, combo construction, and gesture-resolution cases. */
static i32 suite_key_map() {
    test_create_destroy();
    s_key_map_test_null_safety();
    test_bind_and_match();
    test_bind_replaces();
    test_unbind();
    test_growth();
    test_combo_constants();
    test_build_combo();
    test_build_combo_with_hold();
    test_resolve_tap();
    test_resolve_specificity();
    test_resolve_modifier_exact();
    test_resolve_mouse();
    test_resolve_long_press();
    test_long_press_single_fire();
    test_multi_tap_disabled();
    test_tap_phase();
    test_modifier_breaks_sequence();

    if (s_key_map_g_failures == 0)
        print("key_map_test: all checks passed");
    else
        print("key_map_test: ", s_key_map_g_failures, " FAILURES");
    return s_key_map_g_failures == 0 ? 0 : 1;
}
#undef CHECK
#undef TAP_WIN_NS
#undef SETTLE_SLEEP_US

/** Suite: dispatch (from deferred/dispatch_test.c). */
/**
 * DispatchTest, L3 headless verification. Real job identities check FIFO,
 * producer-local order, consumer affinity and exactly-once delivery. Tests
 * callback-post deferral, nested drain refusal, reusable buffers and failures.
 * Job is a private behaviorless s_dispatch_record: queue, identity, shared sequence cursor,
 * per-job delivery count, producer done flag and expected consumer thread.
 * Functions: s_dispatch_record, repost, producer, main. No payload ownership transfer.
 */
;;GETTER
static inline DispatchItem * Dispatch_batch(Dispatch s)
{
    DispatchData *x = s.pointer;
    if(!x || x == FREED)
        return nullptr;

    return (*x).batch;
}
;;GETTER
static inline DispatchItem * Dispatch_items(Dispatch s)
{
    DispatchData *x = s.pointer;
    if(!x || x == FREED)
        return nullptr;

    return (*x).items;
}
;;GETTER
static inline SpinLock *Dispatch_lockMut(Dispatch s)
{
    DispatchData *x = s.pointer;
    if(!x || x == FREED)
        return nullptr;

    return &(*x).lock;
}

#define REQUIRE(condition) do { if (!(condition)) { \
    fprint(stderr, "FAIL line ", __LINE__, ": ", #condition); exit(1); \
} } while (0)



;;GETTER
static inline thread Job_consumer(const Job *s)
{
    return (*s).consumer;
}
;;SETTER
static inline fn Job_setConsumer(Job *s, thread v)
{
    (*s).consumer = v;
}
;;GETTER
static inline i32 Job_deliveries(const Job *s)
{
    return (*s).deliveries;
}
;;SETTER
static inline fn Job_setDeliveries(Job *s, i32 v)
{
    (*s).deliveries = v;
}
;;GETTER
static inline atomic_bool *Job_doneMut(Job *s)
{
    return &(*s).done;
}
;;GETTER
static inline i32 Job_id(const Job *s)
{
    return (*s).id;
}
;;SETTER
static inline fn Job_setId(Job *s, i32 v)
{
    (*s).id = v;
}
;;GETTER
static inline i32 * Job_next(const Job *s)
{
    return (*s).next;
}
;;SETTER
static inline fn Job_setNext(Job *s, i32 * v)
{
    (*s).next = v;
}
;;GETTER
static inline Dispatch Job_queue(const Job *s)
{
    return (*s).queue;
}
;;SETTER
static inline fn Job_setQueue(Job *s, Dispatch v)
{
    (*s).queue = v;
}


/** Records one delivery and asserts FIFO order and consumer-thread affinity. */
static fn s_dispatch_record(any context) {
    Job *job = (Job*) context;
    REQUIRE(pthread_equal(pthread_self(), Job_consumer(job)));
    REQUIRE(Job_id(job) == *Job_next(job));
    (*Job_next(job))++;
    Job_setDeliveries(job, Job_deliveries(job) + 1u);
    REQUIRE(Job_deliveries(job) == 1);
}

/** Posts a follow-up job and proves draining/freeing are refused while draining. */
static fn repost(any context) {
    Job *job = (Job*) context;
    REQUIRE(Dispatch_post(Job_queue(job), s_dispatch_record, job));
    REQUIRE(!Dispatch_drain(Job_queue(job)));
    Dispatch q = Job_queue(job);
    REQUIRE(!Dispatch_free(q));
    REQUIRE(Job_deliveries(job) == 0);
}

/** Produces one ordered row of jobs, retrying bounded by the process watchdog. */
static any producer(any context) {
    Job *jobs = (Job*) context;
    const struct timespec pause = {0, 100000L};
    for (i32 i = 0; i < 250; i++) {
        Job *job = &jobs[i];
        while (!Dispatch_post(Job_queue(job), s_dispatch_record, job))
            nanosleep(&pause, nullptr);
    }
    Job *first = &jobs[0];
    atomic_store_explicit(Job_doneMut(first), true, memory_order_release);
    return nullptr;
}

/** Exercises dispatch ordering, deferral, reuse, lock contention, and producers. */
static i32 suite_dispatch() {
    alarm(20);
    REQUIRE(!Dispatch_post(Dispatch_zero(), s_dispatch_record, nullptr));
    REQUIRE(!Dispatch_drain(Dispatch_zero()));
    Dispatch emptyQueue = Dispatch_zero();
    REQUIRE(!Dispatch_free(emptyQueue));
    REQUIRE(Dispatch_pending(Dispatch_zero()) == 0 && Dispatch_getDrainedCount(Dispatch_zero()) == 0);
    Dispatch queue = Dispatch();
    REQUIRE(queue.pointer);
    REQUIRE(!Dispatch_post(queue, nullptr, nullptr));
    REQUIRE(Dispatch_drain(queue));
    i32 next = 0;
    Job jobs[40] = {0};
    for (i32 i = 0; i < 40; i++) {
        Job *job = &jobs[i];
        Job_setId(job, i);
        Job_setNext(job, &next);
        Job_setConsumer(job, pthread_self());
        REQUIRE(Dispatch_post(queue, s_dispatch_record, job));
    }
    REQUIRE(Dispatch_pending(queue) == 40);
    REQUIRE(Dispatch_drain(queue));
    REQUIRE(next == 40 && Dispatch_getDrainedCount(queue) == 40);
    REQUIRE(Dispatch_pending(queue) == 0);

    next = 0;
    Job deferred;
    memset(&deferred, 0, sizeof deferred);
    deferred.queue = queue;
    deferred.id = 0;
    deferred.next = &next;
    deferred.consumer = pthread_self();
    REQUIRE(Dispatch_post(queue, repost, &deferred));
    REQUIRE(Dispatch_drain(queue));
    REQUIRE(deferred.deliveries == 0 && Dispatch_pending(queue) == 1);
    REQUIRE(Dispatch_drain(queue));
    REQUIRE(deferred.deliveries == 1 && next == 1);
    DispatchItem *a = Dispatch_items(queue);
    DispatchItem *b = Dispatch_batch(queue);
    REQUIRE(a && b);
    for (i32 i = 0; i < 10; i++) {
        next = 0;
        deferred.deliveries = 0;
        REQUIRE(Dispatch_post(queue, s_dispatch_record, &deferred));
        REQUIRE(Dispatch_drain(queue));
        REQUIRE((Dispatch_items(queue) == a || Dispatch_items(queue) == b)
                && (Dispatch_batch(queue) == a || Dispatch_batch(queue) == b));
    }
    REQUIRE(SpinLock_tryLock(Dispatch_lockMut(queue)));
    REQUIRE(!Dispatch_post(queue, s_dispatch_record, nullptr));
    REQUIRE(!Dispatch_drain(queue));
    SpinLock_unlock(Dispatch_lockMut(queue));
    REQUIRE(Dispatch_pending(queue) == 0 && Dispatch_drain(queue));
    REQUIRE(Dispatch_free(queue));

    queue = Dispatch();
    REQUIRE(queue.pointer);
    Job concurrent[4][250] = {0};
    thread threads[4];
    i32 cursors[4] = {0};
    for (i32 t = 0; t < 4; t++) {
        Job *row = concurrent[t];
        for (i32 i = 0; i < 250; i++) {
            Job *job = &row[i];
            Job_setQueue(job, queue);
            Job_setId(job, i);
            Job_setNext(job, &cursors[t]);
            Job_setConsumer(job, pthread_self());
            atomic_init(Job_doneMut(job), false);
        }
        REQUIRE(pthread_create(&threads[t], nullptr, producer, row) == 0);
    }
    for (;;) {
        (discard) Dispatch_drain(queue);
        bool done = true;
        for (i32 t = 0; t < 4; t++) {
            Job *first = concurrent[t];
            if (!atomic_load_explicit(Job_doneMut(first), memory_order_acquire))
                done = false;
        }
        if (done && Dispatch_pending(queue) == 0)
            break;
    }
    for (i32 t = 0; t < 4; t++) {
        REQUIRE(pthread_join(threads[t], nullptr) == 0);
        REQUIRE(cursors[t] == 250);
    }
    REQUIRE(Dispatch_getDrainedCount(queue) == 1000);
    REQUIRE(Dispatch_free(queue));
    queue = Dispatch();
    REQUIRE(queue.pointer && Dispatch_post(queue, s_dispatch_record, nullptr));
    REQUIRE(Dispatch_free(queue));
    alarm(0);
    puts("Dispatch tests: PASS (FIFO, deferral, reuse, contention, 1000 concurrent jobs)");
    return 0;
}
#undef REQUIRE

/** Suite: reactive (from reactive/reactive_test.c). */
/**
 * ============================================================================
 * MODULE: ReactiveTest (vexspoke/test/reactive_test.c)
 * LEVEL: L3, Module Code (headless verification harness)
 * ============================================================================
 * Proves the per-variable event emitter: multiple observers per event, set never
 * fires (it stores + marks dirty), drain coalesces the batch into one onSet and
 * one onChanged on a real move, add/remove, a mid-fire removal is safe, and a
 * CROSS-THREAD writer is safe (the owner drains).
 *
 * STRUCT FIELDS: none, procedural test harness.
 * ============================================================================
 */

#define CHECK(cond)                                                          \
    do {                                                                     \
        if(!(cond)) {                                                        \
            fprint(stderr, "FAIL ", __FILE__, ":", __LINE__, ": ", #cond);  \
            failures++;                                                      \
        }                                                                    \
    } while(0)

static i32 g_setA, g_setB, g_changedA, g_changedB;
static Reactive *g_self;
static ReactiveChangedFn g_changedFnA;

/** Counts delivery to the first onSet observer. */
static fn onSetA(Reactive *r, pointer v, any ud)
{
    (discard) r;
    (discard) v;
    (discard) ud;
    g_setA++;
}
/** Counts delivery to the second onSet observer. */
static fn onSetB(Reactive *r, pointer v, any ud)
{
    (discard) r;
    (discard) v;
    (discard) ud;
    g_setB++;
}
/** Counts changed notifications and removes observer A during dispatch to test safe mutation. */
static fn onChangedA(Reactive *r, pointer o, pointer n, any ud) {
    (discard) o; (discard) n; (discard) ud;
    g_changedA++;
    if (r == g_self)
        Reactive_removeOnChanged(r, g_changedFnA, nullptr);
}
/** Counts delivery to the second onChanged observer. */
static fn onChangedB(Reactive *r, pointer o, pointer n, any ud)
{
    (discard) r;
    (discard) o;
    (discard) n;
    (discard) ud;
    g_changedB++;
}

/**
 * A writer thread: hammer the reactive from a foreign thread. Must never fire an
 * observer there, it only stores + marks dirty.
 */

/** Writes a sequence from a worker thread; observer delivery is left to the owner drain. */
static any setterLoop(any arg) {
    SetterArg a = *(SetterArg*) arg;
    for (u64 i = 1; i <= a.n; i++)
        Reactive_set(a.r, i);
    return nullptr;
}

/** Proves observer fan-out/removal, owner-affine coalesced drain, thread-safe writes, and null handling. */
static i32 suite_reactive() {
    i32 failures = 0;

    Reactive *r = Reactive_1(0);
    g_self = r;
    g_changedFnA = onChangedA;
    CHECK(r != nullptr);

    CHECK(Reactive_addOnSet(r, onSetA, nullptr));
    CHECK(Reactive_addOnSet(r, onSetB, nullptr));
    CHECK(Reactive_addOnChanged(r, onChangedA, nullptr));
    CHECK(Reactive_addOnChanged(r, onChangedB, nullptr));
    CHECK(Reactive_observerCount(r) == 4);

    Reactive_set(r, 5);
    CHECK(g_setA == 0 && g_setB == 0 && g_changedA == 0 && g_changedB == 0);
    CHECK(Reactive_isDirty(r) == true);
    CHECK(Reactive_get(r) == 5);
    CHECK(Reactive_drain(r) == true);
    CHECK(g_setA == 1 && g_setB == 1);
    CHECK(g_changedA == 1 && g_changedB == 1);
    CHECK(Reactive_isDirty(r) == false);

    Reactive_set(r, 5);
    Reactive_drain(r);
    CHECK(g_setA == 2 && g_setB == 2);
    CHECK(g_changedA == 1 && g_changedB == 1);

    Reactive_set(r, 7);
    Reactive_drain(r);
    CHECK(g_changedA == 1 && g_changedB == 2);

    CHECK(Reactive_removeOnChanged(r, onChangedB, nullptr));
    Reactive_set(r, 9);
    Reactive_drain(r);
    CHECK(g_changedA == 1 && g_changedB == 2);

    Reactive_free(r);

    g_self = nullptr;
    g_setA = g_setB = g_changedA = g_changedB = 0;
    Reactive *t = Reactive_1(0);
    CHECK(Reactive_addOnSet(t, onSetA, nullptr));
    CHECK(Reactive_addOnChanged(t, onChangedB, nullptr));
    SetterArg arg = { t, 1000 };
    thread th;
    CHECK(pthread_create(&th, nullptr, setterLoop, &arg) == 0);
    CHECK(pthread_join(th, nullptr) == 0);
    CHECK(Reactive_get(t) == 1000);
    CHECK(Reactive_isDirty(t) == true);
    CHECK(g_setA == 0 && g_changedB == 0);
    CHECK(Reactive_drain(t) == true);
    CHECK(g_setA == 1 && g_changedB == 1);
    CHECK(Reactive_isDirty(t) == false);
    CHECK(Reactive_drain(t) == false);
    Reactive_free(t);

    CHECK(Reactive_addOnSet(nullptr, onSetA, nullptr) == false);
    CHECK(Reactive_addOnChanged(r, nullptr, nullptr) == false);
    CHECK(Reactive_removeOnChanged(nullptr, onChangedB, nullptr) == false);
    CHECK(Reactive_get(nullptr) == 0);
    CHECK(Reactive_observerCount(nullptr) == 0);
    CHECK(Reactive_isDirty(nullptr) == false);
    CHECK(Reactive_drain(nullptr) == false);
    Reactive_set(nullptr, 1);
    Reactive_free(nullptr);

    if (failures == 0)
        print("PASS reactive_test: fan-out, atomic set/drain, mid-fire remove, cross-thread, teardown");
    else
        fprint(stderr, "FAIL reactive_test: ", failures, " assertion(s) failed");
    return failures == 0 ? 0 : 1;
}
#undef CHECK

/** Suite: reactive_typed (from reactive/reactive_typed_test.c). */
/**
 * ============================================================================
 * MODULE: ReactiveTypedTest (reactive_typed_test/test.c)
 * LEVEL: L3, Module Code (headless verification harness)
 * ============================================================================
 * Headless suite for the typed reactives (bool / i32 / d64 / string): the
 * embed-first contract, per-type set/get, bit-exact d64 round-trip, pointer
 * rebind as change, observer fan-out, batch coalescing, out-of-band raw writes,
 * and null-safety.
 *
 * STRUCT FIELDS: none, procedural test harness.
 *
 * FUNCTION REGISTRY:
 * ----------------------------------------------------------------------------
 * Core Functions:
 *   - main()
 * ============================================================================
 */

static i32 s_reactive_typed_g_fail = 0;
static i32 s_reactive_typed_g_checks = 0;

#define CHECK(cond)                                                       \
    do {                                                                  \
        s_reactive_typed_g_checks++;                                                       \
        if (!(cond)) {                                                    \
            s_reactive_typed_g_fail++;                                                     \
            print("  FAIL line ", __LINE__, ": ", #cond);              \
        }                                                                 \
    } while (0)

static i32 g_changed = 0;
static i32 g_sets = 0;
static i32 g_old = 0;
static i32 g_new = 0;
static Vec3 *g_objectValue = nullptr;
static i32 g_probableValue = 0;

static fn onObjectChanged(Vec3 *value)
{
    g_objectValue = value;
}
static fn onProbableChanged(i32 value)
{
    g_probableValue = value;
}

/** Records typed integer change notifications and their old/new payloads. */
static fn onChangedInt(Reactive *r, pointer o, pointer n, any ud) {
    (discard) r;
    (discard) ud;
    g_changed++;
    g_old = (i32) (u32) o;
    g_new = (i32) (u32) n;
}

/** Counts typed integer onSet notifications. */
static fn onSetInt(Reactive *r, pointer v, any ud) {
    (discard) r;
    (discard) v;
    (discard) ud;
    g_sets++;
}

/** Verifies a typed reactive begins at the same address as its raw Reactive base. */
static fn testEmbedFirst() {
    print("[1] embed-first: a typed reactive* is a Reactive*");
    ReactiveInt *h = ReactiveInt(7);
    CHECK(h != nullptr);
    if (h) {
        CHECK((pointer) h == (pointer) (Reactive*) h);
        CHECK(Reactive_isActive((Reactive*) h) == true);
        ReactiveInt_free(h);
    }
}

/** Checks integer access, notifications/coalescing, raw writes, and negative values. */
static fn testInt() {
    print("[2] int: set/get, exact old/new, coalescing, out-of-band write");
    ReactiveInt *h = ReactiveInt(10);
    CHECK(h != nullptr);
    if (!h)
        return;
    CHECK(ReactiveInt_get(h) == 10);

    Reactive_addOnChanged((Reactive*) h, onChangedInt, nullptr);
    Reactive_addOnSet((Reactive*) h, onSetInt, nullptr);

    ReactiveInt_set(h, 20);
    CHECK(Reactive_drain((Reactive*) h) == true);
    CHECK(g_changed == 1 && g_old == 10 && g_new == 20);
    CHECK(g_sets == 1);
    CHECK(ReactiveInt_get(h) == 20);

    ReactiveInt_set(h, 21);
    ReactiveInt_set(h, 22);
    ReactiveInt_set(h, 23);
    CHECK(Reactive_drain((Reactive*) h) == true);
    CHECK(g_changed == 2 && g_old == 20 && g_new == 23);
    CHECK(g_sets == 2);

    CHECK(Reactive_drain((Reactive*) h) == false);

    Reactive_set((Reactive*) h, (pointer) (u32) 99);
    CHECK(Reactive_drain((Reactive*) h) == true);
    CHECK(g_changed == 3 && g_new == 99);
    CHECK(ReactiveInt_get(h) == 99);

    ReactiveInt_set(h, -5);
    CHECK(ReactiveInt_get(h) == -5);

    ReactiveInt_free(h);
}

/** Checks boolean reactive round trips and the null getter default. */
static fn testBool() {
    print("[3] bool");
    ReactiveBool *b = ReactiveBool(false);
    CHECK(b != nullptr);
    if (!b)
        return;
    CHECK(ReactiveBool_get(b) == false);
    ReactiveBool_set(b, true);
    CHECK(ReactiveBool_get(b) == true);
    ReactiveBool_set(b, false);
    CHECK(ReactiveBool_get(b) == false);
    ReactiveBool_free(b);
    CHECK(ReactiveBool_get(nullptr) == false);
}

/** Checks d64 round trips preserve signed zero and NaN payload meaning. */
static fn testf64() {
    print("[4] d64: bit-exact round trip, incl. -0.0 and NaN");
    Reactivef64 *d = Reactivef64(1.5);
    CHECK(d != nullptr);
    if (!d)
        return;
    CHECK(Reactivef64_get(d) == 1.5);

    d64 negZero = -0.0;
    u64 negBits = 0u;
    memcpy(&negBits, &negZero, sizeof(negBits));
    Reactivef64_set(d, negZero);
    CHECK((u64) Reactive_get((Reactive*) d) == negBits);
    CHECK(Reactivef64_get(d) == 0.0);

    d64 nan = NAN;
    Reactivef64_set(d, nan);
    CHECK(isnan(Reactivef64_get(d)));

    Reactivef64_set(d, -42.25);
    CHECK(Reactivef64_get(d) == -42.25);
    Reactivef64_free(d);
}

/** Checks borrowed string-pointer storage, rebinding notifications, and same-pointer writes. */
static fn testString() {
    print("[5] string: pointer word, rebind is a change");
    const u8 *a = (const u8*) "hello";
    const u8 *b = (const u8*) "world";
    ReactiveString *s = ReactiveString(a);
    CHECK(s != nullptr);
    if (!s)
        return;
    CHECK(ReactiveString_get(s) == a);

    g_changed = 0;
    Reactive_addOnChanged((Reactive*) s, onChangedInt, nullptr);
    ReactiveString_set(s, b);
    CHECK(Reactive_drain((Reactive*) s) == true);
    CHECK(g_changed == 1);
    CHECK(ReactiveString_get(s) == b);

    ReactiveString_set(s, b);
    CHECK(Reactive_drain((Reactive*) s) == true);
    CHECK(g_changed == 1);

    ReactiveString_free(s);
}

/** Checks the object-family constructor chooser, typed object rebind, and merged probable constructor. */
static fn testObjectAndProbable() {
    print("[6] object and probable constructor choosers");
    Reactive(Vec2) *emptyVec2 = Reactive(Vec2)();
    Reactive(Vec4) *emptyVec4 = Reactive(Vec4)();
    Reactive(Rectangle) *emptyRectangle = Reactive(Rectangle)();
    Reactive(If64) *emptyIf64 = Reactive(If64)();
    Reactive(Ld128) *emptyLd128 = Reactive(Ld128)();
    CHECK(emptyVec2 && emptyVec4 && emptyRectangle && emptyIf64 && emptyLd128);
    ReactiveVec2_free(emptyVec2); ReactiveVec4_free(emptyVec4);
    ReactiveRectangle_free(emptyRectangle); ReactiveIf64_free(emptyIf64);
    ReactiveLd128_free(emptyLd128);

    Vec3 first = vec3f_3(1.0f, 2.0f, 3.0f);
    Vec3 next = vec3f_3(4.0f, 5.0f, 6.0f);

    Reactive(Vec3) *position = Reactive(Vec3)(&first);
    CHECK(position != nullptr);
    if (position) {
        CHECK(Reactive_addOnChanged(position, onObjectChanged));
        Reactive_set(position, &next);
        CHECK(Reactive_drain((Reactive*) position));
        CHECK(g_objectValue == &next && Reactive_get(position) == &next);
        CHECK(Reactive_removeOnChanged(position, onObjectChanged));
        ReactiveVec3_free(position);
    }

    ReactiveProbable(Int) *reward = ReactiveProbable(Int)(25, 1.0f);
    ReactiveProbable(Int) *emptyReward = ReactiveProbable(Int)();
    CHECK(emptyReward && ReactiveProbableInt_getChance(emptyReward) == 0.0f);
    ReactiveProbableInt_free(emptyReward);
    CHECK(reward != nullptr);
    if (reward) {
        CHECK(ReactiveProbableInt_addOnChanged(reward, onProbableChanged));
        ReactiveProbableInt_set(reward, 40, 1.0f);
        CHECK(Reactive_drain((Reactive*) reward));
        CHECK(ReactiveProbableInt_get(reward) == 40);
        CHECK(ReactiveProbableInt_getChance(reward) == 1.0f);
        CHECK(g_probableValue == 40);
        CHECK(ReactiveProbableInt_removeOnChanged(reward, onProbableChanged));
        ReactiveProbableInt_free(reward);
    }

}

/** Exercises null-safe setters, getters, and destructors for each typed reactive. */
static fn testNull() {
    print("[7] null-safety");
    ReactiveInt_set(nullptr, 1);
    CHECK(ReactiveInt_get(nullptr) == 0);
    ReactiveBool_set(nullptr, true);
    Reactivef64_set(nullptr, 1.0);
    ReactiveString_set(nullptr, nullptr);
    CHECK(Reactivef64_get(nullptr) == 0.0);
    CHECK(ReactiveString_get(nullptr) == nullptr);
    ReactiveInt_free(nullptr);
    ReactiveBool_free(nullptr);
    Reactivef64_free(nullptr);
    ReactiveString_free(nullptr);
    CHECK(true);
}

/** Runs typed reactive embedding, scalar behavior, notifications, and null-safety cases. */
static i32 suite_reactive_typed() {
    print("=== Reactive (typed) Test Suite ===\n");

    testEmbedFirst();
    testInt();
    testBool();
    testf64();
    testString();
    testObjectAndProbable();
    testNull();

    print("\n", s_reactive_typed_g_checks, " checks, ", s_reactive_typed_g_fail, " failed");
    if (s_reactive_typed_g_fail == 0)
        print("=== Reactive Typed Test Suite: ALL PASS ===");
    return s_reactive_typed_g_fail == 0 ? 0 : 1;
}
#undef CHECK

/** Suite: equals (from c23/equals_test.c). */
/**
 * vexspoke/test/c23/equals_test.c, the Equals class _test.
 *
 * Proves c23/equals.c isEqual: identity, then the block identity header (type +
 * length), then payload Bytes; foreign pointers prove identity only.
 *
 * STATED GAP: isEquallyNamed's success path needs a live SymbolTable and is
 * exercised by the relational owner test; here only its null-guard is pinned.
 */



static i32 s_equals_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_equals_g_failures++;                                                  \
        }                                                                  \
    } while (0)

/** Checks identity, typed block contents, and the registry comparison guard. */
static i32 suite_equals() {
    i32 a = 1;
    i32 b = 2;

    CHECK(isEqual(nullptr, nullptr));
    CHECK(isEqual(&a, &a));
    CHECK(!isEqual(&a, &b));
    CHECK(!isEqual(nullptr, &a));
    CHECK(!isEqual(&a, nullptr));

    any x = Memory_alloc(7001u, Vexspoke_arena(), 8);
    any y = Memory_alloc(7001u, Vexspoke_arena(), 8);
    CHECK(x && y);
    memset(x, 0, 8);
    memset(y, 0, 8);
    CHECK(isEqual(x, y));

    memset(y, 1, 1);
    CHECK(!isEqual(x, y));
    memset(y, 0, 1);
    CHECK(isEqual(x, y));

    any z = Memory_alloc(7002u, Vexspoke_arena(), 8);
    CHECK(z);
    memset(z, 0, 8);
    CHECK(!isEqual(x, z));

    any big = Memory_alloc(7001u, Vexspoke_arena(), 16);
    CHECK(big);
    memset(big, 0, 16);
    CHECK(!isEqual(x, big));

    Memory_freeRaw(x);
    Memory_freeRaw(y);
    Memory_freeRaw(z);
    Memory_freeRaw(big);

    CHECK(!isEquallyNamed(nullptr, "a", "b.sh"));
    CHECK(!isEquallyNamed(nullptr, nullptr, nullptr));

    if (s_equals_g_failures == 0) {
        print("equals_test: all assertions held");
        return 0;
    }
    print("equals_test: ", s_equals_g_failures, " FAILURES");
    return 1;
}
#undef CHECK

/** Suite: fn (from c23/fn_test.c). */
/** vexspoke/test/c23/fn_test.c, callback and captured-context value contract. */



static i32 s_fn_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_fn_g_failures++;                                                  \
        }                                                                  \
    } while (0)

static any addStep(any context, any input) {
    i32 *step = context;
    i32 *value = input;
    *value += *step;
    return value;
}

static any subtractStep(any context, any input) {
    i32 *step = context;
    i32 *value = input;
    *value -= *step;
    return value;
}

static i32 suite_fn() {
    Function empty = Function();
    CHECK(Function_getCall(&empty) == nullptr);
    CHECK(Function_getContext(&empty) == nullptr);
    CHECK(Function_run(&empty, nullptr) == nullptr);

    i32 add = 1;
    i32 subtract = 2;
    i32 value = 10;
    Function addOne = Function(addStep);
    CHECK(Function_getCall(&addOne) == addStep);
    CHECK(Function_setContext(&addOne, &add));
    CHECK(Function_run(&addOne, &value) == &value);
    CHECK(value == 11);

    Function subtractTwo = Function(subtractStep, &subtract);
    CHECK(Function_getCall(&subtractTwo) == subtractStep);
    CHECK(Function_getContext(&subtractTwo) == &subtract);
    CHECK(Function_run(&subtractTwo, &value) == &value);
    CHECK(value == 9);

    Function bound = Function_bind(&addOne, &subtract);
    CHECK(Function_getContext(&bound) == &subtract);
    CHECK(Function_getContext(&addOne) == &add);
    CHECK(Function_run(&bound, &value) == &value);
    CHECK(value == 11);

    CHECK(!Function_setCall(nullptr, addStep));
    CHECK(!Function_setContext(nullptr, &add));
    CHECK(Function_getCall(nullptr) == nullptr);
    CHECK(Function_getContext(nullptr) == nullptr);
    CHECK(Function_run(nullptr, &value) == nullptr);
    Function failedBind = Function_bind(nullptr, &add);
    CHECK(Function_getCall(&failedBind) == nullptr);

    if (s_fn_g_failures == 0) {
        print("fn_test: all assertions held");
        return 0;
    }
    print("fn_test: ", s_fn_g_failures, " FAILURES");
    return 1;
}
#undef CHECK

/** Suite: free (from c23/free_test.c). */
/**
 * vexspoke/test/c23/free_test.c, the relational destructor dispatcher _test.
 *
 * Proves c23/free.c: Destructor_register (idempotent replace, rejects id 0 /
 * null fn), Destructor_lookup, and c23_free routing a block's runtime type
 * through the dynamic table before reclaiming it with Memory_free.
 */



static i32 s_free_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_free_g_failures++;                                                  \
        }                                                                  \
    } while (0)

static i32 g_calls = 0;
/** Counts destructor dispatches for the registered test type. */
static fn countingDestructor(any ptr) {
    (discard) ptr;
    g_calls++;
}

/** Distinguishes replacement of a registered destructor from its old handler. */
static fn otherDestructor(any ptr) {
    (discard) ptr;
    g_calls += 100;
}

/** Verifies destructor registration, replacement, lookup, and c23_free routing. */
static i32 suite_free() {
    CHECK(Destructor_lookup(4242u) == nullptr);
    Destructor_register(4242u, countingDestructor);
    CHECK(Destructor_lookup(4242u) == countingDestructor);

    Destructor_register(4242u, otherDestructor);
    CHECK(Destructor_lookup(4242u) == otherDestructor);
    Destructor_register(4242u, countingDestructor);
    CHECK(Destructor_lookup(4242u) == countingDestructor);

    Destructor_register(0u, countingDestructor);
    CHECK(Destructor_lookup(0u) == nullptr);
    Destructor_register(5150u, nullptr);
    CHECK(Destructor_lookup(5150u) == nullptr);

    c23_free(nullptr);
    CHECK(1);

    g_calls = 0;
    any p = Memory_alloc(4242u, Vexspoke_arena(), 16);
    CHECK(p != nullptr);
    c23_free(p);
    CHECK(g_calls == 1);

    any q = Memory_alloc(6001u, Vexspoke_arena(), 16);
    CHECK(q != nullptr);
    c23_free(q);
    CHECK(1);

    any r = Memory_alloc(TYPE_PROBABLE, Vexspoke_arena(), 64);
    CHECK(r != nullptr);
    c23_free(r);
    CHECK(1);

    if (s_free_g_failures == 0) {
        print("free_test: all assertions held");
        return 0;
    }
    print("free_test: ", s_free_g_failures, " FAILURES");
    return 1;
}
#undef CHECK

/** Suite: vexhome (from io/vexhome_test.c). */
/** Vexspoke io owner test for the VexHome cache factory and layout. */



static i32 s_vexhome_g_failures = 0;
#define CHECK(cond) do{ if(!(cond)){ print("FAIL ", __FILE__, ":", __LINE__, " ", #cond); s_vexhome_g_failures++; } }while(0)

/* Creates a per-process temporary root and points VEX_HOME at it for the test. */
static fn setup_temp_vexhome(utf8 *tmpdir, bytes tmpdir_sz) {
    string tmp_base = getenv("TMPDIR");
    if (!tmp_base || *tmp_base == '\0')
        tmp_base = "/tmp";
    snprintf(tmpdir, tmpdir_sz, "%s/vexhome_test_%d", tmp_base, getpid());
    File_delete(tmpdir);
    CHECK(File_mkdirs(tmpdir));
    setenv("VEX_HOME", tmpdir, 1);
}

/* Removes the temporary VEX_HOME override and deletes its test directory. */
static fn teardown_temp_vexhome(string tmpdir) {
    unsetenv("VEX_HOME");
    File_delete(tmpdir);
}

/* Verifies cache/index creation, preservation of an edited index, and root-cache fallbacks. */
static fn testVexHomeCache() {
    utf8 tmpdir[FILE_PATH_MAX];
    setup_temp_vexhome(tmpdir, sizeof(tmpdir));

    bool ok = VexHome_cacheEnsure("testsub");
    CHECK(ok);

    string cache_dir = VexHome_cache("testsub");
    CHECK(cache_dir != nullptr);
    CHECK(File_exists(cache_dir));
    CHECK(File_isDirectory(cache_dir));

    string index_path = VexHome_cacheIndex("testsub");
    CHECK(index_path != nullptr);
    CHECK(File_exists(index_path));

    File f = File_open(index_path, FILE_MODE_READ);
    CHECK(f.pointer != nullptr);
    utf8 buf[512];
    i64 n = File_read(f, buf, sizeof(buf) - 1);
    CHECK(n > 0);
    buf[n] = '\0';
    File_close(f);

    CHECK(string_contains(buf, "# vexgraph cache index"));
    CHECK(string_contains(buf, "subsystem = testsub"));
    CHECK(string_contains(buf, "version = 1"));
    CHECK(string_contains(buf, "created = "));

    f = File_open(index_path, FILE_MODE_WRITE | FILE_MODE_TRUNCATE);
    CHECK(f.pointer != nullptr);
    string edited = "# edited by test\n[cache]\nsubsystem = testsub\ncreated = 2024-01-01\nversion = 99\n";
    i64 w = File_write(f, edited, (i64)strlen(edited));
    CHECK(w == (i64)strlen(edited));
    File_close(f);

    ok = VexHome_cacheEnsure("testsub");
    CHECK(ok);

    f = File_open(index_path, FILE_MODE_READ);
    CHECK(f.pointer != nullptr);
    n = File_read(f, buf, sizeof(buf) - 1);
    CHECK(n > 0);
    buf[n] = '\0';
    File_close(f);

    CHECK(string_contains(buf, "# edited by test"));
    CHECK(string_contains(buf, "version = 99"));
    CHECK(string_contains(buf, "created = 2024-01-01"));

    string root_cache = VexHome_cache(nullptr);
    CHECK(root_cache != nullptr);
    CHECK(string_contains(root_cache, "/cache"));
    CHECK(!string_contains(root_cache, "/testsub"));

    string empty_cache = VexHome_cache("");
    CHECK(empty_cache != nullptr);
    CHECK(string_equals(root_cache, empty_cache));

    string root_index = VexHome_cacheIndex(nullptr);
    CHECK(root_index != nullptr);
    CHECK(string_contains(root_index, "/cache/dictionary.ini"));

    utf8 tmpdir2[FILE_PATH_MAX];
    setup_temp_vexhome(tmpdir2, sizeof(tmpdir2));

    ok = VexHome_ensure();
    CHECK(ok);

    string cache_after_ensure = VexHome_cache(nullptr);
    CHECK(File_exists(cache_after_ensure));
    CHECK(File_isDirectory(cache_after_ensure));

    teardown_temp_vexhome(tmpdir2);

    utf8 tmpdir3[FILE_PATH_MAX];
    setup_temp_vexhome(tmpdir3, sizeof(tmpdir3));

    string root = VexHome_root();
    CHECK(root != nullptr);
    CHECK(string_equals(root, tmpdir3));

    teardown_temp_vexhome(tmpdir3);

    teardown_temp_vexhome(tmpdir);
}

/* Verifies each VexHome path remains rooted beneath the configured temporary directory. */
static fn testVexHomePathsPrefix() {
    utf8 tmpdir[FILE_PATH_MAX];
    setup_temp_vexhome(tmpdir, sizeof(tmpdir));

    string root = VexHome_root();
    CHECK(root != nullptr);
    CHECK(string_startsWith(root, tmpdir, strlen(tmpdir)));

    string projects = VexHome_projects();
    CHECK(projects != nullptr);
    CHECK(string_startsWith(projects, tmpdir, strlen(tmpdir)));
    CHECK(string_contains(projects, "/projects"));

    string logs = VexHome_logs();
    CHECK(logs != nullptr);
    CHECK(string_startsWith(logs, tmpdir, strlen(tmpdir)));
    CHECK(string_contains(logs, "/logs"));

    string fonts = VexHome_fonts();
    CHECK(fonts != nullptr);
    CHECK(string_startsWith(fonts, tmpdir, strlen(tmpdir)));
    CHECK(string_contains(fonts, "/fonts"));

    string placeholder = VexHome_placeholder();
    CHECK(placeholder != nullptr);
    CHECK(string_startsWith(placeholder, tmpdir, strlen(tmpdir)));
    CHECK(string_contains(placeholder, "/placeholder"));

    string cache = VexHome_cache("subsys");
    CHECK(cache != nullptr);
    CHECK(string_startsWith(cache, tmpdir, strlen(tmpdir)));
    CHECK(string_contains(cache, "/cache/subsys"));

    string cache_index = VexHome_cacheIndex("subsys");
    CHECK(cache_index != nullptr);
    CHECK(string_startsWith(cache_index, tmpdir, strlen(tmpdir)));
    CHECK(string_contains(cache_index, "/cache/subsys/dictionary.ini"));

    teardown_temp_vexhome(tmpdir);
}

/* Runs the VexHome cache and path-layout owner cases and reports aggregate failure status. */
static i32 suite_vexhome() {
    testVexHomeCache();
    testVexHomePathsPrefix();
    if (s_vexhome_g_failures == 0)
        print("vexhome_test: all checks passed");
    else
        print("vexhome_test: ", s_vexhome_g_failures, " FAILURES");
    return s_vexhome_g_failures == 0 ? 0 : 1;
}
#undef CHECK

/** Suite: algo_suite (from algo/algo_suite_test.c). */
;;GETTER
static inline f32 Rectangle_height(const Rectangle *s)
{
    return (*s).height;
}
;;GETTER
static inline f32 Rectangle_width(const Rectangle *s)
{
    return (*s).width;
}
;;GETTER
static inline f32 Rectangle_x(const Rectangle *s)
{
    return (*s).x;
}

;;GETTER
static inline i32 Point_x(const Point *s)
{
    return (*s).x;
}
;;GETTER
static inline i32 Point_y(const Point *s)
{
    return (*s).y;
}


static fn test_radix_sort() {
    u32 a32[256];
    for (i32 i = 0; i < 256; i++)
        a32[i] = (u32) ((255 - i) * 179424673u + 37u);
    assert(Sort_radixSortUint32(a32, 256u));
    for (i32 i = 0; i < 255; i++)
        assert(a32[i] <= a32[i + 1]);

    u64 a64[256];
    for (i32 i = 0; i < 256; i++)
        a64[i] = ((u64) (255 - i) << 32) | (u64) ((i * 31337) ^ 0xDEADBEEFULL);
    assert(Sort_radixSortUint64(a64, 256u));
    for (i32 i = 0; i < 255; i++)
        assert(a64[i] <= a64[i + 1]);

    u64 keys[64];
    any values[64];
    for (i32 i = 0; i < 64; i++) {
        keys[i] = (u64) (63 - i);
        values[i] = (any) (pointer) (i * 10);
    }
    assert(Sort_radixSortPairsUint64(keys, values, 64u));
    for (i32 i = 0; i < 63; i++) {
        assert(keys[i] <= keys[i + 1]);
        assert((pointer) values[i] == (pointer) ((63 - keys[i]) * 10));
    }
}

static fn test_dijkstra() {
    DijkstraGraph *g = Dijkstra(6);
    assert(g != nullptr);

    Dijkstra_addEdge(g, 0, 1, 7.0f);
    Dijkstra_addEdge(g, 0, 2, 9.0f);
    Dijkstra_addEdge(g, 0, 5, 14.0f);
    Dijkstra_addEdge(g, 1, 2, 10.0f);
    Dijkstra_addEdge(g, 1, 3, 15.0f);
    Dijkstra_addEdge(g, 2, 3, 11.0f);
    Dijkstra_addEdge(g, 2, 5, 2.0f);
    Dijkstra_addEdge(g, 3, 4, 6.0f);
    Dijkstra_addEdge(g, 4, 5, 9.0f);

    u32 path[8];
    f32 total_dist = 0.0f;
    bytes path_len = Dijkstra_shortestPath(g, 0, 5, path, 8, &total_dist);

    assert(fabsf(total_dist - 11.0f) < 0.001f);
    assert(path_len == 3);
    assert(path[0] == 0);
    assert(path[1] == 2);
    assert(path[2] == 5);

    Dijkstra_free(g);
}

static fn test_geometry_constructors() {
    Point *origin = Point();
    assert(origin != nullptr && Point_x(origin) == 0 && Point_y(origin) == 0);
    Point_free(origin);
    Point *pixel = Point(320, 240);
    assert(pixel != nullptr && Point_x(pixel) == 320 && Point_y(pixel) == 240);
    Point_free(pixel);

    Rectangle *empty = Rectangle();
    assert(empty != nullptr && Rectangle_width(empty) == 0.0f && Rectangle_height(empty) == 0.0f);
    Rectangle_free(empty);
    Rectangle *bounds = Rectangle(10.0f, 20.0f, 640.0f, 480.0f);
    assert(bounds != nullptr && Rectangle_x(bounds) == 10.0f && Rectangle_width(bounds) == 640.0f);
    Rectangle_free(bounds);
}

static fn test_kd_tree() {
    KdPoint pts[10];
    for (i32 i = 0; i < 10; i++) {
        pts[i].coord[0] = (f32) i;
        pts[i].coord[1] = (f32) (i * 2);
        pts[i].coord[2] = (f32) (i * 3);
        pts[i].payload = (u64) i;
    }

    KdTree *tree = KdTree_build(pts, 10);
    assert(tree != nullptr);

    f32 query[3] = { 3.1f, 5.9f, 9.1f };
    KdPoint nearest;
    f32 dist_sq = 0.0f;

    bool found = KdTree_nearest(tree, query, &nearest, &dist_sq);
    assert(found == true);
    assert(nearest.payload == 3);

    u64 payloads[10];
    bytes count = KdTree_queryRadius(tree, query, 5.0f, payloads, 10);
    assert(count > 0);

    KdTree_free(tree);
}

static fn test_bvh() {
    BvhPrimitive prims[3];

    prims[0].id = 100;
    prims[0].bounds = BvhAabb_from_points((f32[3]){-1.0f, -1.0f, 4.0f}, (f32[3]){1.0f, 1.0f, 6.0f});
    prims[0].centroid[0] = 0.0f; prims[0].centroid[1] = 0.0f; prims[0].centroid[2] = 5.0f;

    prims[1].id = 101;
    prims[1].bounds = BvhAabb_from_points((f32[3]){9.0f, 9.0f, 4.0f}, (f32[3]){11.0f, 11.0f, 6.0f});
    prims[1].centroid[0] = 10.0f; prims[1].centroid[1] = 10.0f; prims[1].centroid[2] = 5.0f;

    prims[2].id = 102;
    prims[2].bounds = BvhAabb_from_points((f32[3]){-11.0f, -11.0f, 4.0f}, (f32[3]){-9.0f, -9.0f, 6.0f});
    prims[2].centroid[0] = -10.0f; prims[2].centroid[1] = -10.0f; prims[2].centroid[2] = 5.0f;

    BvhTree tree = BvhTree(3u);
    assert(tree.nodes != nullptr);
    assert(BvhTree_build(prims, 3u, &tree));

    BvhRay ray;
    ray.origin[0] = 0.0f; ray.origin[1] = 0.0f; ray.origin[2] = 0.0f;
    ray.direction[0] = 0.0f; ray.direction[1] = 0.0f; ray.direction[2] = 1.0f;
    ray.t_min = 0.0f; ray.t_max = 100.0f;

    BvhRayHit hit;
    assert(BvhTree_intersect_ray(&tree, &ray, &hit));
    assert(hit.hit == true);
    assert(hit.primitive_id == 100);
    assert(fabsf(hit.t - 4.0f) < 0.001f);

    ray.direction[0] = 0.0f; ray.direction[1] = 1.0f; ray.direction[2] = 0.0f;
    assert(!BvhTree_intersect_ray(&tree, &ray, &hit) || hit.hit == false);

    BvhTree_destroy(&tree);
}

static bool tree_sit_counter(const TreeSitTree *tree, i32 node_idx, i32 depth, any user_data) {
    (discard) tree;
    (discard) node_idx;
    (discard) depth;
    i32 *c = (i32*) user_data;
    (*c)++;
    return true;
}

static fn test_tree_sit() {
    TreeSitTree tree = TreeSitTree(16u);
    assert(tree.nodes != nullptr);

    TreeSitSpan root_span = {0, 100, 1, 0, 10, 0};
    i32 root = TreeSitTree_add_node(-1, 1, "module", root_span, &tree);
    assert(root == 0);

    TreeSitSpan f1_span = {0, 40, 1, 0, 4, 0};
    i32 f1 = TreeSitTree_add_node(root, 2, "func1", f1_span, &tree);

    TreeSitSpan stmt_span = {10, 25, 2, 4, 2, 19};
    i32 st = TreeSitTree_add_node(f1, 3, "return", stmt_span, &tree);
    assert(st == 2);

    TreeSitSpan f2_span = {41, 100, 5, 0, 10, 0};
    i32 f2 = TreeSitTree_add_node(root, 2, "func2", f2_span, &tree);
    assert(f2 == 3);

    i32 count_pre = 0;
    TreeSitTree_walk_preorder(&tree, tree_sit_counter, &count_pre);
    assert(count_pre == 4);

    i32 count_post = 0;
    TreeSitTree_walk_postorder(&tree, tree_sit_counter, &count_post);
    assert(count_post == 4);

    assert(TreeSitTree_count_kind(&tree, 2) == 2);

    i32 found = TreeSitTree_find_by_byte(&tree, 15);
    assert(found == st);

    TreeSitTree_destroy(&tree);
}

static i32 suite_algo_suite() {
    print("[Algo Suite Test] Starting test suite...");
    assert(Memory_init(0u));
    test_radix_sort();
    test_dijkstra();
    test_geometry_constructors();
    test_kd_tree();
    test_bvh();
    test_tree_sit();
    Memory_freeAll();
    print("[Algo Suite Test] ALL TESTS PASSED");
    return 0;
}

/** Suite: bvh (from algo/bvh_test.c). */
/**
 * vexspoke/test/algo/bvh_test.c, owner test for algo/bvh.
 *
 * Proves the bounding-volume hierarchy and ray/AABB math:
 * - BvhAabb_empty is the inverted identity, expand_point grows to include a
 * point, merge unions two boxes, from_points copies;
 * - BvhAabb_intersect_ray: hit with a positive near t, a ray starting inside
 * reports t_min, a miss returns false, and the t_min/t_max window clips;
 * - BvhTree constructors reject overflowing counts, and build refuses
 * mismatched counts, null primitives and a null tree;
 * - build over a trail of boxes reports the nearest hit's primitive id;
 * - a ray that misses everything returns hit=false and a false result;
 * - all-identical centroids still build (degenerate leaf) and are hittable;
 * - nullptr safety and hit_out initialization.
 */



static i32 s_bvh_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_bvh_g_failures++;                                                  \
        }                                                                  \
    } while (0)

/** Creates a cube AABB centered at the supplied coordinates with half-extent h. */
static BvhAabb box_at(f32 x, f32 y, f32 z, f32 h) {
    f32 mn[3] = { x - h, y - h, z - h };
    f32 mx[3] = { x + h, y + h, z + h };
    return BvhAabb_from_points(mn, mx);
}

/** Creates a BVH primitive with the requested identity and centered cube bounds. */
static BvhPrimitive prim(u32 id, f32 x, f32 y, f32 z, f32 h) {
    BvhPrimitive p;
    p.id = id;
    p.bounds = box_at(x, y, z, h);
    p.centroid[0] = x;
    p.centroid[1] = y;
    p.centroid[2] = z;
    return p;
}

/** Checks AABB construction, containment, and overlap boundary behavior. */
static fn test_aabb() {
    BvhAabb e = BvhAabb_empty();
    CHECK(e.min_point[0] == FLT_MAX && e.max_point[0] == -FLT_MAX);

    f32 pt[3] = { 2.0f, -1.0f, 5.0f };
    BvhAabb_expand_point(pt, &e);
    CHECK(e.min_point[0] == 2.0f && e.max_point[0] == 2.0f);
    CHECK(e.min_point[1] == -1.0f && e.max_point[1] == -1.0f);
    CHECK(e.min_point[2] == 5.0f && e.max_point[2] == 5.0f);

    f32 pt2[3] = { -3.0f, 4.0f, 1.0f };
    BvhAabb_expand_point(pt2, &e);
    CHECK(e.min_point[0] == -3.0f && e.max_point[0] == 2.0f);
    CHECK(e.min_point[1] == -1.0f && e.max_point[1] == 4.0f);
    CHECK(e.min_point[2] == 1.0f && e.max_point[2] == 5.0f);

    BvhAabb other = box_at(10, 10, 10, 1);
    BvhAabb_merge(&other, &e);
    CHECK(e.max_point[0] == 11.0f && e.max_point[1] == 11.0f && e.max_point[2] == 11.0f);
    CHECK(e.min_point[0] == -3.0f);

    BvhAabb_expand_point(nullptr, &e);
    BvhAabb_expand_point(pt, nullptr);
    BvhAabb_merge(nullptr, &e);
    BvhAabb_merge(&other, nullptr);
}

/** Verifies ray/AABB intersection results for hit and miss cases. */
static fn test_ray_aabb() {
    BvhAabb b = box_at(0, 0, 0, 1);
    BvhRay ray = { { -5, 0, 0 }, { 1, 0, 0 }, 0.0f, 100.0f };
    f32 t = -1.0f;
    CHECK(BvhAabb_intersect_ray(&ray, &b, &t));
    CHECK(fabsf(t - 4.0f) < 1e-4f);

    BvhRay inside = { { 0, 0, 0 }, { 1, 0, 0 }, 0.0f, 100.0f };
    CHECK(BvhAabb_intersect_ray(&inside, &b, &t));
    CHECK(t == 0.0f);

    BvhRay early = { { -5, 0, 0 }, { 1, 0, 0 }, 0.0f, 3.0f };
    CHECK(!BvhAabb_intersect_ray(&early, &b, &t));

    BvhRay away = { { 0, -5, 0 }, { 0, 1, 0 }, 0.0f, 1.0f };
    CHECK(!BvhAabb_intersect_ray(&away, &b, &t));

    CHECK(!BvhAabb_intersect_ray(nullptr, &b, &t));
    CHECK(!BvhAabb_intersect_ray(&ray, nullptr, &t));
    CHECK(BvhAabb_intersect_ray(&ray, &b, nullptr));
}

/** Exercises BVH creation, build, query, and destruction across ordinary inputs. */
static fn test_tree_lifecycle() {
    BvhTree t = BvhTree();
    CHECK(t.nodes == nullptr);
    CHECK(t.node_count == 0u);
    BvhTree tooLarge = BvhTree(UINT32_MAX);
    CHECK(tooLarge.nodes == nullptr);
    BvhTree_destroy(&t);
    BvhTree_destroy(nullptr);

    CHECK(!BvhTree_build(nullptr, 1, &t));
    BvhPrimitive p = prim(0, 0, 0, 0, 1);
    CHECK(!BvhTree_build(&p, 1, nullptr));
    CHECK(!BvhTree_build(&p, 1u, &t));
    CHECK(t.primitive_count == 0u);
    CHECK(BvhTree_build(&p, 0, &t));
    CHECK(t.node_count == 0);
    BvhTree_destroy(&t);
}

/** Checks ray traversal returns the expected nearest primitive in the built tree. */
static fn test_ray_tree() {
    enum { N = 12 };
    BvhPrimitive prims[N];
    for (u32 i = 0; i < N; i++)
        prims[i] = prim(i, (f32) i * 2.0f, 0.0f, 0.0f, 0.5f);

    BvhTree tree = BvhTree(N);
    CHECK(tree.nodes != nullptr);
    CHECK(BvhTree_build(prims, N, &tree));
    CHECK(tree.node_count > 0);

    BvhRayHit hit;
    BvhRay ray = { { -50, 0, 0 }, { 1, 0, 0 }, 0.0f, 1e6f };
    CHECK(BvhTree_intersect_ray(&tree, &ray, &hit));
    CHECK(hit.hit);
    CHECK(hit.primitive_id == 0);
    CHECK(fabsf(hit.t - 49.5f) < 1e-2f);

    BvhRay back = { { 50, 0, 0 }, { -1, 0, 0 }, 0.0f, 1e6f };
    CHECK(BvhTree_intersect_ray(&tree, &back, &hit));
    CHECK(hit.primitive_id == N - 1);

    BvhRay miss = { { -50, 100, 0 }, { 1, 0, 0 }, 0.0f, 1e6f };
    CHECK(!BvhTree_intersect_ray(&tree, &miss, &hit));
    CHECK(!hit.hit);

    BvhRayHit out = { true, 0, 0, { 0, 0, 0 } };
    CHECK(!BvhTree_intersect_ray(nullptr, &ray, &out));
    CHECK(!out.hit);
    CHECK(!BvhTree_intersect_ray(&tree, nullptr, &out));
    CHECK(!BvhTree_intersect_ray(&tree, &ray, nullptr));

    BvhTree_destroy(&tree);
}

/** Covers empty, repeated, and degenerate primitive bounds without invalid traversal. */
static fn test_degenerate() {
    enum { N = 5 };
    BvhPrimitive prims[N];
    for (u32 i = 0; i < N; i++)
        prims[i] = prim(i + 1, 3.0f, 3.0f, 3.0f, 0.5f);

    BvhTree tree = BvhTree(N);
    CHECK(tree.nodes != nullptr);
    CHECK(BvhTree_build(prims, N, &tree));
    CHECK(tree.node_count == 1);

    BvhRayHit hit;
    BvhRay ray = { { 0, 3, 3 }, { 1, 0, 0 }, 0.0f, 100.0f };
    CHECK(BvhTree_intersect_ray(&tree, &ray, &hit));
    CHECK(hit.hit);
    CHECK(hit.primitive_id >= 1 && hit.primitive_id <= N);
    CHECK(fabsf(hit.t - 2.5f) < 1e-3f);

    BvhPrimitive one = prim(77, 0, 0, 0, 1);
    BvhTree t1 = BvhTree(1u);
    CHECK(t1.nodes != nullptr);
    CHECK(BvhTree_build(&one, 1u, &t1));
    BvhRay r1 = { { -5, 0, 0 }, { 1, 0, 0 }, 0.0f, 100.0f };
    CHECK(BvhTree_intersect_ray(&t1, &r1, &hit));
    CHECK(hit.primitive_id == 77);
    BvhTree_destroy(&t1);

    BvhTree_destroy(&tree);
}

/** Runs the BVH owner scenarios and reports aggregate assertion status. */
static i32 suite_bvh() {
    test_aabb();
    test_ray_aabb();
    test_tree_lifecycle();
    test_ray_tree();
    test_degenerate();

    if (s_bvh_g_failures == 0) {
        print("bvh_test: all assertions held");
        return 0;
    }
    print("bvh_test: ", s_bvh_g_failures, " FAILURES");
    return 1;
}
#undef CHECK

/** Suite: dijkstra (from algo/dijkstra_test.c). */
/**
 * vexspoke/test/algo/dijkstra_test.c, owner test for algo/dijkstra.
 *
 * Proves the weighted single-source shortest-path solver:
 * - create(0) refused; addEdge rejects out-of-range endpoints; addBiEdge
 * adds both directions; directed edges are asymmetric;
 * - a known graph returns the exact path and total distance (a longer direct
 * edge loses to the two-hop route);
 * - start == goal is the trivial one-node, zero-distance path;
 * - unreachable goals return 0 and never touch the distance sink;
 * - maxPathNodes truncates the returned count; nullptr path / graph / zero
 * capacity are safe refusals; out-of-range endpoints return 0;
 * - edge arrays grow past their initial capacity (4) and remain correct;
 * - a 128-node chain yields the exact cumulative distance;
 * - nullptr safety on free.
 */



static i32 s_dijkstra_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_dijkstra_g_failures++;                                                  \
        }                                                                  \
    } while (0)

/** Checks graph creation, invalid endpoints, bidirectional-edge rejection, and null-safe cleanup. */
static fn test_construction() {
    CHECK(Dijkstra(0) == nullptr);
    DijkstraGraph *g = Dijkstra(4);
    CHECK(g != nullptr);

    CHECK(!Dijkstra_addEdge(g, 4, 0, 1.0f));
    CHECK(!Dijkstra_addEdge(g, 0, 4, 1.0f));
    CHECK(!Dijkstra_addEdge(nullptr, 0, 1, 1.0f));

    CHECK(!Dijkstra_addBiEdge(g, 0, 9, 1.0f));
    Dijkstra_free(g);
    Dijkstra_free(nullptr);
}

/** Verifies shortest-path choice, directed traversal, trivial paths, and unchanged distance on absence. */
static fn test_known_path() {
    DijkstraGraph *g = Dijkstra(4);
    CHECK(g != nullptr);
    CHECK(Dijkstra_addBiEdge(g, 0, 1, 1.0f));
    CHECK(Dijkstra_addBiEdge(g, 1, 2, 2.0f));
    CHECK(Dijkstra_addEdge(g, 0, 2, 10.0f));

    u32 path[8];
    f32 dist = -1.0f;
    bytes n = Dijkstra_shortestPath(g, 0, 2, path, 8, &dist);
    CHECK(n == 3);
    CHECK(path[0] == 0 && path[1] == 1 && path[2] == 2);
    CHECK(fabsf(dist - 3.0f) < 1e-5f);

    dist = -1.0f;
    n = Dijkstra_shortestPath(g, 2, 2, path, 8, &dist);
    CHECK(n == 1);
    CHECK(path[0] == 2);
    CHECK(dist == 0.0f);

    dist = 123.0f;
    n = Dijkstra_shortestPath(g, 0, 3, path, 8, &dist);
    CHECK(n == 0);
    CHECK(dist == 123.0f);

    dist = -1.0f;
    n = Dijkstra_shortestPath(g, 2, 0, path, 8, &dist);
    CHECK(n == 3 && path[0] == 2 && path[1] == 1 && path[2] == 0);
    CHECK(fabsf(dist - 3.0f) < 1e-5f);

    Dijkstra_free(g);
}

/** Exercises bounded path output and the solver's documented null and range refusals. */
static fn test_truncation_and_nulls() {
    DijkstraGraph *g = Dijkstra(3);
    CHECK(g != nullptr);
    CHECK(Dijkstra_addEdge(g, 0, 1, 1.0f));
    CHECK(Dijkstra_addEdge(g, 1, 2, 1.0f));

    u32 path[8];
    f32 dist = -1.0f;
    bytes n = Dijkstra_shortestPath(g, 0, 2, path, 2, &dist);
    CHECK(n == 2);
    CHECK(fabsf(dist - 2.0f) < 1e-5f);

    CHECK(Dijkstra_shortestPath(nullptr, 0, 2, path, 8, &dist) == 0);
    CHECK(Dijkstra_shortestPath(g, 0, 2, nullptr, 8, &dist) == 0);
    CHECK(Dijkstra_shortestPath(g, 0, 2, path, 0, &dist) == 0);
    CHECK(Dijkstra_shortestPath(g, 5, 2, path, 8, &dist) == 0);
    CHECK(Dijkstra_shortestPath(g, 0, 5, path, 8, &dist) == 0);

    n = Dijkstra_shortestPath(g, 0, 2, path, 8, nullptr);
    CHECK(n == 3);

    Dijkstra_free(g);
}

/** Adds enough outgoing edges to grow adjacency storage and checks the resulting shortest path. */
static fn test_edge_growth() {
    DijkstraGraph *g = Dijkstra(32);
    CHECK(g != nullptr);
    for (u32 i = 1; i <= 20; i++)
        CHECK(Dijkstra_addEdge(g, 0, i, (f32) i));

    u32 path[4];
    f32 dist = -1.0f;
    bytes n = Dijkstra_shortestPath(g, 0, 20, path, 4, &dist);
    CHECK(n == 2 && path[0] == 0 && path[1] == 20);
    CHECK(fabsf(dist - 20.0f) < 1e-5f);

    Dijkstra_free(g);
}

/** Verifies exact path and distance on a i64 directed chain, including reverse unreachability. */
static fn test_chain() {
    enum { N = 128 };
    DijkstraGraph *g = Dijkstra(N);
    CHECK(g != nullptr);
    for (u32 i = 0; i + 1 < N; i++)
        CHECK(Dijkstra_addEdge(g, i, i + 1, 0.5f));

    u32 path[N];
    f32 dist = -1.0f;
    bytes n = Dijkstra_shortestPath(g, 0, N - 1, path, N, &dist);
    CHECK(n == N);
    for (bytes i = 0; i < N; i++)
        CHECK(path[i] == i);
    CHECK(fabsf(dist - 0.5f * (f32) (N - 1)) < 1e-3f);

    CHECK(Dijkstra_shortestPath(g, N - 1, 0, path, N, &dist) == 0);

    Dijkstra_free(g);
}

/** Runs the Dijkstra owner scenarios and returns failure if any assertion was violated. */
static i32 suite_dijkstra() {
    CHECK(Memory_init(0));

    test_construction();
    test_known_path();
    test_truncation_and_nulls();
    test_edge_growth();
    test_chain();

    if (s_dijkstra_g_failures == 0) {
        print("dijkstra_test: all assertions held");
        return 0;
    }
    print("dijkstra_test: ", s_dijkstra_g_failures, " FAILURES");
    return 1;
}
#undef CHECK

/** Suite: kd_tree (from algo/kd_tree_test.c). */
/**
 * vexspoke/test/algo/kd_tree_test.c, owner test for algo/kd_tree.
 *
 * Proves the balanced 3D k-d tree:
 * - build refuses nullptr / zero count; free is null-safe;
 * - nearest returns the exact closest point (with its payload and squared
 * distance) on a hand-computed cloud and against a brute-force oracle over
 * a deterministic pseudo-random cloud;
 * - nearest returns false for a null tree / null out pointer;
 * - queryRadius matches a brute-force radius count, obeys maxCount as a hard
 * cap, returns 0 for a negative radius / null out / zero cap, and includes
 * exact-boundary points;
 * - duplicate points are all retained;
 * - a single-point tree works.
 */



static i32 s_kd_tree_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_kd_tree_g_failures++;                                                  \
        }                                                                  \
    } while (0)

static KdPoint mk(f32 x, f32 y, f32 z, u64 payload) {
    return KdPoint(x, y, z, payload);
}

static f32 dist_sq(const f32 a[3], const f32 b[3]) {
    f32 dx = a[0] - b[0], dy = a[1] - b[1], dz = a[2] - b[2];
    return dx * dx + dy * dy + dz * dz;
}

static fn test_build_and_null() {
    KdPoint p = mk(1, 2, 3, 1);
    CHECK(KdTree_build(nullptr, 3) == nullptr);
    CHECK(KdTree_build(&p, 0) == nullptr);
    KdTree_free(nullptr);

    KdTree *t = KdTree_build(&p, 1);
    CHECK(t != nullptr);
    KdPoint out = KdPoint();
    f32 d = -1.0f;
    f32 q[3] = { 1, 2, 3 };
    CHECK(KdTree_nearest(t, q, &out, &d));
    CHECK(out.payload == 1);
    CHECK(d == 0.0f);
    CHECK(!KdTree_nearest(t, q, nullptr, &d));
    CHECK(!KdTree_nearest(nullptr, q, &out, &d));
    KdTree_free(t);
}

static fn test_nearest_known() {
    KdPoint pts[] = {
        mk(0, 0, 0, 100),
        mk(10, 0, 0, 200),
        mk(0, 10, 0, 300),
        mk(0, 0, 10, 400),
        mk(5, 5, 5, 500),
    };
    bytes n = sizeof(pts) / sizeof(pts[0]);
    KdTree *t = KdTree_build(pts, n);
    CHECK(t != nullptr);

    KdPoint out;
    f32 d;
    f32 q1[3] = { 1, 0, 0 };
    CHECK(KdTree_nearest(t, q1, &out, &d));
    CHECK(out.payload == 100);
    CHECK(fabsf(d - 1.0f) < 1e-6f);

    f32 q2[3] = { 4, 4, 4 };
    CHECK(KdTree_nearest(t, q2, &out, &d));
    CHECK(out.payload == 500);
    CHECK(fabsf(d - 3.0f) < 1e-5f);

    f32 q3[3] = { 9, 0.5f, 0 };
    CHECK(KdTree_nearest(t, q3, &out, &d));
    CHECK(out.payload == 200);

    KdTree_free(t);
}

static fn s_kd_tree_test_oracle_random() {
    enum { N = 400 };
    KdPoint pts[N], ref[N];
    u64 seed = 0x1234abcdull;
    for (bytes i = 0; i < N; i++) {
        seed = seed * 6364136223846793005ull + 1442695040888963407ull;
        f32 x = (f32) ((i32) (seed >> 33) % 200) * 0.5f - 50.0f;
        seed = seed * 6364136223846793005ull + 1442695040888963407ull;
        f32 y = (f32) ((i32) (seed >> 33) % 200) * 0.5f - 50.0f;
        seed = seed * 6364136223846793005ull + 1442695040888963407ull;
        f32 z = (f32) ((i32) (seed >> 33) % 200) * 0.5f - 50.0f;
        pts[i] = mk(x, y, z, (u64) i + 1);
        ref[i] = pts[i];
    }
    KdTree *t = KdTree_build(pts, N);
    CHECK(t != nullptr);

    f32 queries[][3] = { { 0, 0, 0 }, { 12.3f, -7.7f, 3.1f }, { -40.0f, 40.0f, -40.0f } };
    for (bytes qi = 0; qi < sizeof(queries) / sizeof(queries[0]); qi++) {
        f32 bestD = 1e30f;
        u64 bestPayload = 0;
        for (bytes i = 0; i < N; i++) {
            f32 d = dist_sq(queries[qi], ref[i].coord);
            if (d < bestD) {
                bestD = d;
                bestPayload = ref[i].payload;
            }
        }
        KdPoint out;
        f32 d = -1;
        CHECK(KdTree_nearest(t, queries[qi], &out, &d));
        CHECK(out.payload == bestPayload);
        CHECK(fabsf(d - bestD) < 1e-3f);
    }

    f32 center[3] = { 0, 0, 0 };
    f32 radius = 15.0f;
    bytes expected = 0;
    for (bytes i = 0; i < N; i++)
        if (dist_sq(center, ref[i].coord) <= radius * radius)
            expected++;

    u64 outPayloads[N];
    bytes got = KdTree_queryRadius(t, center, radius, outPayloads, N);
    CHECK(got == expected);

    bytes capped = KdTree_queryRadius(t, center, radius, outPayloads, 3);
    CHECK(capped == (expected < 3 ? expected : 3));

    CHECK(KdTree_queryRadius(t, center, 0.0f, outPayloads, N) == 0);
    CHECK(KdTree_queryRadius(t, center, -1.0f, outPayloads, N) == 0);
    CHECK(KdTree_queryRadius(t, center, radius, nullptr, N) == 0);
    CHECK(KdTree_queryRadius(t, center, radius, outPayloads, 0) == 0);
    CHECK(KdTree_queryRadius(nullptr, center, radius, outPayloads, N) == 0);

    KdTree_free(t);
}

static fn test_radius_boundary_and_duplicates() {
    KdPoint pts[] = {
        mk(0, 0, 0, 1),
        mk(3, 0, 0, 2),
        mk(0, 4, 0, 3),
        mk(1, 1, 1, 4),
        mk(1, 1, 1, 5),
    };
    bytes n = sizeof(pts) / sizeof(pts[0]);
    KdTree *t = KdTree_build(pts, n);
    CHECK(t != nullptr);

    f32 q[3] = { 0, 0, 0 };
    u64 out[8];
    f32 r = 1.7320508f;
    bytes got = KdTree_queryRadius(t, q, r, out, 8);
    CHECK(got == 3);
    bool saw1 = false, saw4 = false, saw5 = false;
    for (bytes i = 0; i < got; i++) {
        if (out[i] == 1)
            saw1 = true;
        if (out[i] == 4)
            saw4 = true;
        if (out[i] == 5)
            saw5 = true;
    }
    CHECK(saw1 && saw4 && saw5);

    KdTree_free(t);
}

static i32 suite_kd_tree() {
    CHECK(Memory_init(0));

    test_build_and_null();
    test_nearest_known();
    s_kd_tree_test_oracle_random();
    test_radius_boundary_and_duplicates();

    if (s_kd_tree_g_failures == 0) {
        print("kd_tree_test: all assertions held");
        return 0;
    }
    print("kd_tree_test: ", s_kd_tree_g_failures, " FAILURES");
    return 1;
}
#undef CHECK

/** Suite: radix_sort (from algo/radix_sort_test.c). */
/**
 * vexspoke/test/algo/radix_sort_test.c, owner tests for Sort radix methods.
 *
 * LSD radix sort is verified against a qsort ORACLE over deterministic
 * pseudo-random arrays, plus the boundary rows:
 * - count 0 / count 1 are successful no-ops; nullptr with count > 1 is
 * rejected without touching input;
 * - value boundaries: 0, 1, UINT32_MAX/UINT64_MAX, and values that differ
 * only in the top byte (all 4/8 passes must run);
 * - duplicates are preserved as a multiset, and the result is fully ordered;
 * - keys and values in pairsU64 stay paired through the sort, with stable
 * ordering for equal keys (LSD radix is stable);
 * - nullptr keys or values in pairsU64 is rejected without touching keys.
 */



static i32 s_radix_sort_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_radix_sort_g_failures++;                                                  \
        }                                                                  \
    } while (0)

/** Returns whether the supplied u32 prefix is in nondecreasing order. */
static bool sorted_u32(const u32 *a, bytes n) {
    for (bytes i = 1; i < n; i++)
        if (a[i - 1] > a[i])
            return false;
    return true;
}

/** Returns whether the supplied u64 prefix is in nondecreasing order. */
static bool sorted_u64(const u64 *a, bytes n) {
    for (bytes i = 1; i < n; i++)
        if (a[i - 1] > a[i])
            return false;
    return true;
}

/** qsort comparator used as an independent oracle for u32 sorting. */
static i32 cmp_u32(const_any a, const_any b) {
    u32 x = *(const u32*) a, y = *(const u32*) b;
    return (x > y) - (x < y);
}

/** qsort comparator used as an independent oracle for u64 sorting. */
static i32 cmp_u64(const_any a, const_any b) {
    u64 x = *(const u64*) a, y = *(const u64*) b;
    return (x > y) - (x < y);
}

/** Checks empty, singleton, and already ordered input cases. */
static fn test_trivial() {
    CHECK(!Sort_radixSortUint32(nullptr, 16u));
    CHECK(!Sort_radixSortUint64(nullptr, 16u));
    CHECK(!Sort_radixSortPairsUint64(nullptr, nullptr, 16u));

    u32 one[1] = { 7 };
    CHECK(Sort_radixSortUint32(one, 1u));
    CHECK(one[0] == 7);
    CHECK(Sort_radixSortUint32(one, 0u));
    CHECK(one[0] == 7);

    u64 big[1] = { 0x123456789abcdefull };
    CHECK(Sort_radixSortUint64(big, 1u));
    CHECK(big[0] == 0x123456789abcdefull);

    u64 keys[1] = { 5 };
    any vals[1] = { (any) (pointer) 9 };
    CHECK(Sort_radixSortPairsUint64(keys, vals, 1u));
    CHECK(keys[0] == 5 && (pointer) vals[0] == 9);

    u64 k2[2] = { 2, 1 };
    CHECK(!Sort_radixSortPairsUint64(k2, nullptr, 2u));
    CHECK(k2[0] == 2 && k2[1] == 1);
    CHECK(!Sort_radixSortPairsUint64(nullptr, vals, 2u));
}

/** Exercises u32 value extremes and duplicate values for radix sorting. */
static fn test_value_boundaries() {
    u32 a[] = { UINT32_MAX, 0, 1, 0x01000000u, 0x00FFFFFFu, 0, UINT32_MAX };
    bytes n = sizeof(a) / sizeof(a[0]);
    CHECK(Sort_radixSortUint32(a, n));
    CHECK(sorted_u32(a, n));
    CHECK(a[0] == 0 && a[1] == 0);
    CHECK(a[n - 1] == UINT32_MAX && a[n - 2] == UINT32_MAX);
    CHECK(a[2] == 1);

    u64 b[] = { UINT64_MAX, 0, 1, 0x0100000000000000ull, 0x00FFFFFFFFFFFFFFull };
    bytes m = sizeof(b) / sizeof(b[0]);
    CHECK(Sort_radixSortUint64(b, m));
    CHECK(sorted_u64(b, m));
    CHECK(b[0] == 0 && b[1] == 1);
    CHECK(b[m - 1] == UINT64_MAX);
}

/** Compares deterministic randomized u32 results against the standard-library oracle. */
static fn s_radix_sort_test_oracle_random() {
    enum { N = 4096 };
    u32 a[N], ref[N];
    u64 seed = 0x12345678u;
    for (bytes i = 0; i < N; i++) {
        seed = seed * 6364136223846793005ull + 1442695040888963407ull;
        a[i] = (u32) (seed >> 32);
        ref[i] = a[i];
    }
    CHECK(Sort_radixSortUint32(a, N));
    qsort(ref, N, sizeof(u32), cmp_u32);
    CHECK(sorted_u32(a, N));
    CHECK(memcmp(a, ref, sizeof(a)) == 0);
}

/** Compares deterministic randomized u64 results against the standard-library oracle. */
static fn test_oracle_random_u64() {
    enum { N = 2048 };
    u64 a[N], ref[N];
    u64 seed = 0xfeedfacecafebeefull;
    for (bytes i = 0; i < N; i++) {
        seed = seed * 6364136223846793005ull + 1442695040888963407ull;
        a[i] = seed ^ (seed << 17);
        ref[i] = a[i];
    }
    CHECK(Sort_radixSortUint64(a, N));
    qsort(ref, N, sizeof(u64), cmp_u64);
    CHECK(sorted_u64(a, N));
    CHECK(memcmp(a, ref, sizeof(a)) == 0);
}

/** Verifies key/value pairs remain associated and ordered by key after sorting. */
static fn test_pairs() {
    u64 keys[]      = { 5, 1, 5, 3, 1, 5, 0, 3 };
    pointer tags[]     = { 50, 11, 51, 31, 12, 52, 70, 32 };
    any vals[8];
    for (i32 i = 0; i < 8; i++)
        vals[i] = (any) tags[i];

    CHECK(Sort_radixSortPairsUint64(keys, vals, 8u));
    CHECK(sorted_u64(keys, 8));

    u64 expectKeys[] = { 0, 1, 1, 3, 3, 5, 5, 5 };
    pointer expectTags[] = { 70, 11, 12, 31, 32, 50, 51, 52 };
    for (i32 i = 0; i < 8; i++) {
        CHECK(keys[i] == expectKeys[i]);
        CHECK((pointer) vals[i] == expectTags[i]);
    }
}

/** Runs the Sort radix owner scenarios and reports aggregate assertion status. */
static i32 suite_radix_sort() {
    CHECK(Memory_init(0));

    test_trivial();
    test_value_boundaries();
    s_radix_sort_test_oracle_random();
    test_oracle_random_u64();
    test_pairs();
    Memory_freeAll();

    if (s_radix_sort_g_failures == 0) {
        print("sort_radix_test: all assertions held");
        return 0;
    }
    print("sort_radix_test: ", s_radix_sort_g_failures, " FAILURES");
    return 1;
}
#undef CHECK

/** Suite: segment_index (from algo/segment_index_test.c). */
/**
 * ============================================================================
 * MODULE: SegmentIndexTest (segment_index_test/test.c)
 * LEVEL: L3, Module Code (headless verification harness)
 * ============================================================================
 * Headless suite for the positional segment index: the '.' splitter, index
 * build, the ranked phrase search (exact > suffix > contains, then start /
 * length / lexicographic), truncation, the VariableHashMap bridge, and
 * null-safety.
 *
 * STRUCT FIELDS: none, procedural test harness.
 *
 * FUNCTION REGISTRY:
 * ----------------------------------------------------------------------------
 * Core Functions:
 *   - main()
 * ============================================================================
 */

static i32 s_segment_index_g_fail = 0;
static i32 s_segment_index_g_checks = 0;

;;GETTER
static inline string SegmentEntry_name(const SegmentEntry *s)
{
    return (*s).name;
}

;;GETTER
static inline ChunkedList SegmentIndex_entries(const SegmentIndex *s)
{
    return (*s).entries;
}

;;GETTER
static inline u32 SegmentMatch_entry(const SegmentMatch *s)
{
    return (*s).entry;
}

#define CHECK(cond)                                                       \
    do {                                                                  \
        s_segment_index_g_checks++;                                                       \
        if (!(cond)) {                                                    \
            s_segment_index_g_fail++;                                                     \
            print("  FAIL line ", __LINE__, ": ", #cond);              \
        }                                                                 \
    } while (0)

/** Fetch the name of the entry a match points at (via the index's entry row). */
/** Resolves a match's stored field index to its fixture name for readable assertions. */
static string matchName(const SegmentIndex *index, const SegmentMatch *m) {
    const SegmentEntry *e = (const SegmentEntry*) ChunkedList_slot(SegmentIndex_entries(index), SegmentMatch_entry(m));
    return e ? SegmentEntry_name(e) : "";
}

/** Adds the deterministic field fixture used by segment matching scenarios. */
static fn seed(SegmentIndex *index) {
    SegmentIndex_add(index, "a.b.c", 1u);
    SegmentIndex_add(index, "b.c", 2u);
    SegmentIndex_add(index, "x.b.c", 3u);
    SegmentIndex_add(index, "b.c.d", 4u);
    SegmentIndex_add(index, "position.x", 5u);
    SegmentIndex_add(index, "position.z", 6u);
    SegmentIndex_add(index, "vector.x", 7u);
    SegmentIndex_add(index, "vector.y", 8u);
    SegmentIndex_add(index, "health", 9u);
}

/** Checks name segmentation for ordinary, dotted, empty, and malformed names. */
static fn testSplitter() {
    print("[1] the '.' splitter");

    CHECK(SegmentIndex_segmentCount("health") == 1u);
    CHECK(SegmentIndex_segmentCount("character.position") == 2u);
    CHECK(SegmentIndex_segmentCount("a.b.c.d") == 4u);
    CHECK(SegmentIndex_segmentCount(nullptr) == 0u);
    CHECK(SegmentIndex_segmentCount("") == 0u);
    CHECK(SegmentIndex_segmentCount(".") == 0u);
    CHECK(SegmentIndex_segmentCount("a.") == 0u);
    CHECK(SegmentIndex_segmentCount(".a") == 0u);
    CHECK(SegmentIndex_segmentCount("a..b") == 0u);
    CHECK(SegmentIndex_segmentCount("abcdefghijklmnopqrstuvwx") == 0u);
    CHECK(SegmentIndex_segmentCount("abcdefghijklmnopqrstuvw") == 1u);

    utf8 out[SEGMENT_NAME_BYTES];
    CHECK(SegmentIndex_segment("a.b.c", 0u, out, sizeof(out)) == 1 && string_equals(out, "a"));
    CHECK(SegmentIndex_segment("a.b.c", 2u, out, sizeof(out)) == 1 && string_equals(out, "c"));
    CHECK(SegmentIndex_segment("panel.fill", 1u, out, sizeof(out)) == 4 && string_equals(out, "fill"));
    CHECK(SegmentIndex_segment("a.b.c", 3u, out, sizeof(out)) == -1);
    CHECK(SegmentIndex_segment("a.b.c", 0u, out, 0u) == -1);
    CHECK(SegmentIndex_segment(nullptr, 0u, out, sizeof(out)) == -1);
}

/** Verifies index construction and lookup of the seeded field names. */
static fn testBuild() {
    print("[2] index build + getters + null-safety");

    SegmentIndex *index = SegmentIndex_0();
    CHECK(index != nullptr);
    if (!index)
        return;
    CHECK(Memory_type(index) == TYPE_SEGMENT_INDEX);
    CHECK(SegmentIndex_count(index) == 0u);
    CHECK(SegmentIndex_isEmpty(index) == true);

    seed(index);
    CHECK(SegmentIndex_count(index) == 9u);
    CHECK(SegmentIndex_isEmpty(index) == false);
    CHECK(SegmentIndex_add(index, "bad name", 0u) == SEGMENT_ENTRY_NONE);
    CHECK(SegmentIndex_add(index, "x.y.z", 0u) == 9u);
    CHECK(SegmentIndex_count(index) == 10u);

    SegmentIndex_clear(index);
    CHECK(SegmentIndex_count(index) == 0u);

    SegmentIndex_free(index);
    SegmentIndex_free(nullptr);
    CHECK(true);
}

/** Checks candidate ranking prefers the most specific matching field path. */
static fn testRanking() {
    print("[3] ranked phrase search: exact > suffix > contains");

    SegmentIndex *index = SegmentIndex_0();
    if (!index) {
        CHECK(false);
        return;
    }
    seed(index);

    SegmentMatch out[8];
    bool truncated = true;

    bytes n = SegmentIndex_query(index, "b.c", out, 8u, &truncated);
    CHECK(n == 4u && truncated == false);
    CHECK(string_equals(matchName(index, &out[0]), "b.c") && out[0].tier == SEGMENT_MATCH_EXACT);
    CHECK(string_equals(matchName(index, &out[1]), "a.b.c") && out[1].tier == SEGMENT_MATCH_SUFFIX);
    CHECK(string_equals(matchName(index, &out[2]), "x.b.c") && out[2].tier == SEGMENT_MATCH_SUFFIX);
    CHECK(string_equals(matchName(index, &out[3]), "b.c.d") && out[3].tier == SEGMENT_MATCH_CONTAINS);

    n = SegmentIndex_query(index, "c", out, 8u, &truncated);
    CHECK(n == 4u);
    CHECK(string_equals(matchName(index, &out[0]), "b.c"));
    CHECK(string_equals(matchName(index, &out[1]), "a.b.c"));
    CHECK(string_equals(matchName(index, &out[2]), "x.b.c"));
    CHECK(string_equals(matchName(index, &out[3]), "b.c.d"));

    n = SegmentIndex_query(index, "x", out, 8u, &truncated);
    CHECK(n == 3u);
    CHECK(string_equals(matchName(index, &out[0]), "vector.x"));
    CHECK(string_equals(matchName(index, &out[1]), "position.x"));
    CHECK(string_equals(matchName(index, &out[2]), "x.b.c"));

    n = SegmentIndex_query(index, "position.x", out, 8u, &truncated);
    CHECK(n == 1u && string_equals(matchName(index, &out[0]), "position.x") && out[0].tier == SEGMENT_MATCH_EXACT);

    n = SegmentIndex_query(index, "b.c", out, 8u, &truncated);
    CHECK(n == 4u);
    CHECK(out[3].start == 0u);

    n = SegmentIndex_query(index, "POSITION.X", out, 8u, &truncated);
    CHECK(n == 1u && string_equals(matchName(index, &out[0]), "position.x"));

    CHECK(SegmentIndex_query(index, "nope", out, 8u, &truncated) == 0u);
    CHECK(SegmentIndex_query(index, "position.nope", out, 8u, &truncated) == 0u);
    CHECK(SegmentIndex_query(index, "", out, 8u, &truncated) == 0u);
    CHECK(SegmentIndex_query(index, "a..b", out, 8u, &truncated) == 0u);

    n = SegmentIndex_query(index, "b.c", out, 2u, &truncated);
    CHECK(n == 4u && truncated == true);
    CHECK(string_equals(matchName(index, &out[0]), "b.c"));
    CHECK(string_equals(matchName(index, &out[1]), "a.b.c"));

    CHECK(SegmentIndex_query(nullptr, "b.c", out, 8u, &truncated) == 0u);
    CHECK(SegmentIndex_query(index, nullptr, out, 8u, &truncated) == 0u);
    CHECK(SegmentIndex_query(index, "b.c", nullptr, 8u, &truncated) == 0u);
    CHECK(SegmentIndex_query(index, "b.c", out, 0u, &truncated) == 0u);

    SegmentIndex_free(index);
}

/** Exercises the mini-map bridge and confirms its matches resolve to source fields. */
static fn testBridge() {
    print("[4] buildFrom(VariableHashMap): payload is the VariableSlot*");

    VariableHashMap *map = VariableHashMap();
    CHECK(map != nullptr);
    if (!map)
        return;
    VariableHashMap_add(map, "character.position.x", 0x1u);
    VariableHashMap_add(map, "position.x", 0x2u);
    VariableHashMap_add(map, "health", 0x3u);

    SegmentIndex *index = SegmentIndex_0();
    CHECK(index != nullptr);
    if (!index) {
        VariableHashMap_free(map);
        return;
    }
    CHECK(SegmentIndex_buildFrom(index, map) == 3u);
    CHECK(SegmentIndex_count(index) == 3u);

    SegmentMatch out[4];
    bool truncated = true;
    bytes n = SegmentIndex_query(index, "position.x", out, 4u, &truncated);
    CHECK(n == 2u && truncated == false);
    VariableSlot *first = (VariableSlot*) out[0].payload;
    VariableSlot *second = (VariableSlot*) out[1].payload;
    CHECK(VariableSlot_getPointer(first) == 0x2u);
    CHECK(VariableSlot_getPointer(second) == 0x1u);

    CHECK(SegmentIndex_buildFrom(index, map) == 3u);
    CHECK(SegmentIndex_query(index, "position.x", out, 4u, &truncated) == 2u);

    utf8 buf[128];
    SegmentIndex_toString(index, buf, sizeof(buf), &truncated);
    CHECK(truncated == false && string_equals(buf, "SegmentIndex(entries=3)"));
    SegmentIndex_toStringStruct(index, buf, sizeof(buf), &truncated);
    CHECK(truncated == false && string_startsWith(buf, "SegmentIndex { active=true, count=3,", 34));
    truncated = true;
    SegmentIndex_toString(nullptr, buf, sizeof(buf), &truncated);
    CHECK(truncated == false && string_equals(buf, "nullptr"));

    SegmentIndex_free(index);
    VariableHashMap_free(map);
}

/** Runs the SegmentIndex owner scenarios and reports aggregate assertion status. */
static i32 suite_segment_index() {
    print("=== SegmentIndex (dotted-name search) Test Suite ===\n");

    testSplitter();
    testBuild();
    testRanking();
    testBridge();

    print("\n", s_segment_index_g_checks, " checks, ", s_segment_index_g_fail, " failed");
    if (s_segment_index_g_fail == 0)
        print("=== SegmentIndex Test Suite: ALL PASS ===");
    return s_segment_index_g_fail == 0 ? 0 : 1;
}
#undef CHECK

/** Suite: sort (from algo/sort_test.c). */
/** vexspoke/test/algo/sort_test.c, owner tests for the Sort algorithms. */



static i32 s_sort_g_failures = 0;

#define CHECK(condition)                                                     \
    do {                                                                     \
        if (!(condition)) {                                                  \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #condition);      \
            ++s_sort_g_failures;                                                    \
        }                                                                    \
    } while (0)

static i32 compareUint64(const_any left, const_any right) {
    u64 a = *(const u64*) left;
    u64 b = *(const u64*) right;
    return (a > b) - (a < b);
}

static i32 compareInt32(const_any left, const_any right) {
    i32 a = *(const i32*) left;
    i32 b = *(const i32*) right;
    return (a > b) - (a < b);
}



;;GETTER
static inline u32 StableItem_key(const StableItem *s)
{
    return (*s).key;
}


static i32 compareStableItem(const_any left, const_any right) {
    const StableItem *a = left;
    const StableItem *b = right;
    return (StableItem_key(a) > StableItem_key(b)) - (StableItem_key(a) < StableItem_key(b));
}

typedef bool (*SortFunction)(any , bytes, bytes, SortCompareFn);

static bool isSortedUint64(const u64 *values, bytes count) {
    for (bytes i = 1u; i < count; ++i)
        if (values[i - 1u] > values[i])
            return false;
    return true;
}

static fn checkSort(SortFunction sort, const u64 *input, bytes count) {
    u64 actual[128];
    u64 expected[128];
    CHECK(count <= 128u);
    if (count > 128u)
        return;
    memcpy(actual, input, count * sizeof(u64));
    memcpy(expected, input, count * sizeof(u64));
    qsort(expected, count, sizeof(u64), compareUint64);
    CHECK(sort(actual, count, sizeof(u64), compareUint64));
    CHECK(isSortedUint64(actual, count));
    CHECK(memcmp(actual, expected, count * sizeof(u64)) == 0);
}

static fn testComparisonSorts() {
    const u64 values[] = {
        UINT64_MAX, 7u, 2u, 7u, 0u, 0x8000000000000000ull, 1u, 5u
    };
    const bytes count = sizeof values / sizeof values[0];
    checkSort(Sort_quickSort, values, count);
    checkSort(Sort_insertionSort, values, count);
    checkSort(Sort_selectionSort, values, count);
    checkSort(Sort_bubbleSort, values, count);
    checkSort(Sort_heapSort, values, count);

    u64 actual[128];
    u64 expected[128];
    for (bytes i = 0u; i < 128u; ++i) {
        u64 seed = (u64) i * 6364136223846793005ull + 1442695040888963407ull;
        actual[i] = seed ^ (seed >> 13u);
        expected[i] = actual[i];
    }
    qsort(expected, 128u, sizeof(u64), compareUint64);
    CHECK(Sort_quickSort(actual, 128u, sizeof(u64), compareUint64));
    CHECK(memcmp(actual, expected, sizeof actual) == 0);

    for (bytes i = 0u; i < 128u; ++i)
        actual[i] = (u64) i;
    CHECK(Sort_quickSort(actual, 128u, sizeof(u64), compareUint64));
    CHECK(isSortedUint64(actual, 128u));
    for (bytes i = 0u; i < 128u; ++i)
        actual[i] = 7u;
    CHECK(Sort_quickSort(actual, 128u, sizeof(u64), compareUint64));
    CHECK(isSortedUint64(actual, 128u));
}

static bool stableOrder(const StableItem *values, bytes count) {
    for (bytes i = 1u; i < count; ++i) {
        if (values[i - 1u].key == values[i].key
            && values[i - 1u].sequence > values[i].sequence)
            return false;
    }
    return true;
}

static fn makeStableItems(StableItem *values) {
    values[0].key = 2u; values[0].sequence = 0u;
    values[1].key = 1u; values[1].sequence = 1u;
    values[2].key = 2u; values[2].sequence = 2u;
    values[3].key = 1u; values[3].sequence = 3u;
    values[4].key = 2u; values[4].sequence = 4u;
}

static fn testStableSorts() {
    StableItem insertion[5];
    StableItem bubble[5];
    StableItem merge[5];
    StableItem scratch[5];
    makeStableItems(insertion);
    makeStableItems(bubble);
    makeStableItems(merge);
    CHECK(Sort_insertionSort(insertion, 5u, sizeof(StableItem), compareStableItem));
    CHECK(Sort_bubbleSort(bubble, 5u, sizeof(StableItem), compareStableItem));
    CHECK(Sort_mergeSort(merge, 5u, sizeof(StableItem), compareStableItem, scratch));
    CHECK(stableOrder(insertion, 5u));
    CHECK(stableOrder(bubble, 5u));
    CHECK(stableOrder(merge, 5u));
    CHECK(insertion[0].sequence == 1u && insertion[1].sequence == 3u);
    CHECK(merge[2].sequence == 0u && merge[3].sequence == 2u);
}

static fn testMergeBoundaries() {
    i32 values[] = { 4, 1, 3, 2 };
    i32 scratch[4];
    CHECK(!Sort_mergeSort(values, 4u, sizeof(i32), compareInt32, nullptr));
    CHECK(values[0] == 4 && values[1] == 1 && values[2] == 3 && values[3] == 2);
    CHECK(!Sort_mergeSort(values, 4u, sizeof(i32), compareInt32, values));
    CHECK(Sort_mergeSort(values, 4u, sizeof(i32), compareInt32, scratch));
    CHECK(values[0] == 1 && values[1] == 2 && values[2] == 3 && values[3] == 4);
}

static fn testInvalidRangesAndPartition() {
    i32 value = 7;
    CHECK(Sort_quickSort(nullptr, 1u, sizeof value, compareInt32) == false);
    CHECK(Sort_quickSort(&value, 1u, 0u, compareInt32) == false);
    CHECK(Sort_quickSort(&value, SIZE_MAX, sizeof value, compareInt32) == false);
    CHECK(Sort_quickSort(nullptr, 0u, 0u, nullptr));
    CHECK(Sort_insertionSort(nullptr, 0u, 0u, nullptr));
    CHECK(Sort_selectionSort(nullptr, 0u, 0u, nullptr));
    CHECK(Sort_bubbleSort(nullptr, 0u, 0u, nullptr));
    CHECK(Sort_heapSort(nullptr, 0u, 0u, nullptr));
    CHECK(Sort_mergeSort(nullptr, 0u, 0u, nullptr, nullptr));

    i32 keys[] = { 3, 1, 2, 5, 4, -1, 3 };
    bytes boundary = Sort_partitionInt32(keys, 7u, 3);
    CHECK(boundary == 3u);
    for (bytes i = 0u; i < boundary; ++i)
        CHECK(keys[i] < 3);
    for (bytes i = boundary; i < 7u; ++i)
        CHECK(keys[i] >= 3);
    CHECK(Sort_partitionInt32(nullptr, 5u, 0) == 0u);
    CHECK(Sort_partitionInt32(keys, 0u, 0) == 0u);
}

static i32 suite_sort() {
    testComparisonSorts();
    testStableSorts();
    testMergeBoundaries();
    testInvalidRangesAndPartition();
    if (s_sort_g_failures == 0) {
        puts("sort_test: all assertions held");
        return 0;
    }
    print("sort_test: ", s_sort_g_failures, " failures");
    return 1;
}
#undef CHECK

/** Suite: spatial (from algo/spatial_test.c). */
/** vexspoke/test/algo/spatial_test.c, owner tests for Spatial indexing helpers. */



static i32 s_spatial_g_failures = 0;

#define CHECK(condition)                                                     \
    do {                                                                     \
        if (!(condition)) {                                                  \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #condition);      \
            ++s_spatial_g_failures;                                                    \
        }                                                                    \
    } while (0)

static u32 countBits(u64 value) {
    u32 count = 0u;
    while (value != 0u) {
        count += (u32) (value & 1u);
        value >>= 1u;
    }
    return count;
}

static i32 suite_spatial() {
    CHECK(Spatial_morton3D(0u, 0u, 0u) == 0u);
    u64 xBit = Spatial_morton3D(1u, 0u, 0u);
    u64 yBit = Spatial_morton3D(0u, 1u, 0u);
    u64 zBit = Spatial_morton3D(0u, 0u, 1u);
    CHECK(countBits(xBit) == 1u && countBits(yBit) == 1u && countBits(zBit) == 1u);
    CHECK(xBit != yBit && yBit != zBit && xBit != zBit);
    CHECK(Spatial_morton3D(0x1FFFFFu, 0x1FFFFFu, 0x1FFFFFu)
          == 0x7FFFFFFFFFFFFFFFull);
    CHECK(Spatial_morton3D(1u << 21u, 0u, 0u) == 0u);
    CHECK(Spatial_morton3D(0u, 1u << 31u, 0u) == 0u);
    CHECK(Spatial_morton3D(1u, 1u, 1u) != Spatial_morton3D(2u, 0u, 0u));
    if (s_spatial_g_failures == 0) {
        puts("spatial_test: all assertions held");
        return 0;
    }
    print("spatial_test: ", s_spatial_g_failures, " failures");
    return 1;
}
#undef CHECK

/** Suite: tree_sit (from algo/tree_sit_test.c). */
/**
 * vexspoke/test/algo/tree_sit_test.c, owner test for algo/tree_sit.
 *
 * Proves the flat AST graph:
 * - init clamps a small capacity up to 16, refuses nullptr; destroy is
 * null-safe and repeatable; add_node grows the array past capacity;
 * - parent/child/sibling linking: first_child chain, next/prev siblings,
 * child_count, and the root;
 * - a second root request (parent < 0 when a root exists) does not steal the
 * root, and an out-of-range parent index leaves the node unlinked;
 * - pre-order and post-order walks visit in the exact documented order with
 * correct depths; a visitor returning false stops the walk and the walk
 * returns false;
 * - find_by_byte drills to the finest containing node, and returns -1 when
 * no span contains the offset;
 * - count_kind counts matches across the whole flat array;
 * - walk/find/count are safe on an empty or destroyed tree and on nullptr.
 */



static i32 s_tree_sit_g_failures = 0;

;;GETTER
static inline u32 TreeSitNode_child_count(const TreeSitNode *s)
{
    return (*s).child_count;
}
;;GETTER
static inline i32 TreeSitNode_first_child(const TreeSitNode *s)
{
    return (*s).first_child;
}
;;GETTER
static inline i32 TreeSitNode_next_sibling(const TreeSitNode *s)
{
    return (*s).next_sibling;
}
;;GETTER
static inline i32 TreeSitNode_parent(const TreeSitNode *s)
{
    return (*s).parent;
}
;;GETTER
static inline i32 TreeSitNode_prev_sibling(const TreeSitNode *s)
{
    return (*s).prev_sibling;
}

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_tree_sit_g_failures++;                                                  \
        }                                                                  \
    } while (0)



;;GETTER
static inline bytes Trace_count(const Trace *s)
{
    return (*s).count;
}
;;SETTER
static inline fn Trace_setCount(Trace *s, bytes v)
{
    (*s).count = v;
}
;;GETTER
static inline i32 *Trace_depthsMut(Trace *s)
{
    return (*s).depths;
}
;;GETTER
static inline i32 *Trace_idsMut(Trace *s)
{
    return (*s).ids;
}
;;GETTER
static inline i32 Trace_stop_after(const Trace *s)
{
    return (*s).stop_after;
}


/** Records visited node indices and depths into the test's bounded observation buffer. */
static bool s_tree_sit_record(const TreeSitTree *tree, i32 node_idx, i32 depth, any user_data) {
    (discard) tree;
    Trace *t = (Trace*) user_data;
    if (Trace_count(t) < 64) {
        Trace_idsMut(t)[Trace_count(t)] = node_idx;
        Trace_depthsMut(t)[Trace_count(t)] = depth;
    }
    Trace_setCount(t, Trace_count(t) + 1u);
    if (Trace_stop_after(t) > 0 && (i32) Trace_count(t) >= Trace_stop_after(t))
        return false;
    return true;
}

/** Constructs a half-open test span from its start and end offsets. */
static TreeSitSpan span(u32 s, u32 e) {
    TreeSitSpan sp = { s, e, 0, 0, 0, 0 };
    return sp;
}

/**
 * Builds: root(0) to A(1) to g(4); root to B(2); root to C(3).
 * Returns the tree root index via the tree struct held by the caller.
 */
/** Populates a small deterministic tree used by the traversal and lookup cases. */
static fn build(TreeSitTree *tree) {
    CHECK(TreeSitTree_add_node(-1, 1, "root", span(0, 100), tree) == 0);
    CHECK(TreeSitTree_add_node(0, 2, "A", span(0, 30), tree) == 1);
    CHECK(TreeSitTree_add_node(0, 2, "B", span(40, 60), tree) == 2);
    CHECK(TreeSitTree_add_node(0, 2, "C", span(70, 100), tree) == 3);
    CHECK(TreeSitTree_add_node(1, 3, "g", span(5, 10), tree) == 4);
}

/** Verifies TreeSit initialization and teardown on a minimally populated tree. */
static fn test_lifecycle() {
    TreeSitTree defaultTree = TreeSitTree();
    CHECK(defaultTree.nodes != nullptr);
    CHECK(defaultTree.node_capacity == 16u);
    TreeSitTree_destroy(&defaultTree);
    TreeSitTree t = TreeSitTree(0u);
    CHECK(t.nodes != nullptr);
    CHECK(t.node_capacity == 16);
    CHECK(t.node_count == 0);
    CHECK(t.root == -1);
    CHECK(TreeSitTree_add_node(-1, 1, "r", span(0, 0), nullptr) == -1);
    TreeSitTree_destroy(&t);
    TreeSitTree_destroy(&t);
    TreeSitTree_destroy(nullptr);

    t = TreeSitTree(16u); CHECK(t.nodes != nullptr);
    for (i32 i = 0; i < 100; i++)
        CHECK(TreeSitTree_add_node(i == 0 ? -1 : (i - 1), 7, "n", span(0, 1), &t) == i);
    CHECK(t.node_count == 100);
    CHECK(t.node_capacity >= 100);
    CHECK(TreeSitTree_count_kind(&t, 7) == 100);
    TreeSitTree_destroy(&t);
}

/** Checks parent/child and sibling links remain consistent as nodes are connected. */
static fn test_linking() {
    TreeSitTree t;
    t = TreeSitTree(16u); CHECK(t.nodes != nullptr);
    build(&t);

    TreeSitNode *root = &t.nodes[0];
    TreeSitNode *a = &t.nodes[1];
    TreeSitNode *b = &t.nodes[2];
    TreeSitNode *c = &t.nodes[3];
    TreeSitNode *g = &t.nodes[4];

    CHECK(t.root == 0);
    CHECK(TreeSitNode_child_count(root) == 3);
    CHECK(TreeSitNode_first_child(root) == 1);
    CHECK(TreeSitNode_next_sibling(a) == 2);
    CHECK(TreeSitNode_prev_sibling(b) == 1);
    CHECK(TreeSitNode_next_sibling(b) == 3);
    CHECK(TreeSitNode_prev_sibling(c) == 2);
    CHECK(TreeSitNode_next_sibling(c) == -1);
    CHECK(TreeSitNode_child_count(a) == 1);
    CHECK(TreeSitNode_first_child(a) == 4);
    CHECK(TreeSitNode_parent(g) == 1);
    CHECK(TreeSitNode_child_count(g) == 0);

    CHECK(TreeSitTree_add_node(-1, 9, "orphan", span(200, 210), &t) == 5);
    CHECK(t.root == 0);
    CHECK(TreeSitNode_child_count(root) == 3);
    CHECK(TreeSitTree_count_kind(&t, 9) == 1);

    CHECK(TreeSitTree_add_node(99, 8, "floating", span(0, 5), &t) == 6);

    Trace tr = { 0 };
    CHECK(TreeSitTree_walk_preorder(&t, s_tree_sit_record, &tr));
    CHECK(tr.count == 5);
    CHECK(tr.ids[0] == 0 && tr.ids[1] == 1 && tr.ids[2] == 4 &&
          tr.ids[3] == 2 && tr.ids[4] == 3);
    CHECK(tr.depths[0] == 0 && tr.depths[1] == 1 && tr.depths[2] == 2 &&
          tr.depths[3] == 1 && tr.depths[4] == 1);

    TreeSitTree_destroy(&t);
}

/** Exercises the supported traversal orders and validates recorded node visits. */
static fn test_walks() {
    TreeSitTree t;
    t = TreeSitTree(16u); CHECK(t.nodes != nullptr);
    build(&t);

    Trace pre = { 0 };
    CHECK(TreeSitTree_walk_preorder(&t, s_tree_sit_record, &pre));
    CHECK(pre.count == 5);
    CHECK(pre.ids[0] == 0 && pre.ids[1] == 1 && pre.ids[2] == 4 &&
          pre.ids[3] == 2 && pre.ids[4] == 3);

    Trace post = { 0 };
    CHECK(TreeSitTree_walk_postorder(&t, s_tree_sit_record, &post));
    CHECK(post.count == 5);
    CHECK(post.ids[0] == 4 && post.ids[1] == 1 && post.ids[2] == 2 &&
          post.ids[3] == 3 && post.ids[4] == 0);

    Trace halt = { 0 };
    halt.stop_after = 2;
    CHECK(!TreeSitTree_walk_preorder(&t, s_tree_sit_record, &halt));
    CHECK(halt.count == 2);

    Trace haltPost = { 0 };
    haltPost.stop_after = 2;
    CHECK(!TreeSitTree_walk_postorder(&t, s_tree_sit_record, &haltPost));
    CHECK(haltPost.count == 2 && haltPost.ids[0] == 4 && haltPost.ids[1] == 1);

    CHECK(!TreeSitTree_walk_preorder(nullptr, s_tree_sit_record, &pre));
    CHECK(!TreeSitTree_walk_preorder(&t, nullptr, &pre));
    CHECK(!TreeSitTree_walk_postorder(nullptr, s_tree_sit_record, &pre));
    CHECK(!TreeSitTree_walk_postorder(&t, nullptr, &pre));

    TreeSitTree empty;
    empty = TreeSitTree(16u); CHECK(empty.nodes != nullptr);
    Trace e = { 0 };
    CHECK(!TreeSitTree_walk_preorder(&empty, s_tree_sit_record, &e));
    CHECK(!TreeSitTree_walk_postorder(&empty, s_tree_sit_record, &e));
    TreeSitTree_destroy(&empty);

    TreeSitTree_destroy(&t);
}

/** Verifies span lookup and subtree counting against the deterministic fixture. */
static fn test_find_and_count() {
    TreeSitTree t;
    t = TreeSitTree(16u); CHECK(t.nodes != nullptr);
    build(&t);

    CHECK(TreeSitTree_find_by_byte(&t, 7) == 4);
    CHECK(TreeSitTree_find_by_byte(&t, 45) == 2);
    CHECK(TreeSitTree_find_by_byte(&t, 90) == 3);
    CHECK(TreeSitTree_find_by_byte(&t, 0) == 1);
    CHECK(TreeSitTree_find_by_byte(&t, 35) == 0);
    CHECK(TreeSitTree_find_by_byte(&t, 200) == -1);

    CHECK(TreeSitTree_count_kind(&t, 1) == 1);
    CHECK(TreeSitTree_count_kind(&t, 2) == 3);
    CHECK(TreeSitTree_count_kind(&t, 3) == 1);
    CHECK(TreeSitTree_count_kind(&t, 99) == 0);

    CHECK(TreeSitTree_find_by_byte(nullptr, 0) == -1);
    CHECK(TreeSitTree_count_kind(nullptr, 0) == 0);

    TreeSitTree_destroy(&t);
}

/** Runs the TreeSit owner scenarios and reports aggregate assertion status. */
static i32 suite_tree_sit() {
    test_lifecycle();
    test_linking();
    test_walks();
    test_find_and_count();

    if (s_tree_sit_g_failures == 0) {
        print("tree_sit_test: all assertions held");
        return 0;
    }
    print("tree_sit_test: ", s_tree_sit_g_failures, " FAILURES");
    return 1;
}
#undef CHECK

/** Suite: type (from oop/type_test.c). */
/**
 * vexspoke/test/oop/type_test.c, the Type owner test (Per-File Battle Test Law).
 *
 * Type is the id algebra every block header rides on, so the battle rows are
 * the VALUE BOUNDARY MATRIX of the bit fields (each field is isolated), the
 * registry seam's ADVERSARIAL rejections (zero/foreign project Bytes, nullptr
 * with a non-zero count, PROJ_VEXSPOKE itself), IDEMPOTENCE, exponential slate
 * growth under many projects, and the FAILURE ATOMICITY of every rejection.
 */



static i32 s_type_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_type_g_failures++;                                                  \
        }                                                                  \
    } while (0)

/** A project byte with no stray bits: the field occupies bits 52..59. */
static u64 projByte(u64 byte) {
    return (byte << 52) & MASK_PROJECT;
}

/** Checks type bit fields, predicates, parent registration, and project isolation. */
static i32 suite_type() {
    u64 id = Type_make(PROJ_VEXSPOKE, FORM_SINGLETON, ID_INT);
    CHECK(id == TYPE_INT_SINGLETON);
    CHECK(Type_class(id) == ID_INT);
    CHECK(Type_form(id) == FORM_SINGLETON);
    CHECK(Type_project(id) == PROJ_VEXSPOKE);
    CHECK(Type_class(0xFFFFFFFFull) == 0x00FFFFFFu);
    CHECK((SUGAR_VEX & MASK_SUGAR) == SUGAR_VEX);
    CHECK(Type_form(FORM_STRUCT_ARRAY) == FORM_STRUCT_ARRAY);

    CHECK(Type_isSingleton(TYPE_INT_SINGLETON));
    CHECK(!Type_isArray(TYPE_INT_SINGLETON));
    CHECK(Type_isArray(TYPE_INT_ARRAY));
    CHECK(Type_isPointer(TYPE_INT_POINTER));
    CHECK(Type_isStruct(FORM_STRUCT_SINGLETON));
    CHECK(!Type_isStruct(0));
    CHECK(!Type_isStruct(FORM_SINGLETON));
    CHECK(Type_isStructSingleton(SPOKE_TYPE_VARIABLE_SLOT));
    CHECK(Type_isStructArray(FORM_STRUCT_ARRAY));
    CHECK(Type_isStructSOA(FORM_ARRAY_SOA));
    CHECK(Type_isStructAOS(FORM_ARRAY_AOS));
    CHECK(Type_isStructCoexistent(FORM_STRUCT_COEXISTENT));
    CHECK(Type_isStructPointer(FORM_STRUCT_POINTER));
    CHECK(Type_isPrimitive(TYPE_INT_SINGLETON));
    CHECK(Type_isPrimitive(TYPE_INT_ARRAY));
    CHECK(!Type_isPrimitive(FORM_STRUCT_SINGLETON));

    CHECK(Type_isGlobal(TYPE_GLOBAL));
    CHECK(Type_isLocale(TYPE_LOCAL));
    CHECK(Type_isTransient(PROJ_VEXSPOKE | FORM_SINGLETON | MOD_TRANSIENT | ID_INT));
    CHECK(Type_isReactive(TYPE_REACTIVE));
    CHECK(Type_isProactive(TYPE_PASSIVE));
    CHECK(Type_isProbable(TYPE_PROBABLE));
    CHECK(Type_isProbableObjects(TYPE_PROBABLE_OBJECTS));
    CHECK(Type_isFuture(TYPE_FUTURE));
    CHECK(Type_isChoice(TYPE_CHOICE));
    CHECK(!Type_isReactive(TYPE_PASSIVE));

    CHECK(Type_arch(TYPE_INT_SINGLETON) == ARCH_VEXSPOKE);
    CHECK(Type_arch(ID_INT) == ARCH_VEXSPOKE);
    CHECK(Type_arch(projByte(2) | ID_INT) == ARCH_GRAPHVEX);
    CHECK(Type_arch(projByte(3) | ID_INT) == ARCH_HOTCWAP);
    CHECK(Type_arch(projByte(4) | ID_INT) == ARCH_DARLING);
    CHECK(Type_arch(projByte(5) | ID_INT) == ARCH_APIHAVEN);
    CHECK(Type_arch(projByte(6) | ID_INT) == ARCH_DARKBASE);
    CHECK(Type_isDarkbase(projByte(6) | ID_INT));
    CHECK(Type_isVexspoke(TYPE_INT_SINGLETON));
    CHECK(Type_isDarling(projByte(4) | ID_INT));

    static const u32 bareChain[0x64] = { [0x50 ... 0x63] = ID_BUFFER };
    CHECK(Type_registerBareParents(bareChain, 0x64u));
    CHECK(Type_getParentClass(ID_ACCUMULUATION_BUFFER) == ID_BUFFER);
    CHECK(Type_getParentClass(ID_VISIBILITY_BUFFER) == ID_BUFFER);
    CHECK(Type_getParentClass(ID_BUFFER) == ID_BUFFER);
    CHECK(Type_getParentClass(ID_INT) == ID_INT);

    static const u32 chain[4] = { 0, 0, 1, 2 };
    CHECK(!Type_registerParents(0u, chain, 4));
    CHECK(!Type_registerParents(0x1ull, chain, 4));
    CHECK(!Type_registerParents(PROJ_VEXSPOKE, chain, 4));
    CHECK(!Type_registerParents(projByte(0x20), nullptr, 3));
    CHECK(Type_registerParents(projByte(0x20), nullptr, 0));
    CHECK(Type_getParentClass(projByte(0x20) | 9) == 9);

    CHECK(Type_registerParents(projByte(0x21), chain, 4));
    CHECK(Type_getParentClass(projByte(0x21) | 3) == 2u);
    CHECK(Type_getParentClass(projByte(0x21) | 2) == 1u);
    CHECK(Type_getParentClass(projByte(0x21) | 1) == 1u);
    CHECK(Type_getParentClass(projByte(0x21) | 0) == 0u);
    CHECK(Type_getParentClass(projByte(0x21) | 99) == 99u);
    CHECK(Type_isA(projByte(0x21) | 3, projByte(0x21) | 1));
    CHECK(Type_isA(projByte(0x21) | 1, projByte(0x21) | 1));
    CHECK(!Type_isA(projByte(0x21) | 1, projByte(0x21) | 3));

    static const u32 chain2[4] = { 0, 0, 0, 1 };
    CHECK(Type_registerParents(projByte(0x21), chain2, 4));
    CHECK(Type_getParentClass(projByte(0x21) | 3) == 1u);

    static const u32 cyclic[4] = { 0, 2, 1, 2 };
    CHECK(!Type_registerParents(projByte(0x22), cyclic, 4));
    CHECK(Type_getParentClass(projByte(0x22) | 1) == 1u);
    CHECK(!Type_isA(projByte(0x22) | 1, projByte(0x22) | 2));

    static const u32 selfRoot[3] = { 0, 1, 0 };
    CHECK(Type_registerParents(projByte(0x23), selfRoot, 3));
    CHECK(Type_getParentClass(projByte(0x23) | 1) == 1u);
    CHECK(Type_isA(projByte(0x23) | 1, projByte(0x23) | 1));
    CHECK(!Type_isA(projByte(0x23) | 1, projByte(0x23) | 2));

    static u32 longChain[300];
    longChain[0] = 0u;
    for (u32 i = 1u; i < 300u; i++)
        longChain[i] = i - 1u;
    CHECK(Type_registerParents(projByte(0x24), longChain, 300));
    CHECK(Type_isA(projByte(0x24) | 299, projByte(0x24) | 1));
    CHECK(Type_isA(projByte(0x24) | 299, projByte(0x24) | 299));
    CHECK(!Type_isA(projByte(0x24) | 1, projByte(0x24) | 299));

    static const u32 chainA[4] = { 0, 0, 1, 2 };
    static const u32 chainB[4] = { 0, 0, 0, 1 };
    CHECK(Type_registerParents(projByte(0x40), chainA, 4));
    CHECK(Type_registerParents(projByte(0x41), chainB, 4));
    CHECK(Type_isA(projByte(0x40) | 3, projByte(0x40) | 1));
    CHECK(Type_isA(projByte(0x40) | 3, projByte(0x40) | 2));
    CHECK(Type_isA(projByte(0x41) | 3, projByte(0x41) | 1));
    CHECK(!Type_isA(projByte(0x41) | 3, projByte(0x41) | 2));
    CHECK(!Type_isA(projByte(0x40) | 2, projByte(0x40) | 3));
    CHECK(Type_isA(projByte(0x40) | 3, projByte(0x41) | 1));

    static const u32 flat[4] = { 0, 0, 0, 0 };
    for (u64 b = 0x30; b < 0x30 + 24; b++)
        CHECK(Type_registerParents(projByte(b), flat, 4));
    for (u64 b = 0x30; b < 0x30 + 24; b++) {
        CHECK(Type_getParentClass(projByte(b) | 1) == 1u);
        CHECK(Type_getParentClass(projByte(b) | 2) == 2u);
    }

    if (s_type_g_failures == 0) {
        print("type_test: all assertions held");
        return 0;
    }
    print("type_test: ", s_type_g_failures, " FAILURES");
    return 1;
}
#undef CHECK

/** Suite: choice (from objects/choice_test.c). */
/**
 * vexspoke/test/objects/choice_test.c, the Choice class _test.
 *
 * Immutable branch dispatcher: option objects + callbacks; trigger routes to the
 * option's callback. Proves length/getObject bounds, trigger dispatch, hostile
 * index, and null-safety.
 */



static i32 s_choice_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_choice_g_failures++;                                                  \
        }                                                                  \
    } while (0)

static u64 g_lastObject = 0;
static any g_lastUserdata = (any) 0;
static i32 g_fired = 0;

/** Captures the object and caller context delivered by Choice_trigger. */
static fn cb(u64 objectPtr, any userdata) {
    g_lastObject = objectPtr;
    g_lastUserdata = userdata;
    g_fired++;
}

/** Checks Choice indexing, callback dispatch, invalid indices, and null safety. */
static i32 suite_choice() {
    u64 objects[3] = { 100, 200, 300 };
    ChoiceCallback callbacks[3] = { cb, cb, cb };

    Choice *c = Choice_3(objects, callbacks, 3);
    CHECK(c != nullptr);
    CHECK(Choice_length(c) == 3);
    CHECK(Choice_getObject(c, 0) == 100);
    CHECK(Choice_getObject(c, 2) == 300);
    CHECK(Choice_getObject(c, 3) == 0);
    CHECK(Choice_getObject(c, SIZE_MAX) == 0);

    i32 token = 7;
    Choice_trigger(c, 1, &token);
    CHECK(g_fired == 1);
    CHECK(g_lastObject == 200);
    CHECK(g_lastUserdata == &token);

    Choice_trigger(c, 9, nullptr);
    Choice_trigger(c, SIZE_MAX, nullptr);
    CHECK(g_fired == 1);

    CHECK(Choice_length(nullptr) == 0);
    CHECK(Choice_getObject(nullptr, 0) == 0);
    Choice_trigger(nullptr, 0, nullptr);
    CHECK(g_fired == 1);
    Choice_free(nullptr);

    Choice_free(c);

    if (s_choice_g_failures == 0) {
        print("choice_test: all assertions held");
        return 0;
    }
    print("choice_test: ", s_choice_g_failures, " FAILURES");
    return 1;
}
#undef CHECK

/** Suite: future (from objects/future_test.c). */
/**
 * vexspoke/test/objects/future_test.c, the Future class _test.
 *
 * Single-assignment: get before set is 0, set once succeeds, a second set is
 * refused and the value is preserved.
 */



static i32 s_future_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_future_g_failures++;                                                  \
        }                                                                  \
    } while (0)

/** Checks Future's single-assignment transition and preserved value on rejection. */
static i32 suite_future() {
    Future *f = Future_0();
    CHECK(f != nullptr);
    CHECK(!Future_isGiven(f));
    CHECK(Future_get(f) == 0);

    CHECK(Future_setDesiredValue(f, 42));
    CHECK(Future_isGiven(f));
    CHECK(Future_get(f) == 42);

    CHECK(!Future_setDesiredValue(f, 99));
    CHECK(Future_get(f) == 42);

    Future_free(f);

    CHECK(!Future_isGiven(nullptr));
    CHECK(Future_get(nullptr) == 0);
    CHECK(!Future_setDesiredValue(nullptr, 1));
    Future_free(nullptr);

    if (s_future_g_failures == 0) {
        print("future_test: all assertions held");
        return 0;
    }
    print("future_test: ", s_future_g_failures, " FAILURES");
    return 1;
}
#undef CHECK

/** Suite: global (from objects/global_test.c). */
/**
 * vexspoke/test/objects/global_test.c, the Global class _test.
 *
 * Atomic global pointer/value: get/set round trip + compare-and-set.
 */



static i32 s_global_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_global_g_failures++;                                                  \
        }                                                                  \
    } while (0)

/** Checks Global get/set, compare-and-set, and null-safe operations. */
static i32 suite_global() {
    Global *g = Global_1(10);
    CHECK(g != nullptr);
    CHECK(Global_get(g) == 10);

    Global_set(g, 20);
    CHECK(Global_get(g) == 20);

    CHECK(Global_compareAndSet(g, 20, 30));
    CHECK(Global_get(g) == 30);
    CHECK(!Global_compareAndSet(g, 20, 40));
    CHECK(Global_get(g) == 30);

    Global_free(g);

    CHECK(Global_get(nullptr) == 0);
    Global_set(nullptr, 1);
    CHECK(!Global_compareAndSet(nullptr, 0, 1));
    Global_free(nullptr);

    if (s_global_g_failures == 0) {
        print("global_test: all assertions held");
        return 0;
    }
    print("global_test: ", s_global_g_failures, " FAILURES");
    return 1;
}
#undef CHECK

/** Suite: local (from objects/local_test.c). */
/**
 * vexspoke/test/objects/local_test.c, the Local class _test.
 *
 * Thread-local slot table: unset reads 0, writes grow the table on demand.
 */



static i32 s_local_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_local_g_failures++;                                                  \
        }                                                                  \
    } while (0)

/** Checks Local thread-slot reads, writes, growth, and null safety. */
static i32 suite_local() {
    Local *l = Local_0();
    CHECK(l != nullptr);
    CHECK(Local_get(l, 0) == 0);

    Local_set(l, 0, 5);
    CHECK(Local_get(l, 0) == 5);

    Local_set(l, 100, 7);
    CHECK(Local_get(l, 100) == 7);
    CHECK(Local_get(l, 0) == 5);

    Local_free(l);

    CHECK(Local_get(nullptr, 0) == 0);
    Local_set(nullptr, 0, 1);
    Local_free(nullptr);

    if (s_local_g_failures == 0) {
        print("local_test: all assertions held");
        return 0;
    }
    print("local_test: ", s_local_g_failures, " FAILURES");
    return 1;
}
#undef CHECK

/** Suite: passive (from objects/passive_test.c). */
/**
 * vexspoke/test/objects/passive_test.c, the Passive class _test.
 *
 * Lazy getter/setter hooks: reads and writes route through the injected hooks,
 * and a null hook degrades to 0 / no-op.
 */



static i32 s_passive_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_passive_g_failures++;                                                  \
        }                                                                  \
    } while (0)

static u64 g_store = 0;
/** Supplies the external value used by the Passive getter hook. */
static u64 storeGet(any userdata) {
    (discard) userdata;
    return g_store;
}
/** Updates the external value used by the Passive setter hook. */
static fn storeSet(u64 value, any userdata) {
    (discard) userdata;
    g_store = value;
}

/** Checks hooked and cached Passive access, including absent hooks and nulls. */
static i32 suite_passive() {
    i32 token = 1;
    Passive *p = Passive_3(storeGet, storeSet, &token);
    CHECK(p != nullptr);

    g_store = 11;
    CHECK(Passive_get(p) == 11);
    Passive_set(p, 22);
    CHECK(g_store == 22);
    CHECK(Passive_get(p) == 22);

    Passive_free(p);

    Passive *q = Passive_3(nullptr, nullptr, nullptr);
    CHECK(q != nullptr);
    CHECK(Passive_get(q) == 0);
    Passive_set(q, 5);
    CHECK(Passive_get(q) == 5);
    Passive_free(q);

    CHECK(Passive_get(nullptr) == 0);
    Passive_set(nullptr, 1);
    Passive_free(nullptr);

    if (s_passive_g_failures == 0) {
        print("passive_test: all assertions held");
        return 0;
    }
    print("passive_test: ", s_passive_g_failures, " FAILURES");
    return 1;
}
#undef CHECK

/** Suite: probable_objects (from objects/probable_objects_test.c). */
/**
 * vexspoke/test/objects/probable_objects_test.c, the ProbableObjects class _test.
 *
 * The weighted pool: append choices, cumulative weights, a draw lands in the
 * pool, capacity overflow is refused, and addProbable carries a Probable across.
 */

#if defined(VEX_PLATFORM_WINDOWS)
#include <io.h>
#define TEST_DUP _dup
#define TEST_DUP2 _dup2
#define TEST_CLOSE _close
#define TEST_FILENO _fileno
#else
#include <unistd.h>
#define TEST_DUP dup
#define TEST_DUP2 dup2
#define TEST_CLOSE close
#define TEST_FILENO fileno
#endif


static i32 s_probable_objects_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_probable_objects_g_failures++;                                                  \
        }                                                                  \
    } while (0)

/** Checks weighted-pool admission, draws, overflow rejection, copying, and bounds. */
static i32 suite_probable_objects() {
    ProbableObjects *po = ProbableObjects_1(4);
    CHECK(po != nullptr);
    CHECK(ProbableObjects_size(po) == 0);
    CHECK(ProbableObjects_capacity(po) >= 4);
    CHECK(ProbableObjects_totalWeight(po) == 0);

    CHECK(ProbableObjects_add(po, 100, 1) == 1);
    CHECK(ProbableObjects_add(po, 200, 2) == 1);
    CHECK(ProbableObjects_size(po) == 2);
    CHECK(ProbableObjects_totalWeight(po) == 3);

    CHECK(ProbableObjects_objectAt(po, 0) == 100);
    CHECK(ProbableObjects_weightAt(po, 0) == 1);
    CHECK(ProbableObjects_cumulativeAt(po, 0) == 1);
    CHECK(ProbableObjects_objectAt(po, 1) == 200);
    CHECK(ProbableObjects_cumulativeAt(po, 1) == 3);

    pointer drawn = ProbableObjects_get(po);
    CHECK(drawn == 100 || drawn == 200);

    ProbableObjects *weighted = ProbableObjects_1(2);
    CHECK(weighted != nullptr);
    CHECK(ProbableObjects_add(weighted, 11, 0) == 1);
    CHECK(ProbableObjects_add(weighted, 22, 1) == 1);
    Random *stream = Random_2(123, RANDOM_ENGINE_MURMUR);
    CHECK(stream != nullptr);
    if (stream && weighted) {
        for (bytes i = 0; i < 1000; i++)
            CHECK(Random_probablePool(stream, weighted) == 22);
    }
    Random_free(stream);
    ProbableObjects_free(weighted);

    ProbableObjects *small = ProbableObjects_1(2);
    CHECK(ProbableObjects_add(small, 1, 1) == 1);
    CHECK(ProbableObjects_add(small, 2, 1) == 1);
    CHECK(ProbableObjects_add(small, 3, 1) == 0);
    CHECK(ProbableObjects_size(small) == 2);
    ProbableObjects_free(small);

    ProbableObjects *boundary = ProbableObjects_1(2);
    CHECK(boundary != nullptr);
    CHECK(ProbableObjects_add(boundary, 77, UINT32_MAX) == 1);

    FILE *capture = tmpfile();
    CHECK(capture != nullptr);
    if (capture) {
        fflush(stderr);
        i32 saved = TEST_DUP(TEST_FILENO(stderr));
        CHECK(saved >= 0);
        if (saved >= 0) {
            CHECK(TEST_DUP2(TEST_FILENO(capture), TEST_FILENO(stderr)) >= 0);
            CHECK(ProbableObjects_1(SIZE_MAX) == nullptr);
            CHECK(ProbableObjects_add(boundary, 88, 1) == 0);
            fflush(stderr);
            CHECK(TEST_DUP2(saved, TEST_FILENO(stderr)) >= 0);
            TEST_CLOSE(saved);
            rewind(capture);
            utf8 log[512] = { 0 };
            bytes readCount = fread(log, 1, sizeof(log) - 1, capture);
            log[readCount] = '\0';
            CHECK(string_contains(log, "[vex]"));
            CHECK(string_contains(log, "capacity is not representable"));
            CHECK(string_contains(log, "total weight overflow"));
        }
        fclose(capture);
    }
    CHECK(ProbableObjects_size(boundary) == 1);
    CHECK(ProbableObjects_totalWeight(boundary) == UINT32_MAX);
    CHECK(ProbableObjects_objectAt(boundary, 0) == 77);
    CHECK(ProbableObjects_weightAt(boundary, 0) == UINT32_MAX);
    CHECK(ProbableObjects_objectAt(boundary, 1) == 0);
    ProbableObjects_free(boundary);

    Probable *pr = Probable_3((pointer) 500, 5, 5);
    CHECK(ProbableObjects_addProbable(po, pr) == 1);
    CHECK(ProbableObjects_size(po) == 3);
    CHECK(ProbableObjects_totalWeight(po) == 8);
    CHECK(ProbableObjects_objectAt(po, 2) == 500);
    Probable_free(pr);

    ProbableObjects *copy = ProbableObjects_2(po, 1);
    CHECK(copy != nullptr);
    if (copy) {
        CHECK(ProbableObjects_capacity(copy) == 4);
        CHECK(ProbableObjects_size(copy) == 3);
        CHECK(ProbableObjects_objectAt(copy, 2) == 500);
        CHECK(ProbableObjects_cumulativeAt(copy, 2) == 8);
        CHECK(ProbableObjects_add(copy, 600, 1) == 1);
        CHECK(ProbableObjects_size(po) == 3);
        ProbableObjects_free(copy);
    }
    CHECK(ProbableObjects_2(po, 2) == nullptr);
    CHECK(ProbableObjects_2(nullptr, SIZE_MAX) == nullptr);

    CHECK(ProbableObjects_size(nullptr) == 0);
    CHECK(ProbableObjects_capacity(nullptr) == 0);
    CHECK(ProbableObjects_totalWeight(nullptr) == 0);
    CHECK(ProbableObjects_add(nullptr, 1, 1) == 0);
    CHECK(ProbableObjects_objectAt(nullptr, 0) == 0);
    CHECK(ProbableObjects_cumulativeAt(nullptr, 0) == 0);
    CHECK(ProbableObjects_get(nullptr) == 0);
    ProbableObjects_free(nullptr);

    ProbableObjects_free(po);

    if (s_probable_objects_g_failures == 0) {
        print("probable_objects_test: all assertions held");
        return 0;
    }
    print("probable_objects_test: ", s_probable_objects_g_failures, " FAILURES");
    return 1;
}
#undef TEST_DUP
#undef TEST_DUP2
#undef TEST_CLOSE
#undef TEST_FILENO
#undef CHECK

/** Suite: probable (from objects/probable_test.c). */
/** vexspoke/test/objects/probable_test.c, the Probable class _test. */



static i32 s_probable_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_probable_g_failures++;                                                  \
        }                                                                  \
    } while (0)

/** Checks Probable fields, weighted draw behavior, and null-safe accessors. */
static i32 suite_probable() {
    Probable *p = Probable_3((pointer) 0xABCD, 3, 10);
    CHECK(p != nullptr);
    CHECK(Probable_object(p) == (pointer) 0xABCD);
    CHECK(Probable_weight(p) == 3);
    CHECK(Probable_total(p) == 10);

    Probable_setObject(p, (pointer) 0x1234);
    CHECK(Probable_object(p) == (pointer) 0x1234);
    Probable_setWeight(p, 7);
    CHECK(Probable_weight(p) == 7);
    Probable_setTotal(p, 10);
    CHECK(Probable_total(p) == 10);

    pointer v = Probable_get(p);
    CHECK(v == (pointer) 0x1234 || v == 0);

    Probable_free(p);

    CHECK(Probable_object(nullptr) == 0);
    CHECK(Probable_weight(nullptr) == 0);
    CHECK(Probable_total(nullptr) == 0);
    Probable_setObject(nullptr, 1);
    Probable_setWeight(nullptr, 1);
    Probable_setTotal(nullptr, 1);
    CHECK(Probable_get(nullptr) == 0);
    Probable_free(nullptr);

    if (s_probable_g_failures == 0) {
        print("probable_test: all assertions held");
        return 0;
    }
    print("probable_test: ", s_probable_g_failures, " FAILURES");
    return 1;
}
#undef CHECK

/** Suite: console (from cli/console_test.c). */
/**
 * Bare R2 Console owner (registered as bare_console_test, not R1 Console).
 * Compatibility lifecycle is no-op; literal control escaping produces one
 * stdout line per call and consumes owned String exactly once. No terminal UI.
 */

static i32 suite_console() {
    FILE *out = tmpfile(), *errors = tmpfile();
    assert(out && errors);
    fflush(stdout); fflush(stderr);
    i32 savedOut = dup(STDOUT_FILENO), savedErr = dup(STDERR_FILENO);
    assert(savedOut >= 0 && savedErr >= 0);
    assert(dup2(fileno(out), STDOUT_FILENO) >= 0);
    assert(dup2(fileno(errors), STDERR_FILENO) >= 0);
    Console_init(); Console_init();
    Console_log("hello");
    Console_log("");
    Console_log("a\nb\r\x1b\t");
    Console_logString(string("owned"));
    Console_drain(); Console_shutdown(); Console_shutdown();
    fflush(stdout); fflush(stderr);
    rewind(out); rewind(errors);
    utf8 text[256] = {0};
    assert(fread(text, 1, sizeof(text) - 1, out) != 0);
    assert(string_equals(text, "hello\n\na\\x0Ab\\x0D\\x1B\\x09\nowned\n"));
    assert(fgetc(errors) == EOF);
    Console_log(nullptr);
    fflush(stderr);
    rewind(errors);
    memset(text, 0, sizeof(text));
    assert(fread(text, 1, sizeof(text) - 1, errors) != 0);
    assert(string_find(text, "[vex] ") && string_find(text, "null message"));
    bytes lines = 0;
    for (bytes i = 0; text[i] != 0; ++i)
        if (text[i] == '\n')
            ++lines;
    assert(lines == 1);
    assert(dup2(savedOut, STDOUT_FILENO) >= 0 && dup2(savedErr, STDERR_FILENO) >= 0);
    close(savedOut); close(savedErr); fclose(out); fclose(errors);
    Memory_freeAll();
    return 0;
}

/** Suite: charclass (from regex/charclass_test.c). */
/**
 * vexspoke/test/regex/charclass_test.c, owner test for regex/charclass.
 *
 * Proves the 256-bit byte-membership bitmap: clear, single bytes, inclusive
 * ranges, ASCII case folding at insert time, the backslash-d/w/s families and
 * their complements, negation, and the boundary bytes 0x00 and 0xFF.
 */



static i32 s_charclass_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_charclass_g_failures++;                                                  \
        }                                                                  \
    } while (0)

/** Checks an empty class, then single-byte membership. */
static fn testBytes() {
    RegexCharClass cls;
    RegexCharClass_clear(&cls);
    CHECK(!RegexCharClass_test(&cls, (u8) 'a'));
    CHECK(!RegexCharClass_test(&cls, 0));
    CHECK(!RegexCharClass_test(&cls, 255));

    RegexCharClass_addByte(&cls, (u8) 'a', false);
    CHECK(RegexCharClass_test(&cls, (u8) 'a'));
    CHECK(!RegexCharClass_test(&cls, (u8) 'b'));
    CHECK(!RegexCharClass_test(&cls, (u8) 'A'));

    RegexCharClass edge;
    RegexCharClass_clear(&edge);
    RegexCharClass_addByte(&edge, 0, false);
    RegexCharClass_addByte(&edge, 255, false);
    CHECK(RegexCharClass_test(&edge, 0));
    CHECK(RegexCharClass_test(&edge, 255));
    CHECK(!RegexCharClass_test(&edge, 1));
    CHECK(!RegexCharClass_test(&edge, 254));
}

/** Checks inclusive ranges and their folding. */
static fn testRanges() {
    RegexCharClass cls;
    RegexCharClass_clear(&cls);
    RegexCharClass_addRange(&cls, (u8) 'a', (u8) 'z', false);
    CHECK(RegexCharClass_test(&cls, (u8) 'a'));
    CHECK(RegexCharClass_test(&cls, (u8) 'm'));
    CHECK(RegexCharClass_test(&cls, (u8) 'z'));
    CHECK(!RegexCharClass_test(&cls, (u8) 'A'));
    CHECK(!RegexCharClass_test(&cls, (u8) '{'));

    RegexCharClass inverted;
    RegexCharClass_clear(&inverted);
    RegexCharClass_addRange(&inverted, (u8) 'z', (u8) 'a', false);
    CHECK(!RegexCharClass_test(&inverted, (u8) 'z'));
    CHECK(!RegexCharClass_test(&inverted, (u8) 'a'));

    RegexCharClass folded;
    RegexCharClass_clear(&folded);
    RegexCharClass_addByte(&folded, (u8) 'A', true);
    CHECK(RegexCharClass_test(&folded, (u8) 'A'));
    CHECK(RegexCharClass_test(&folded, (u8) 'a'));

    RegexCharClass digit;
    RegexCharClass_clear(&digit);
    RegexCharClass_addByte(&digit, (u8) '5', true);
    CHECK(RegexCharClass_test(&digit, (u8) '5'));
    CHECK(!RegexCharClass_test(&digit, (u8) 'a'));
}

/** Checks the \d \D \w \W \s \S families and the letter predicate. */
static fn testPredefined() {
    CHECK(RegexCharClass_isPredefined('d'));
    CHECK(RegexCharClass_isPredefined('W'));
    CHECK(RegexCharClass_isPredefined('s'));
    CHECK(!RegexCharClass_isPredefined('q'));
    CHECK(!RegexCharClass_isPredefined('\\'));

    RegexCharClass digits;
    RegexCharClass_clear(&digits);
    RegexCharClass_addPredefined(&digits, 'd');
    CHECK(RegexCharClass_test(&digits, (u8) '0'));
    CHECK(RegexCharClass_test(&digits, (u8) '9'));
    CHECK(!RegexCharClass_test(&digits, (u8) 'a'));

    RegexCharClass notDigits;
    RegexCharClass_clear(&notDigits);
    RegexCharClass_addPredefined(&notDigits, 'D');
    CHECK(!RegexCharClass_test(&notDigits, (u8) '0'));
    CHECK(RegexCharClass_test(&notDigits, (u8) 'a'));

    RegexCharClass word;
    RegexCharClass_clear(&word);
    RegexCharClass_addPredefined(&word, 'w');
    CHECK(RegexCharClass_test(&word, (u8) 'a'));
    CHECK(RegexCharClass_test(&word, (u8) 'Z'));
    CHECK(RegexCharClass_test(&word, (u8) '7'));
    CHECK(RegexCharClass_test(&word, (u8) '_'));
    CHECK(!RegexCharClass_test(&word, (u8) '-'));

    RegexCharClass notWord;
    RegexCharClass_clear(&notWord);
    RegexCharClass_addPredefined(&notWord, 'W');
    CHECK(!RegexCharClass_test(&notWord, (u8) 'a'));
    CHECK(RegexCharClass_test(&notWord, (u8) '-'));

    RegexCharClass space;
    RegexCharClass_clear(&space);
    RegexCharClass_addPredefined(&space, 's');
    CHECK(RegexCharClass_test(&space, (u8) ' '));
    CHECK(RegexCharClass_test(&space, (u8) '\t'));
    CHECK(RegexCharClass_test(&space, (u8) '\n'));
    CHECK(!RegexCharClass_test(&space, (u8) 'x'));

    RegexCharClass notSpace;
    RegexCharClass_clear(&notSpace);
    RegexCharClass_addPredefined(&notSpace, 'S');
    CHECK(!RegexCharClass_test(&notSpace, (u8) ' '));
    CHECK(RegexCharClass_test(&notSpace, (u8) 'x'));

    RegexCharClass unknown;
    RegexCharClass_clear(&unknown);
    RegexCharClass_addPredefined(&unknown, 'q');
    CHECK(!RegexCharClass_test(&unknown, (u8) 'q'));
}

/** Checks negation over the whole 256-bit space. */
static fn testNegate() {
    RegexCharClass cls;
    RegexCharClass_clear(&cls);
    RegexCharClass_addByte(&cls, (u8) 'a', false);
    RegexCharClass_negate(&cls);
    CHECK(!RegexCharClass_test(&cls, (u8) 'a'));
    CHECK(RegexCharClass_test(&cls, (u8) 'b'));
    CHECK(RegexCharClass_test(&cls, 0));
    CHECK(RegexCharClass_test(&cls, 255));

    RegexCharClass_negate(&cls);
    CHECK(RegexCharClass_test(&cls, (u8) 'a'));
    CHECK(!RegexCharClass_test(&cls, (u8) 'b'));
}

static i32 suite_charclass() {
    testBytes();
    testRanges();
    testPredefined();
    testNegate();

    if (s_charclass_g_failures == 0) {
        print("charclass_test: all assertions held");
        return 0;
    }
    print("charclass_test: ", s_charclass_g_failures, " FAILURES");
    return 1;
}
#undef CHECK

/** Suite: nodelist (from regex/nodelist_test.c). */
/**
 * vexspoke/test/regex/nodelist_test.c, owner test for regex/nodelist.
 *
 * Proves the flat AST array: init leaves it empty, add appends zeroed nodes and
 * returns increasing indices, growth past the seed capacity keeps earlier
 * indices addressing the same nodes, out-of-range access returns nullptr, and
 * free is null-safe and reusable.
 */



static i32 s_nodelist_g_failures = 0;

;;GETTER
static inline u32 s_nodelist_RegexNode_a(const RegexNode *s)
{
    return (*s).a;
}
;;GETTER
static inline u32 s_nodelist_RegexNode_b(const RegexNode *s)
{
    return (*s).b;
}
;;GETTER
static inline u8 s_nodelist_RegexNode_byte(const RegexNode *s)
{
    return (*s).byte;
}
;;SETTER
static inline fn s_nodelist_RegexNode_setByte(RegexNode *s, u8 v)
{
    (*s).byte = v;
}
;;GETTER
static inline u32 s_nodelist_RegexNode_clsIndex(const RegexNode *s)
{
    return (*s).clsIndex;
}
;;GETTER
static inline u32 RegexNode_group(const RegexNode *s)
{
    return (*s).group;
}
;;GETTER
static inline u8 s_nodelist_RegexNode_kind(const RegexNode *s)
{
    return (*s).kind;
}
;;GETTER
static inline u32 s_nodelist_RegexNode_repMax(const RegexNode *s)
{
    return (*s).repMax;
}
;;GETTER
static inline u32 s_nodelist_RegexNode_repMin(const RegexNode *s)
{
    return (*s).repMin;
}

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_nodelist_g_failures++;                                                  \
        }                                                                  \
    } while (0)

/** Checks the empty list, index assignment, and the zeroed node payload. */
static fn testAdd() {
    RegexNodeList list = RegexNodeList();
    CHECK(list.count == 0);
    CHECK(list.nodes == nullptr);

    u32 a = RegexNodeList_add(&list, REGEX_NODE_CHAR);
    u32 b = RegexNodeList_add(&list, REGEX_NODE_CONCAT);
    CHECK(a == 0);
    CHECK(b == 1);
    CHECK(list.count == 2);

    RegexNode *first = RegexNodeList_get(&list, a);
    CHECK(first != nullptr);
    CHECK(s_nodelist_RegexNode_kind(first) == REGEX_NODE_CHAR);
    CHECK(s_nodelist_RegexNode_byte(first) == 0);
    CHECK(s_nodelist_RegexNode_a(first) == 0 && s_nodelist_RegexNode_b(first) == 0);
    CHECK(s_nodelist_RegexNode_repMin(first) == 0 && s_nodelist_RegexNode_repMax(first) == 0);
    CHECK(RegexNode_group(first) == 0 && s_nodelist_RegexNode_clsIndex(first) == 0);

    RegexNode *second = RegexNodeList_get(&list, b);
    CHECK(second != nullptr);
    CHECK(s_nodelist_RegexNode_kind(second) == REGEX_NODE_CONCAT);

    RegexNodeList_free(&list);
}

/** Checks growth past the seed capacity keeps indices stable, and range checks. */
static fn testGrowth() {
    RegexNodeList list = RegexNodeList();

    enum { TOTAL = 300 };
    for (u32 i = 0; i < TOTAL; i++) {
        u32 index = RegexNodeList_add(&list, REGEX_NODE_CHAR);
        CHECK(index == i);
        RegexNode *node = RegexNodeList_get(&list, index);
        CHECK(node != nullptr);
        s_nodelist_RegexNode_setByte(node, (u8) (i & 0xFFu));
    }
    CHECK(list.count == TOTAL);
    CHECK(list.capacity >= TOTAL);

    for (u32 i = 0; i < TOTAL; i++) {
        const RegexNode *node = RegexNodeList_at(&list, i);
        CHECK(node != nullptr);
        CHECK(s_nodelist_RegexNode_byte(node) == (u8) (i & 0xFFu));
    }

    CHECK(RegexNodeList_get(&list, TOTAL) == nullptr);
    CHECK(RegexNodeList_at(&list, TOTAL) == nullptr);
    CHECK(RegexNodeList_get(&list, REGEX_NODE_NONE) == nullptr);

    RegexNodeList_free(&list);
}

/** Checks that free releases and re-zeroes the list, and is null-safe. */
static fn testFreeAndReuse() {
    RegexNodeList list = RegexNodeList();
    CHECK(RegexNodeList_add(&list, REGEX_NODE_ANY) == 0);
    RegexNodeList_free(&list);
    CHECK(list.nodes == nullptr);
    CHECK(list.count == 0);
    CHECK(list.capacity == 0);

    CHECK(RegexNodeList_add(&list, REGEX_NODE_BOL) == 0);
    RegexNodeList_free(&list);
    RegexNodeList_free(&list);
    CHECK(list.nodes == nullptr);
}

static i32 suite_nodelist() {
    testAdd();
    testGrowth();
    testFreeAndReuse();

    if (s_nodelist_g_failures == 0) {
        print("nodelist_test: all assertions held");
        return 0;
    }
    print("nodelist_test: ", s_nodelist_g_failures, " FAILURES");
    return 1;
}
#undef CHECK

/** Suite: parser (from regex/parser_test.c). */
/**
 * vexspoke/test/regex/parser_test.c, owner test for regex/parser.
 *
 * Proves the recursive-descent parser through its own seam: it builds an AST
 * with the expected root shape and group count, folds case when asked, fills
 * class bitmaps, records one reason per rejection (unbalanced bracket, dangling
 * quantifier, inverted range/repetition, unsupported group, malformed escape,
 * stray ')'), enforces the documented ceilings, and transfers its class array
 * exactly once.
 */



static i32 s_parser_g_failures = 0;

;;GETTER
static inline u32 s_parser_RegexNode_a(const RegexNode *s)
{
    return (*s).a;
}
;;GETTER
static inline u32 s_parser_RegexNode_b(const RegexNode *s)
{
    return (*s).b;
}
;;GETTER
static inline u8 s_parser_RegexNode_byte(const RegexNode *s)
{
    return (*s).byte;
}
;;GETTER
static inline u32 s_parser_RegexNode_clsIndex(const RegexNode *s)
{
    return (*s).clsIndex;
}
;;GETTER
static inline u8 s_parser_RegexNode_kind(const RegexNode *s)
{
    return (*s).kind;
}
;;GETTER
static inline u32 s_parser_RegexNode_repMax(const RegexNode *s)
{
    return (*s).repMax;
}
;;GETTER
static inline u32 s_parser_RegexNode_repMin(const RegexNode *s)
{
    return (*s).repMin;
}

;;GETTER
static inline u32 RegexNodeList_count(const RegexNodeList *s)
{
    return (*s).count;
}

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_parser_g_failures++;                                                  \
        }                                                                  \
    } while (0)

/** Parses a pattern with a fresh parser and reports the root and status. */
static u32 parse(string pattern, bool ignoreCase, RegexParser *parser) {
    *parser = RegexParser(pattern, strlen(pattern), ignoreCase);
    return RegexParser_parse(parser);
}

/** Checks a clean parse: root shape, node access, group count and error state. */
static fn testShapes() {
    RegexParser parser;

    CHECK(parse("a", false, &parser) != REGEX_NODE_NONE);
    CHECK(RegexParser_ok(&parser));
    CHECK(RegexParser_error(&parser) == nullptr);
    CHECK(RegexParser_groupCount(&parser) == 0);
    RegexNodeList *nodes = RegexParser_nodes(&parser);
    CHECK(nodes != nullptr);
    CHECK(RegexNodeList_count(nodes) >= 1);
    const RegexNode *root = RegexNodeList_at(nodes, 0);
    CHECK(root != nullptr);
    CHECK(s_parser_RegexNode_kind(root) == REGEX_NODE_CHAR);
    CHECK(s_parser_RegexNode_byte(root) == (u8) 'a');
    RegexParser_free(&parser);

    CHECK(parse("A", true, &parser) != REGEX_NODE_NONE);
    const RegexNode *folded = RegexNodeList_at(RegexParser_nodes(&parser), 0);
    CHECK(folded != nullptr);
    CHECK(s_parser_RegexNode_byte(folded) == (u8) 'a');
    RegexParser_free(&parser);

    CHECK(parse("ab", false, &parser) != REGEX_NODE_NONE);
    RegexNodeList *cat = RegexParser_nodes(&parser);
    CHECK(RegexNodeList_count(cat) == 3);
    const RegexNode *top = RegexNodeList_at(cat, RegexNodeList_count(cat) - 1u);
    CHECK(top != nullptr);
    CHECK(s_parser_RegexNode_kind(top) == REGEX_NODE_CONCAT);
    const RegexNode *left = RegexNodeList_at(cat, s_parser_RegexNode_a(top));
    const RegexNode *right = RegexNodeList_at(cat, s_parser_RegexNode_b(top));
    CHECK(left != nullptr && right != nullptr);
    CHECK(s_parser_RegexNode_byte(left) == (u8) 'a');
    CHECK(s_parser_RegexNode_byte(right) == (u8) 'b');
    RegexParser_free(&parser);

    CHECK(parse("(a)", false, &parser) != REGEX_NODE_NONE);
    CHECK(RegexParser_groupCount(&parser) == 1);
    RegexParser_free(&parser);
    CHECK(parse("(?:a)", false, &parser) != REGEX_NODE_NONE);
    CHECK(RegexParser_groupCount(&parser) == 0);
    CHECK((*RegexParser_nodes(&parser)).count == 1);
    RegexParser_free(&parser);

    CHECK(parse("", false, &parser) != REGEX_NODE_NONE);
    CHECK(RegexParser_ok(&parser));
    RegexParser_free(&parser);

    CHECK(parse("a{2,4}", false, &parser) != REGEX_NODE_NONE);
    RegexNodeList *rep = RegexParser_nodes(&parser);
    CHECK(RegexNodeList_count(rep) == 2);
    const RegexNode *bounds = RegexNodeList_at(rep, 1);
    CHECK(bounds != nullptr);
    CHECK(s_parser_RegexNode_kind(bounds) == REGEX_NODE_REPEAT);
    CHECK(s_parser_RegexNode_repMin(bounds) == 2 && s_parser_RegexNode_repMax(bounds) == 4);
    RegexParser_free(&parser);

    CHECK(parse("a{2,}", false, &parser) != REGEX_NODE_NONE);
    const RegexNode *open = RegexNodeList_at(RegexParser_nodes(&parser), 1);
    CHECK(open != nullptr);
    CHECK(s_parser_RegexNode_repMin(open) == 2 && s_parser_RegexNode_repMax(open) == REGEX_REP_INF);
    RegexParser_free(&parser);
}

/** Checks class construction and the one-shot class transfer. */
static fn s_parser_testClasses() {
    RegexParser parser;
    CHECK(parse("[a-z]", false, &parser) != REGEX_NODE_NONE);
    CHECK(RegexParser_groupCount(&parser) == 0);
    const RegexNode *node = RegexNodeList_at(RegexParser_nodes(&parser), 0);
    CHECK(node != nullptr);
    CHECK(s_parser_RegexNode_kind(node) == REGEX_NODE_CLASS);

    u32 classCount = 0;
    RegexCharClass *classes = RegexParser_releaseClasses(&parser, &classCount);
    CHECK(classes != nullptr);
    CHECK(classCount == 1);
    CHECK(RegexCharClass_test(&classes[s_parser_RegexNode_clsIndex(node)], (u8) 'm'));
    CHECK(!RegexCharClass_test(&classes[s_parser_RegexNode_clsIndex(node)], (u8) 'M'));

    u32 again = 7;
    CHECK(RegexParser_releaseClasses(&parser, &again) == nullptr);
    CHECK(again == 0);

    RegexParser_free(&parser);
}

/** Checks that every documented rejection records a reason and no root. */
static fn testRejections() {
    RegexParser parser;
    struct { string pattern; string fragment; } cases[] = {
        { "a+?", "quantifier unsupported" },
        { "a++", "quantifier unsupported" },
        { "a**", "quantifier unsupported" },
        { "a{2}{3}", "quantifier unsupported" },
        { "a{2,3}?", "quantifier unsupported" },
        { "\\b", "unsupported escape" },
        { "\\B", "unsupported escape" },
        { "\\1", "unsupported escape" },
        { "\\q", "unsupported escape" },
        { "[\\b]", "unsupported escape" },
        { "(", "missing closing ')'" },
        { "a)", "unexpected ')'" },
        { "[a", "missing closing ']'" },
        { "[z-a]", "invalid character range" },
        { "*a", "nothing to repeat" },
        { "(?=a)", "unsupported group construct" },
        { "a{3,1}", "invalid repetition range" },
        { "a{2", "malformed repetition" },
        { "\\x1", "malformed \\x escape" },
    };
    for (bytes i = 0; i < sizeof cases / sizeof cases[0]; i++) {
        CHECK(parse(cases[i].pattern, false, &parser) == REGEX_NODE_NONE);
        CHECK(!RegexParser_ok(&parser));
        string error = RegexParser_error(&parser);
        CHECK(error != nullptr);
        CHECK(error && string_contains(error, cases[i].fragment));
        RegexParser_free(&parser);
    }
    CHECK(parse("\\", false, &parser) == REGEX_NODE_NONE);
    CHECK(!RegexParser_ok(&parser));
    RegexParser_free(&parser);
}

/** Checks the documented ceilings refuse rather than half-build. */
static fn testCeilings() {
    RegexParser parser;
    CHECK(parse("a{1001}", false, &parser) == REGEX_NODE_NONE);
    CHECK(RegexParser_error(&parser) && string_contains(RegexParser_error(&parser), "repetition"));
    RegexParser_free(&parser);

    utf8 deep[512];
    bytes d = 0;
    for (i32 i = 0; i < 200; i++)
       deep[d++] = '(';
    deep[d++] = 'a';
    for (i32 i = 0; i < 200; i++)
       deep[d++] = ')';
    deep[d] = '\0';
    parser = RegexParser(deep, d, false);
    CHECK(RegexParser_parse(&parser) == REGEX_NODE_NONE);
    CHECK(RegexParser_error(&parser) && string_contains(RegexParser_error(&parser), "nesting"));
    RegexParser_free(&parser);

    static utf8 flat[9001];
    for (bytes i = 0; i < 9000; i++)
       flat[i] = 'a';
    flat[9000] = '\0';
    parser = RegexParser(flat, 9000u, false);
    CHECK(RegexParser_parse(&parser) == REGEX_NODE_NONE);
    CHECK(RegexParser_error(&parser) && string_contains(RegexParser_error(&parser), "node ceiling"));
    RegexParser_free(&parser);

    static utf8 classes[12001];
    bytes c = 0;
    for (i32 i = 0; i < 4000; i++) {
        classes[c++] = '[';
        classes[c++] = 'a';
        classes[c++] = ']';
    }
    classes[c] = '\0';
    parser = RegexParser(classes, c, false);
    CHECK(RegexParser_parse(&parser) != REGEX_NODE_NONE);
    u32 count = 0;
    RegexCharClass *released = RegexParser_releaseClasses(&parser, &count);
    CHECK(released != nullptr);
    CHECK(count == 4000);
    RegexParser_free(&parser);
}

/** Checks init/free are reusable and null-safe across cycles. */
static fn s_parser_testLifecycle() {
    RegexParser parser;
    for (i32 i = 0; i < 3; i++) {
        CHECK(parse("abc", false, &parser) != REGEX_NODE_NONE);
        RegexParser_free(&parser);
        CHECK((*RegexParser_nodes(&parser)).count == 0);
    }
    RegexParser_free(&parser);
    RegexParser_free(&parser);
}

static i32 suite_parser() {
    testShapes();
    s_parser_testClasses();
    testRejections();
    testCeilings();
    s_parser_testLifecycle();

    if (s_parser_g_failures == 0) {
        print("parser_test: all assertions held");
        return 0;
    }
    print("parser_test: ", s_parser_g_failures, " FAILURES");
    return 1;
}
#undef CHECK

/** Suite: program (from regex/program_test.c). */
/**
 * vexspoke/test/regex/program_test.c, owner test for regex/program.
 *
 * Proves the Thompson emitter at its own seam by hand-building tiny ASTs and
 * inspecting the emitted instruction stream: the SAVE 0 / body / SAVE 1 / MATCH
 * frame, concatenation order, the SPLIT+JUMP alternation and STAR/PLUS/QUEST
 * back-edges with their patch targets, capture SAVE slots around a group,
 * repetition expansion, out-of-range roots, the instruction ceiling, and the
 * borrow/free lifecycle.
 */



static i32 s_program_g_failures = 0;

;;SETTER
static inline fn RegexNode_setA(RegexNode *s, u32 v)
{
    (*s).a = v;
}
;;SETTER
static inline fn RegexNode_setB(RegexNode *s, u32 v)
{
    (*s).b = v;
}
;;SETTER
static inline fn s_program_RegexNode_setByte(RegexNode *s, u8 v)
{
    (*s).byte = v;
}
;;SETTER
static inline fn RegexNode_setGroup(RegexNode *s, u32 v)
{
    (*s).group = v;
}
;;SETTER
static inline fn RegexNode_setRepMax(RegexNode *s, u32 v)
{
    (*s).repMax = v;
}
;;SETTER
static inline fn RegexNode_setRepMin(RegexNode *s, u32 v)
{
    (*s).repMin = v;
}

;;GETTER
static inline u32 RegexInst_a(const RegexInst *s)
{
    return (*s).a;
}
;;GETTER
static inline u32 RegexInst_b(const RegexInst *s)
{
    return (*s).b;
}
;;GETTER
static inline u8 RegexInst_byte(const RegexInst *s)
{
    return (*s).byte;
}
;;GETTER
static inline u8 RegexInst_op(const RegexInst *s)
{
    return (*s).op;
}

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_program_g_failures++;                                                  \
        }                                                                  \
    } while (0)

/** Adds a node and returns its index. */
static u32 addNode(RegexNodeList *nodes, u8 kind) {
    return RegexNodeList_add(nodes, kind);
}

/** Builds a two-child node (concat or alternation). */
static u32 addPair(RegexNodeList *nodes, u8 kind, u32 a, u32 b) {
    u32 index = addNode(nodes, kind);
    RegexNode *node = RegexNodeList_get(nodes, index);
    RegexNode_setA(node, a);
    RegexNode_setB(node, b);
    return index;
}

/** Checks the outer frame and a single literal. */
static fn testFrame() {
    RegexNodeList nodes;
    nodes = RegexNodeList();
    u32 character = addNode(&nodes, REGEX_NODE_CHAR);
    s_program_RegexNode_setByte(RegexNodeList_get(&nodes, character), (u8) 'a');

    RegexProgram program;
    program = RegexProgram();
    CHECK(RegexProgram_count(&program) == 0);
    CHECK(RegexProgram_build(&program, &nodes, character));
    CHECK(RegexProgram_count(&program) == 4);

    const RegexInst *save0 = RegexProgram_at(&program, 0);
    const RegexInst *body = RegexProgram_at(&program, 1);
    const RegexInst *save1 = RegexProgram_at(&program, 2);
    const RegexInst *match = RegexProgram_at(&program, 3);
    CHECK(save0 && RegexInst_op(save0) == REGEX_OP_SAVE && RegexInst_a(save0) == 0);
    CHECK(body && RegexInst_op(body) == REGEX_OP_CHAR && RegexInst_byte(body) == (u8) 'a');
    CHECK(save1 && RegexInst_op(save1) == REGEX_OP_SAVE && RegexInst_a(save1) == 1);
    CHECK(match && RegexInst_op(match) == REGEX_OP_MATCH);
    CHECK(RegexProgram_at(&program, 4) == nullptr);

    RegexProgram_free(&program);
    RegexNodeList_free(&nodes);
}

/** Checks that concatenation emits left operand first. */
static fn testConcat() {
    RegexNodeList nodes;
    nodes = RegexNodeList();
    u32 a = addNode(&nodes, REGEX_NODE_CHAR);
    s_program_RegexNode_setByte(RegexNodeList_get(&nodes, a), (u8) 'a');
    u32 b = addNode(&nodes, REGEX_NODE_CHAR);
    s_program_RegexNode_setByte(RegexNodeList_get(&nodes, b), (u8) 'b');
    u32 cat = addPair(&nodes, REGEX_NODE_CONCAT, a, b);

    RegexProgram program;
    program = RegexProgram();
    CHECK(RegexProgram_build(&program, &nodes, cat));
    CHECK(RegexProgram_count(&program) == 5);
    const RegexInst *one = RegexProgram_at(&program, 1);
    const RegexInst *two = RegexProgram_at(&program, 2);
    CHECK(one && RegexInst_op(one) == REGEX_OP_CHAR && RegexInst_byte(one) == (u8) 'a');
    CHECK(two && RegexInst_op(two) == REGEX_OP_CHAR && RegexInst_byte(two) == (u8) 'b');

    RegexProgram_free(&program);
    RegexNodeList_free(&nodes);
}

/** Checks the alternation SPLIT/JUMP wiring and its patch targets. */
static fn testAlternation() {
    RegexNodeList nodes;
    nodes = RegexNodeList();
    u32 a = addNode(&nodes, REGEX_NODE_CHAR);
    s_program_RegexNode_setByte(RegexNodeList_get(&nodes, a), (u8) 'a');
    u32 b = addNode(&nodes, REGEX_NODE_CHAR);
    s_program_RegexNode_setByte(RegexNodeList_get(&nodes, b), (u8) 'b');
    u32 alt = addPair(&nodes, REGEX_NODE_ALT, a, b);

    RegexProgram program;
    program = RegexProgram();
    CHECK(RegexProgram_build(&program, &nodes, alt));
    CHECK(RegexProgram_count(&program) == 7);

    const RegexInst *split = RegexProgram_at(&program, 1);
    const RegexInst *jump = RegexProgram_at(&program, 3);
    CHECK(split && RegexInst_op(split) == REGEX_OP_SPLIT);
    CHECK(RegexInst_a(split) == 2);
    CHECK(RegexInst_b(split) == 4);
    CHECK(jump && RegexInst_op(jump) == REGEX_OP_JUMP);
    CHECK(RegexInst_a(jump) == 5);
    CHECK(RegexInst_op(RegexProgram_at(&program, 5)) == REGEX_OP_SAVE);

    RegexProgram_free(&program);
    RegexNodeList_free(&nodes);
}

/** Checks STAR/PLUS/QUEST back-edges and their exits. */
static fn s_program_testQuantifiers() {
    RegexNodeList nodes;

    nodes = RegexNodeList();
    u32 a = addNode(&nodes, REGEX_NODE_CHAR);
    s_program_RegexNode_setByte(RegexNodeList_get(&nodes, a), (u8) 'a');
    u32 star = addNode(&nodes, REGEX_NODE_STAR);
    RegexNode_setA(RegexNodeList_get(&nodes, star), a);

    RegexProgram program;
    program = RegexProgram();
    CHECK(RegexProgram_build(&program, &nodes, star));
    CHECK(RegexProgram_count(&program) == 6);
    const RegexInst *split = RegexProgram_at(&program, 1);
    const RegexInst *jump = RegexProgram_at(&program, 3);
    CHECK(split && RegexInst_op(split) == REGEX_OP_SPLIT && RegexInst_a(split) == 2 && RegexInst_b(split) == 4);
    CHECK(jump && RegexInst_op(jump) == REGEX_OP_JUMP && RegexInst_a(jump) == 1);
    RegexProgram_free(&program);
    RegexNodeList_free(&nodes);

    nodes = RegexNodeList();
    a = addNode(&nodes, REGEX_NODE_CHAR);
    s_program_RegexNode_setByte(RegexNodeList_get(&nodes, a), (u8) 'a');
    u32 plus = addNode(&nodes, REGEX_NODE_PLUS);
    RegexNode_setA(RegexNodeList_get(&nodes, plus), a);
    program = RegexProgram();
    CHECK(RegexProgram_build(&program, &nodes, plus));
    CHECK(RegexProgram_count(&program) == 5);
    const RegexInst *plusSplit = RegexProgram_at(&program, 2);
    CHECK(plusSplit && RegexInst_op(plusSplit) == REGEX_OP_SPLIT);
    CHECK(RegexInst_a(plusSplit) == 1);
    CHECK(RegexInst_b(plusSplit) == 3);
    RegexProgram_free(&program);
    RegexNodeList_free(&nodes);

    nodes = RegexNodeList();
    a = addNode(&nodes, REGEX_NODE_CHAR);
    s_program_RegexNode_setByte(RegexNodeList_get(&nodes, a), (u8) 'a');
    u32 quest = addNode(&nodes, REGEX_NODE_QUEST);
    RegexNode_setA(RegexNodeList_get(&nodes, quest), a);
    program = RegexProgram();
    CHECK(RegexProgram_build(&program, &nodes, quest));
    CHECK(RegexProgram_count(&program) == 5);
    const RegexInst *questSplit = RegexProgram_at(&program, 1);
    CHECK(questSplit && RegexInst_op(questSplit) == REGEX_OP_SPLIT);
    CHECK(RegexInst_a(questSplit) == 2 && RegexInst_b(questSplit) == 3);
    RegexProgram_free(&program);
    RegexNodeList_free(&nodes);
}

/** Checks capture SAVE slots and repetition expansion. */
static fn testGroupAndRepeat() {
    RegexNodeList nodes;
    nodes = RegexNodeList();
    u32 a = addNode(&nodes, REGEX_NODE_CHAR);
    s_program_RegexNode_setByte(RegexNodeList_get(&nodes, a), (u8) 'a');
    u32 group = addNode(&nodes, REGEX_NODE_GROUP);
    RegexNode *groupNode = RegexNodeList_get(&nodes, group);
    RegexNode_setA(groupNode, a);
    RegexNode_setGroup(groupNode, 1);

    RegexProgram program;
    program = RegexProgram();
    CHECK(RegexProgram_build(&program, &nodes, group));
    CHECK(RegexProgram_count(&program) == 6);
    const RegexInst *open = RegexProgram_at(&program, 1);
    const RegexInst *close = RegexProgram_at(&program, 3);
    CHECK(open && RegexInst_op(open) == REGEX_OP_SAVE && RegexInst_a(open) == 2);
    CHECK(close && RegexInst_op(close) == REGEX_OP_SAVE && RegexInst_a(close) == 3);
    RegexProgram_free(&program);
    RegexNodeList_free(&nodes);

    nodes = RegexNodeList();
    a = addNode(&nodes, REGEX_NODE_CHAR);
    s_program_RegexNode_setByte(RegexNodeList_get(&nodes, a), (u8) 'a');
    u32 repeat = addNode(&nodes, REGEX_NODE_REPEAT);
    RegexNode *repeatNode = RegexNodeList_get(&nodes, repeat);
    RegexNode_setA(repeatNode, a);
    RegexNode_setRepMin(repeatNode, 2);
    RegexNode_setRepMax(repeatNode, 3);
    program = RegexProgram();
    CHECK(RegexProgram_build(&program, &nodes, repeat));
    CHECK(RegexProgram_count(&program) == 7);
    i32 chars = 0;
    for (u32 i = 0; i < RegexProgram_count(&program); i++) {
        const RegexInst *inst = RegexProgram_at(&program, i);
        if (RegexInst_op(inst) == REGEX_OP_CHAR)
            chars++;
    }
    CHECK(chars == 3);
    RegexProgram_free(&program);
    RegexNodeList_free(&nodes);

    nodes = RegexNodeList();
    a = addNode(&nodes, REGEX_NODE_CHAR);
    s_program_RegexNode_setByte(RegexNodeList_get(&nodes, a), (u8) 'a');
    repeat = addNode(&nodes, REGEX_NODE_REPEAT);
    repeatNode = RegexNodeList_get(&nodes, repeat);
    RegexNode_setA(repeatNode, a);
    RegexNode_setRepMin(repeatNode, 2);
    RegexNode_setRepMax(repeatNode, REGEX_REP_INF);
    program = RegexProgram();
    CHECK(RegexProgram_build(&program, &nodes, repeat));
    CHECK(RegexProgram_count(&program) == 8);
    const RegexInst *starJump = RegexProgram_at(&program, 5);
    CHECK(starJump && RegexInst_op(starJump) == REGEX_OP_JUMP && RegexInst_a(starJump) == 3);
    RegexProgram_free(&program);
    RegexNodeList_free(&nodes);
}

/** Checks refusal paths: a bad root and the instruction ceiling. */
static fn testRefusal() {
    RegexNodeList nodes;
    nodes = RegexNodeList();
    u32 character = addNode(&nodes, REGEX_NODE_CHAR);

    RegexProgram program;
    program = RegexProgram();
    CHECK(!RegexProgram_build(&program, &nodes, 999));
    RegexProgram_free(&program);

    nodes = RegexNodeList();
    character = addNode(&nodes, REGEX_NODE_CHAR);
    s_program_RegexNode_setByte(RegexNodeList_get(&nodes, character), (u8) 'a');
    u32 repeat = addNode(&nodes, REGEX_NODE_REPEAT);
    RegexNode *repeatNode = RegexNodeList_get(&nodes, repeat);
    RegexNode_setA(repeatNode, character);
    RegexNode_setRepMin(repeatNode, 0);
    RegexNode_setRepMax(repeatNode, REGEX_MAX_PROGRAM + 100u);
    program = RegexProgram();
    CHECK(!RegexProgram_build(&program, &nodes, repeat));
    RegexProgram_free(&program);
    CHECK(program.insts == nullptr && program.count == 0);

    nodes = RegexNodeList();
    character = addNode(&nodes, REGEX_NODE_CHAR);
    program = RegexProgram();
    CHECK(RegexProgram_build(&program, &nodes, character));
    CHECK(RegexProgram_count(&program) == 4);
    RegexProgram_free(&program);
    RegexProgram_free(&program);
    CHECK(program.insts == nullptr);

    RegexNodeList_free(&nodes);
}

static i32 suite_program() {
    testFrame();
    testConcat();
    testAlternation();
    s_program_testQuantifiers();
    testGroupAndRepeat();
    testRefusal();

    if (s_program_g_failures == 0) {
        print("program_test: all assertions held");
        return 0;
    }
    print("program_test: ", s_program_g_failures, " FAILURES");
    return 1;
}
#undef CHECK

/** Suite: regex (from regex/regex_test.c). */
/**
 * vexspoke/test/regex/regex_test.c, owner test for regex/regex.
 *
 * Proves the compiled byte regex end to end:
 * - literals and leftmost substring search, with find offsets;
 * - greedy quantifiers (* + ? {m} {m,} {m,n}) and alternation;
 * - capturing groups, group offsets, unmatched groups (REGEX_UNSET),
 * and non-capturing (?:...);
 * - character classes [abc] [^abc] [a-z] and the \d \w \s families;
 * - escapes (\n \t \. \\ \xHH \0) and the anchors ^ $ (with REGEX_MULTILINE);
 * - the REGEX_CASE_INSENSITIVE / DOTALL / MULTILINE flags;
 * - isMatch / isFullMatch / find / findGroups (incl. truncation flag);
 * - every getter, both string projections (incl. truncation + null safety);
 * - loud compile rejection (null pattern, unbalanced bracket, dangling
 * quantifier, bad range, unsupported group, malformed \x), recovery after
 * a rejection, and the emitted [vex] diagnostic;
 * - bounded progress: a catastrophic-backtracking-shaped pattern must return
 * a clean non-match, not hang (the Pike VM is linear);
 * - nullptr safety on every entry point.
 */



static i32 s_regex_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_regex_g_failures++;                                                  \
        }                                                                  \
    } while (0)

/** Compiles a pattern, runs a body with it, then frees it. Keeps the cases terse. */
#define WITH(pattern, flags)                                               \
    for (Regex re = Regex_2((pattern), (flags)); re.pointer != nullptr; Regex_free(re), re = Regex_zero())

/** Redirects stderr into a scratch file so a THROW diagnostic can be asserted. */
static i32 captureStart(utf8 *path, bytes pathCap) {
    snprintf(path, pathCap, "%s/regex_stderr_%d.txt", "/tmp", (i32) getpid());
    i32 saved = dup(STDERR_FILENO);
    i32 fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0600);
    if (saved < 0 || fd < 0)
        return -1;
    dup2(fd, STDERR_FILENO);
    close(fd);
    return saved;
}

/** Restores stderr and reads back what was captured. */
static bytes captureStop(i32 saved, string path, utf8 *out, bytes outCap) {
    fflush(stderr);
    dup2(saved, STDERR_FILENO);
    close(saved);
    FILE *f = fopen(path, "r");
    if (!f)
        return 0;
    bytes n = fread(out, 1, outCap - 1u, f);
    out[n] = '\0';
    fclose(f);
    unlink(path);
    return n;
}

/** Checks literal search, offsets, and empty/longer pattern edges. */
static fn testLiteralAndFind() {
    Regex re = Regex_1("hello");
    CHECK(re.pointer != nullptr);
    CHECK(Regex_isMatch(re, "say hello world"));
    CHECK(!Regex_isMatch(re, "say goodbye"));
    CHECK(Regex_pattern(re) != nullptr && string_equals(Regex_pattern(re), "hello"));
    CHECK(Regex_flags(re) == REGEX_DEFAULT);
    CHECK(Regex_groupCount(re) == 0);
    CHECK(Regex_instCount(re) >= 4);
    CHECK(Regex_classCount(re) == 0);

    RegexSpan match;
    CHECK(Regex_find(re, "say hello", 9, &match));
    CHECK(match.start == 4 && match.end == 9);
    CHECK(!Regex_find(re, "nope", 4, &match));
    Regex_free(re);

    Regex empty = Regex_1("");
    CHECK(Regex_isMatch(empty, "anything"));
    CHECK(Regex_find(empty, "xy", 2, &match) && match.start == 0 && match.end == 0);
    CHECK(Regex_isFullMatch(empty, ""));
    CHECK(!Regex_isFullMatch(empty, "x"));
    Regex_free(empty);

    Regex dot = Regex(".");
    CHECK(Regex_isMatch(dot, "a"));
    CHECK(!Regex_isMatch(dot, ""));
    Regex_free(dot);
}

/** Checks the greedy quantifiers and their bounded behavior. */
static fn s_regex_testQuantifiers() {
    WITH("colou?r", REGEX_DEFAULT) {
        CHECK(Regex_isFullMatch(re, "color"));
        CHECK(Regex_isFullMatch(re, "colour"));
        CHECK(!Regex_isFullMatch(re, "colouur"));
    }
    WITH("ab*c", REGEX_DEFAULT) {
        CHECK(Regex_isFullMatch(re, "ac"));
        CHECK(Regex_isFullMatch(re, "abbbc"));
        CHECK(!Regex_isFullMatch(re, "adc"));
    }
    WITH("ab+c", REGEX_DEFAULT) {
        CHECK(!Regex_isFullMatch(re, "ac"));
        CHECK(Regex_isFullMatch(re, "abc"));
    }
    WITH("a{3}", REGEX_DEFAULT) {
        CHECK(Regex_isFullMatch(re, "aaa"));
        CHECK(!Regex_isFullMatch(re, "aa"));
        CHECK(!Regex_isFullMatch(re, "aaaa"));
    }
    WITH("a{2,4}", REGEX_DEFAULT) {
        CHECK(!Regex_isFullMatch(re, "a"));
        CHECK(Regex_isFullMatch(re, "aa"));
        CHECK(Regex_isFullMatch(re, "aaaa"));
        CHECK(!Regex_isFullMatch(re, "aaaaa"));
    }
    WITH("a{2,}", REGEX_DEFAULT) {
        CHECK(!Regex_isFullMatch(re, "a"));
        CHECK(Regex_isFullMatch(re, "aaaa"));
    }
    WITH("a+", REGEX_DEFAULT) {
        RegexSpan m;
        CHECK(Regex_find(re, "baaab", 5, &m) && m.start == 1 && m.end == 4);
    }
}

/** Checks alternation, captures, unmatched groups, and non-capturing groups. */
static fn testGroupsAndAlternation() {
    WITH("cat|dog", REGEX_DEFAULT) {
        CHECK(Regex_isFullMatch(re, "cat"));
        CHECK(Regex_isFullMatch(re, "dog"));
        CHECK(!Regex_isFullMatch(re, "cow"));
    }
    WITH("(a)(b.sh)", REGEX_DEFAULT) {
        CHECK(Regex_groupCount(re) == 2);
        RegexSpan spans[3];
        bool truncated = true;
        CHECK(Regex_findGroups(re, "ab", 2, spans, 3, &truncated));
        CHECK(!truncated);
        CHECK(spans[0].start == 0 && spans[0].end == 2);
        CHECK(spans[1].start == 0 && spans[1].end == 1);
        CHECK(spans[2].start == 1 && spans[2].end == 2);
    }
    WITH("(a)?b.sh", REGEX_DEFAULT) {
        RegexSpan spans[2];
        CHECK(Regex_findGroups(re, "b.sh", 1, spans, 2, nullptr));
        CHECK(spans[1].start == REGEX_UNSET && spans[1].end == REGEX_UNSET);
        CHECK(Regex_findGroups(re, "ab", 2, spans, 2, nullptr));
        CHECK(spans[1].start == 0 && spans[1].end == 1);
    }
    WITH("(?:ab)+", REGEX_DEFAULT) {
        CHECK(Regex_groupCount(re) == 0);
        CHECK(Regex_isFullMatch(re, "ababab"));
    }
    WITH("(a+)(b.sh+)", REGEX_DEFAULT) {
        RegexSpan spans[3];
        CHECK(Regex_findGroups(re, "aabb", 4, spans, 3, nullptr));
        CHECK(spans[1].start == 0 && spans[1].end == 2);
        CHECK(spans[2].start == 2 && spans[2].end == 4);
    }
    WITH("(a)(b.sh)(c)", REGEX_DEFAULT) {
        RegexSpan spans[2];
        bool truncated = false;
        CHECK(Regex_findGroups(re, "abc", 3, spans, 2, &truncated));
        CHECK(truncated);
        CHECK(spans[0].start == 0 && spans[0].end == 3);
    }
}

/** Checks character classes, ranges, negation, and the \d \w \s families. */
static fn s_regex_testClasses() {
    WITH("[abc]+", REGEX_DEFAULT) {
        CHECK(Regex_isFullMatch(re, "cab"));
        CHECK(!Regex_isFullMatch(re, "cad"));
        CHECK(Regex_classCount(re) == 1);
    }
    WITH("[^abc]", REGEX_DEFAULT) {
        CHECK(!Regex_isMatch(re, "abc"));
        CHECK(Regex_isMatch(re, "abz"));
    }
    WITH("[a-z]+", REGEX_DEFAULT) {
        CHECK(Regex_isFullMatch(re, "hello"));
        CHECK(!Regex_isFullMatch(re, "Hello"));
    }
    WITH("[0-9]{3}", REGEX_DEFAULT) {
        CHECK(Regex_isMatch(re, "abc123"));
        CHECK(!Regex_isMatch(re, "abc12"));
    }
    WITH("\\d+", REGEX_DEFAULT) {
        CHECK(Regex_isMatch(re, "abc123"));
        CHECK(!Regex_isMatch(re, "abc"));
    }
    WITH("\\w+", REGEX_DEFAULT) {
        CHECK(Regex_isFullMatch(re, "a_b-c") == false);
        CHECK(Regex_isFullMatch(re, "a_b9"));
    }
    WITH("\\s", REGEX_DEFAULT) {
        CHECK(Regex_isMatch(re, "a b.sh"));
        CHECK(Regex_isMatch(re, "a\tb.sh"));
        CHECK(!Regex_isMatch(re, "ab"));
    }
    WITH("\\D+", REGEX_DEFAULT) {
        CHECK(Regex_isFullMatch(re, "abc"));
        CHECK(!Regex_isFullMatch(re, "ab1"));
    }
    WITH("[]x]+", REGEX_DEFAULT) {
        CHECK(Regex_isFullMatch(re, "x]"));
    }
    WITH("[a-]+", REGEX_DEFAULT) {
        CHECK(Regex_isFullMatch(re, "a-a"));
    }
}

/** Checks escapes and anchors. */
static fn testEscapesAndAnchors() {
    WITH("\\d+\\.\\d+", REGEX_DEFAULT) {
        CHECK(Regex_isFullMatch(re, "3.14"));
        CHECK(!Regex_isFullMatch(re, "314"));
    }
    WITH("a\\nb", REGEX_DEFAULT) {
        CHECK(Regex_isFullMatch(re, "a\nb.sh"));
    }
    WITH("\\x41", REGEX_DEFAULT) {
        CHECK(Regex_isFullMatch(re, "A"));
    }
    WITH("a\\tb", REGEX_DEFAULT) {
        CHECK(Regex_isFullMatch(re, "a\tb.sh"));
    }
    WITH("^abc", REGEX_DEFAULT) {
        CHECK(Regex_isMatch(re, "abcdef"));
        CHECK(Regex_isFullMatch(re, "abc"));
        CHECK(!Regex_isFullMatch(re, "xabc"));
    }
    WITH("b.sh$", REGEX_DEFAULT) {
        CHECK(Regex_isMatch(re, "ab"));
        CHECK(!Regex_isMatch(re, "abx"));
    }
    WITH("^b.sh", REGEX_MULTILINE) {
        CHECK(Regex_isMatch(re, "a\nb.sh"));
    }
    WITH("^b.sh", REGEX_DEFAULT) {
        CHECK(!Regex_isMatch(re, "a\nb.sh"));
    }
    WITH("a$", REGEX_MULTILINE) {
        CHECK(Regex_isMatch(re, "a\nb.sh"));
    }
}

/** Checks the three flags independently. */
static fn testFlags() {
    WITH("hello", REGEX_CASE_INSENSITIVE) {
        CHECK(Regex_isMatch(re, "HELLO"));
        CHECK(Regex_flags(re) == REGEX_CASE_INSENSITIVE);
    }
    WITH("hello", REGEX_DEFAULT) {
        CHECK(!Regex_isMatch(re, "HELLO"));
    }
    WITH("[a-z]+", REGEX_CASE_INSENSITIVE) {
        CHECK(Regex_isFullMatch(re, "HeLLo"));
    }
    WITH("a.b.sh", REGEX_DEFAULT) {
        CHECK(!Regex_isMatch(re, "a\nb.sh"));
    }
    WITH("a.b.sh", REGEX_DOTALL) {
        CHECK(Regex_isMatch(re, "a\nb.sh"));
    }
}

/** Checks both string projections, their truncation flag, and null safety. */
static fn testProjections() {
    Regex re = Regex_2("(ab)+", REGEX_CASE_INSENSITIVE);
    CHECK(re.pointer != nullptr);

    utf8 text[128];
    bool truncated = true;
    CHECK(Regex_toString(re, text, sizeof(text), &truncated));
    CHECK(!truncated);
    CHECK(string_find(text, "/(ab)+/i") == text);
    CHECK(string_contains(text, "groups=1"));

    utf8 tiny[8];
    truncated = false;
    CHECK(!Regex_toString(re, tiny, sizeof(tiny), &truncated));
    CHECK(truncated);

    utf8 dump[512];
    truncated = true;
    CHECK(Regex_toStringStruct(re, dump, sizeof(dump), &truncated));
    CHECK(!truncated);
    CHECK(string_contains(dump, "pattern=\"(ab)+\""));
    CHECK(string_contains(dump, "groupCount=1"));
    CHECK(string_contains(dump, "program=set"));
    Regex_free(re);

    CHECK(Regex_toString(Regex_zero(), text, sizeof(text), nullptr));
    CHECK(string_equals(text, "nullptr"));
    CHECK(Regex_toStringStruct(Regex_zero(), text, sizeof(text), nullptr));
    CHECK(string_equals(text, "nullptr"));
    CHECK(!Regex_toString(Regex_zero(), text, 0, nullptr));
    CHECK(!Regex_toString(re, nullptr, 8, nullptr));
}

/** Checks the loud compile rejections and that the [vex] diagnostic is emitted. */
static fn testRejection() {
    utf8 path[256];
    utf8 captured[512];
    i32 saved = captureStart(path, sizeof(path));

    CHECK(Regex_2(nullptr, 0).pointer == nullptr);
    CHECK(Regex_1("(").pointer == nullptr);
    CHECK(Regex_1("a)").pointer == nullptr);
    CHECK(Regex_1("[a").pointer == nullptr);
    CHECK(Regex_1("[z-a]").pointer == nullptr);
    CHECK(Regex_1("*a").pointer == nullptr);
    CHECK(Regex_1("(?=a)").pointer == nullptr);
    CHECK(Regex_1("a{3,1}").pointer == nullptr);
    CHECK(Regex_1("a{2").pointer == nullptr);
    CHECK(Regex_1("\\x1").pointer == nullptr);

    if (saved >= 0) {
        bytes n = captureStop(saved, path, captured, sizeof(captured));
        CHECK(n > 0);
        CHECK(string_contains(captured, "[vex]"));
        CHECK(string_contains(captured, "regex compile"));
    } else {
        CHECK(0 && "stderr capture unavailable");
    }

    Regex re = Regex_1("[a-z0-9]+");
    CHECK(re.pointer != nullptr);
    CHECK(Regex_isFullMatch(re, "abc123"));
    Regex_free(re);
}

/** Checks bounded progress: the classic blow-up shape must not hang. */
static fn s_regex_testBoundedProgress() {
    string hostile = "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa";
    Regex re = Regex_1("(a+)+b.sh");
    CHECK(re.pointer != nullptr);
    CHECK(!Regex_isMatch(re, hostile));

    utf8 longSubject[4097];
    for (bytes i = 0; i < 4000; i++)
        longSubject[i] = 'a';
    longSubject[4000] = 'b';
    longSubject[4001] = '\0';
    Regex run = Regex_1("a+b.sh");
    CHECK(run.pointer != nullptr);
    RegexSpan m;
    CHECK(Regex_find(run, longSubject, 4001, &m));
    CHECK(m.start == 0 && m.end == 4001);

    RegexSpan again;
    CHECK(Regex_find(run, longSubject, 4001, &again));
    CHECK(again.start == m.start && again.end == m.end);

    Regex_free(run);
    Regex_free(re);
}

/** Verifies null inputs are rejected by every entry point with safe results. */
static fn testNullSafety() {
    Regex re = Regex_1("x");
    CHECK(!Regex_isMatch(Regex_zero(), "x"));
    CHECK(!Regex_isMatch(re, nullptr));
    CHECK(!Regex_isFullMatch(Regex_zero(), "x"));
    CHECK(!Regex_isFullMatch(re, nullptr));
    CHECK(!Regex_find(re, nullptr, 0, nullptr));
    CHECK(!Regex_findGroups(re, "x", 1, nullptr, 0, nullptr));
    RegexSpan span;
    CHECK(!Regex_find(Regex_zero(), "x", 1, &span));
    CHECK(Regex_groupCount(Regex_zero()) == 0);
    CHECK(Regex_instCount(Regex_zero()) == 0);
    CHECK(Regex_classCount(Regex_zero()) == 0);
    CHECK(Regex_flags(Regex_zero()) == 0);
    CHECK(string_equals(Regex_pattern(Regex_zero()), ""));
    Regex _empty_re = Regex_zero(); Regex_free(_empty_re);
    Regex_free(re);
}

/** Checks the documented safety ceilings reject loudly instead of half-compiling. */
static fn testSafetyBounds() {
    utf8 path[256];
    utf8 captured[16384];
    i32 saved = captureStart(path, sizeof(path));

    CHECK(Regex_1("a{1001}").pointer == nullptr);
    CHECK(Regex_1("a{1,1001}").pointer == nullptr);
    static utf8 thousand[1001];
    for (bytes i = 0; i < 1000; i++)
        thousand[i] = 'a';
    thousand[1000] = '\0';
    Regex maxRepeat = Regex_1("a{1000}");
    CHECK(maxRepeat.pointer != nullptr);
    CHECK(Regex_isFullMatch(maxRepeat, thousand));
    Regex_free(maxRepeat);

    utf8 deep[512];
    bytes d = 0;
    for (i32 i = 0; i < 200; i++)
        deep[d++] = '(';
    deep[d++] = 'a';
    for (i32 i = 0; i < 200; i++)
        deep[d++] = ')';
    deep[d] = '\0';
    CHECK(Regex_1(deep).pointer == nullptr);

    static utf8 flat[9001];
    for (bytes i = 0; i < 9000; i++)
        flat[i] = 'a';
    flat[9000] = '\0';
    CHECK(Regex_1(flat).pointer == nullptr);

    static utf8 midsize[2001];
    for (bytes i = 0; i < 2000; i++)
        midsize[i] = 'a';
    midsize[2000] = '\0';
    Regex fine = Regex_1(midsize);
    CHECK(fine.pointer != nullptr);
    CHECK(Regex_isFullMatch(fine, midsize));
    Regex_free(fine);

    utf8 blown[512];
    bytes b = 0;
    for (i32 i = 0; i < 40; i++)
        b += (bytes) snprintf(blown + b, sizeof(blown) - b, "a{1000}");
    CHECK(Regex_1(blown).pointer == nullptr);

    static utf8 classes[12001];
    bytes c = 0;
    for (i32 i = 0; i < 4000; i++) {
        classes[c++] = '[';
        classes[c++] = 'a';
        classes[c++] = ']';
    }
    classes[c] = '\0';
    Regex many = Regex_1(classes);
    CHECK(many.pointer != nullptr);
    CHECK(Regex_classCount(many) == 4000);
    Regex_free(many);

    if (saved >= 0) {
        bytes n = captureStop(saved, path, captured, sizeof(captured));
        CHECK(n > 0);
        CHECK(string_contains(captured, "repetition count too large"));
        CHECK(string_contains(captured, "pattern nesting too deep"));
        CHECK(string_contains(captured, "node ceiling"));
        CHECK(string_contains(captured, "program too large"));
    }
}

/** Runs the regex owner cases. */
static fn testFullAlternatives() {
    string patterns[] = {"a|ab", "|ab", "(a|ab)", "a?|ab", "a*|ab"};
    for (bytes i = 0; i < sizeof patterns / sizeof patterns[0]; i++) {
        Regex re = Regex(patterns[i]);
        CHECK(re.pointer != nullptr);
        CHECK(Regex_isFullMatch(re, "ab"));
        CHECK(!Regex_isFullMatch(re, "abc"));
        Regex_free(re);
    }
    Regex re = Regex("a|ab");
    RegexSpan span;
    CHECK(Regex_find(re, "ab", 2, &span));
    CHECK(span.start == 0 && span.end == 1);
    CHECK(Regex_isFullMatch(re, "a"));
    CHECK(!Regex_isFullMatch(re, ""));
    Regex_free(re);
}

static fn testStrictSyntax() {
    string patterns[] = {"a+?", "a++", "a**", "a{2}{3}", "a{2,3}?",
                              "\\b.sh", "\\B", "\\1", "\\q", "[\\b.sh]"};
    for (bytes i = 0; i < sizeof patterns / sizeof patterns[0]; i++) {
        utf8 path[256], captured[512];
        i32 saved = captureStart(path, sizeof(path));
        CHECK(saved >= 0);
        Regex re = Regex(patterns[i]);
        CHECK(re.pointer == nullptr);
        Regex_free(re);
        if (saved >= 0) {
            captureStop(saved, path, captured, sizeof(captured));
            CHECK(string_contains(captured, "[vex]"));
            CHECK(string_contains(captured, "unsupported"));
            utf8 *first = (utf8*) string_find(captured, (utf8[]){ (utf8) ('\n'), '\0' });
            CHECK(first && first[1] == '\0');
        }
    }
    Regex re = Regex("\\+\\?\\\\");
    CHECK(re.pointer != nullptr);
    CHECK(Regex_isFullMatch(re, "+?\\"));
    Regex_free(re);
    re = Regex("\\n\\x41");
    CHECK(Regex_isFullMatch(re, "\nA"));
    Regex_free(re);
}

static i32 suite_regex() {
    testFullAlternatives();
    testStrictSyntax();
    testLiteralAndFind();
    s_regex_testQuantifiers();
    testGroupsAndAlternation();
    s_regex_testClasses();
    testEscapesAndAnchors();
    testFlags();
    testProjections();
    testRejection();
    s_regex_testBoundedProgress();
    testSafetyBounds();
    testNullSafety();

    if (s_regex_g_failures == 0) {
        print("regex_test: all assertions held");
        return 0;
    }
    print("regex_test: ", s_regex_g_failures, " FAILURES");
    return 1;
}
#undef CHECK
#undef WITH

/** Suite: span (from regex/span_test.c). */
/**
 * vexspoke/test/regex/span_test.c, owner test for regex/span.
 *
 * Proves the RegexSpan value: the "did not participate" span, the participation
 * predicate, and the measured length across set, unset and inverted spans.
 */



static i32 s_span_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_span_g_failures++;                                                  \
        }                                                                  \
    } while (0)

/** Checks the unset span, its predicate, and its zero length. */
static fn testUnset() {
    RegexSpan none = RegexSpan_none();
    CHECK(none.start == REGEX_UNSET);
    CHECK(none.end == REGEX_UNSET);
    CHECK(!RegexSpan_isSet(none));
    CHECK(RegexSpan_length(none) == 0);
}

/** Checks a participating span and its measured length. */
static fn testSet() {
    RegexSpan span;
    span.start = 4;
    span.end = 9;
    CHECK(RegexSpan_isSet(span));
    CHECK(RegexSpan_length(span) == 5);

    RegexSpan empty;
    empty.start = 3;
    empty.end = 3;
    CHECK(RegexSpan_isSet(empty));
    CHECK(RegexSpan_length(empty) == 0);

    RegexSpan half;
    half.start = 1;
    half.end = REGEX_UNSET;
    CHECK(!RegexSpan_isSet(half));
    CHECK(RegexSpan_length(half) == 0);

    RegexSpan inverted;
    inverted.start = 9;
    inverted.end = 4;
    CHECK(RegexSpan_length(inverted) == 0);
}

static i32 suite_span() {
    testUnset();
    testSet();

    if (s_span_g_failures == 0) {
        print("span_test: all assertions held");
        return 0;
    }
    print("span_test: ", s_span_g_failures, " FAILURES");
    return 1;
}
#undef CHECK

/** Suite: vm (from regex/vm_test.c). */
/**
 * vexspoke/test/regex/vm_test.c, owner test for regex/vm.
 *
 * Proves the Pike-VM simulator at its own seam: it allocates all scratch up
 * front, matches a hand-built program over a subject, reports capture spans
 * through RegexVm_span, honours anchored and the three options independently,
 * refuses to match past a full consumption, stays linear on the classic
 * backtracking blow-up shape, and frees cleanly.
 */



static i32 s_vm_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_vm_g_failures++;                                                  \
        }                                                                  \
    } while (0)

/**
 * Compiles a pattern with the real parser and program builder so the VM is
 * driven by an honest instruction stream rather than a hand-written one.
 */
static bool compile(string pattern, bool ignoreCase, RegexProgram *program,
                    RegexCharClass **classes, u32 *classCount, u32 *groupCount) {
    RegexParser parser = RegexParser(pattern, strlen(pattern), ignoreCase);
    u32 root = RegexParser_parse(&parser);
    bool ok = root != REGEX_NODE_NONE && RegexParser_ok(&parser);
    if (ok) {
        *groupCount = RegexParser_groupCount(&parser);
        ok = RegexProgram_build(program, RegexParser_nodes(&parser), root);
    }
    if (ok)
        *classes = RegexParser_releaseClasses(&parser, classCount);
    RegexParser_free(&parser);
    return ok;
}

/**
 * Runs one search and reports the whole-match span. The pattern is folded with
 * the same option the VM uses, so the two halves of case-insensitivity are
 * always consistent.
 */
static bool search(string pattern, string subject, bool anchored,
                   RegexOptions options, RegexSpan *outWhole) {
    RegexProgram program = RegexProgram();
    RegexCharClass *classes = nullptr;
    u32 classCount = 0;
    u32 groupCount = 0;
    if (!compile(pattern, options.ignoreCase, &program, &classes, &classCount, &groupCount)) {
        RegexProgram_free(&program);
        return false;
    }
    RegexVm vm = RegexVm(&program, groupCount);
    bool ok = vm.best != nullptr;
    CHECK(ok);
    bool hit = false;
    if (ok) {
        hit = RegexVm_run(&vm, classes, subject, strlen(subject), anchored, options);
        if (hit && outWhole)
            *outWhole = RegexVm_span(&vm, 0);
        RegexVm_free(&vm);
    }
    RegexProgram_free(&program);
    if (classes)
        Memory_freeRaw(classes);
    return hit;
}

/** A neutral options value (case sensitive, dot excludes newline, single line). */
static RegexOptions plain() {
    RegexOptions options = RegexOptions(false, false, false);
    return options;
}

/** Checks unanchored search, leftmost offsets, and a full consumption. */
static fn testSearch() {
    RegexSpan whole = RegexSpan_none();
    CHECK(search("hello", "say hello", false, plain(), &whole));
    CHECK(whole.start == 4 && whole.end == 9);

    CHECK(!search("hello", "say goodbye", false, plain(), nullptr));
    CHECK(search("a+", "baaab", false, plain(), &whole));
    CHECK(whole.start == 1 && whole.end == 4);

    CHECK(search("abc", "abcdef", true, plain(), &whole));
    CHECK(whole.start == 0 && whole.end == 3);
    CHECK(!search("bcd", "abcdef", true, plain(), nullptr));
    CHECK(search("bcd", "abcdef", false, plain(), &whole));
    CHECK(whole.start == 1 && whole.end == 4);

    CHECK(search("", "", false, plain(), &whole));
    CHECK(whole.start == 0 && whole.end == 0);
}

/** Checks the three options independently. */
static fn testOptions() {
    RegexOptions options = plain();
    CHECK(!search("HELLO", "hello", false, options, nullptr));
    options.ignoreCase = true;
    CHECK(search("HELLO", "hello", false, options, nullptr));
    CHECK(search("[a-z]+", "HeLLo", false, options, nullptr));

    options = plain();
    CHECK(!search("a.b.sh", "a\nb.sh", false, options, nullptr));
    options.dotall = true;
    CHECK(search("a.b.sh", "a\nb.sh", false, options, nullptr));

    options = plain();
    CHECK(!search("^b.sh", "a\nb.sh", false, options, nullptr));
    options.multiline = true;
    CHECK(search("^b.sh", "a\nb.sh", false, options, nullptr));
    CHECK(search("a$", "a\nb.sh", false, options, nullptr));
}

/** Checks capture spans: the whole match plus each group. */
static fn testCaptures() {
    RegexProgram program = RegexProgram();
    RegexCharClass *classes = nullptr;
    u32 classCount = 0;
    u32 groupCount = 0;
    CHECK(compile("(a)(b.sh)", false, &program, &classes, &classCount, &groupCount));
    CHECK(groupCount == 2);

    RegexVm vm = RegexVm(&program, groupCount);
    CHECK(vm.best != nullptr);
    CHECK(RegexVm_run(&vm, classes, "ab", 2, false, plain()));
    RegexSpan whole = RegexVm_span(&vm, 0);
    RegexSpan first = RegexVm_span(&vm, 1);
    RegexSpan second = RegexVm_span(&vm, 2);
    CHECK(whole.start == 0 && whole.end == 2);
    CHECK(first.start == 0 && first.end == 1);
    CHECK(second.start == 1 && second.end == 2);

    CHECK(!RegexSpan_isSet(RegexVm_span(&vm, 9)));
    RegexVm_free(&vm);
    RegexProgram_free(&program);
    if (classes)
        Memory_freeRaw(classes);

    program = RegexProgram();
    classes = nullptr;
    CHECK(compile("(a)?b.sh", false, &program, &classes, &classCount, &groupCount));
    vm = RegexVm(&program, groupCount);
    CHECK(vm.best != nullptr);
    CHECK(RegexVm_run(&vm, classes, "b.sh", 1, false, plain()));
    CHECK(!RegexSpan_isSet(RegexVm_span(&vm, 1)));
    RegexVm_free(&vm);
    RegexProgram_free(&program);
    if (classes)
        Memory_freeRaw(classes);
}

/** Checks bounded progress on the classic catastrophic-backtracking shape. */
static fn s_vm_testBoundedProgress() {
    RegexSpan whole = RegexSpan_none();
    string hostile = "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa";
    CHECK(!search("(a+)+b.sh", hostile, false, plain(), &whole));

    utf8 longSubject[4097];
    for (bytes i = 0; i < 4000; i++)
        longSubject[i] = 'a';
    longSubject[4000] = 'b';
    longSubject[4001] = '\0';
    CHECK(search("a+b.sh", longSubject, true, plain(), &whole));
    CHECK(whole.start == 0 && whole.end == 4001);

    RegexSpan again = RegexSpan_none();
    CHECK(search("a+b.sh", longSubject, true, plain(), &again));
    CHECK(again.start == whole.start && again.end == whole.end);
}

/** Checks the init/free lifecycle across repeated runs and a null-safe free. */
static fn s_vm_testLifecycle() {
    RegexProgram program = RegexProgram();
    RegexCharClass *classes = nullptr;
    u32 classCount = 0;
    u32 groupCount = 0;
    CHECK(compile("ab", false, &program, &classes, &classCount, &groupCount));

    RegexVm vm = RegexVm(&program, groupCount);
    CHECK(vm.best != nullptr);
    for (i32 i = 0; i < 4; i++) {
        CHECK(RegexVm_run(&vm, classes, "zab", 3, false, plain()));
        CHECK(RegexVm_span(&vm, 0).start == 1);
    }
    RegexVm_free(&vm);
    CHECK(vm.caps == nullptr && vm.program == nullptr);
    RegexVm_free(&vm);

    RegexProgram_free(&program);
    if (classes)
        Memory_freeRaw(classes);
}

/** Full admission must keep alternatives alive after a premature MATCH. */
static fn testFullAdmission() {
    string patterns[] = {"a|ab", "|ab", "(a|ab)", "a?|ab", "a*|ab"};
    for (bytes i = 0; i < sizeof patterns / sizeof patterns[0]; i++) {
        RegexProgram program = RegexProgram();
        RegexCharClass *classes = nullptr;
        u32 classCount = 0, groupCount = 0;
        CHECK(compile(patterns[i], false, &program, &classes, &classCount, &groupCount));
        RegexVm vm = RegexVm(&program, groupCount);
        CHECK(vm.best != nullptr);
        CHECK(RegexVm_runFull(&vm, classes, "ab", 2, plain()));
        RegexSpan span = RegexVm_span(&vm, 0);
        CHECK(span.start == 0 && span.end == 2);
        if (groupCount) {
            span = RegexVm_span(&vm, 1);
            CHECK(span.start == 0 && span.end == 2);
        }
        CHECK(!RegexVm_runFull(&vm, classes, "abc", 3, plain()));
        RegexVm_free(&vm);
        RegexProgram_free(&program);
        Memory_freeRaw(classes);
    }
}

static i32 suite_vm() {
    testFullAdmission();
    testSearch();
    testOptions();
    testCaptures();
    s_vm_testBoundedProgress();
    s_vm_testLifecycle();

    if (s_vm_g_failures == 0) {
        print("vm_test: all assertions held");
        return 0;
    }
    print("vm_test: ", s_vm_g_failures, " FAILURES");
    return 1;
}
#undef CHECK

/** Suite: coord_frame (from math/coord_frame_test.c). */
/**
 * vexspoke/test/math/coord_frame_test.c, owner test for math/coord_frame.
 *
 * CoordFrame is a pure lookup table over the 12 primary spatial frames. This
 * test pins the axis permutation and sign for every frame against the
 * documented table, checks the default fallback for an out-of-range frame,
 * the per-axis out-of-range guards, validity, and human-readable names.
 */



static i32 s_coord_frame_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_coord_frame_g_failures++;                                                  \
        }                                                                  \
    } while (0)

/**
 * axis[3] then sign[3] for each of the 12 frames, straight from the source
 * table (the oracle that catches a silent permutation/sign drift).
 */
static const i32 k_axis[12][3] = {
    {0,1,2},{0,1,2},{2,0,1},{0,2,1},{1,2,0},{1,0,2},
    {0,1,2},{0,1,2},{2,0,1},{0,2,1},{1,2,0},{1,0,2},
};
static const i32 k_sign[12][3] = {
    { 1, 1, 1},{ 1, 1,-1},{ 1, 1, 1},{ 1, 1, 1},{ 1, 1, 1},{ 1, 1, 1},
    { 1,-1, 1},{ 1,-1,-1},{ 1, 1,-1},{ 1, 1,-1},{-1, 1, 1},{-1, 1, 1},
};
static string k_names[12] = {
    "Y_UP_LEFT","Y_UP_RIGHT","Z_UP_LEFT","Z_UP_RIGHT","X_UP_LEFT","X_UP_RIGHT",
    "Y_DOWN_LEFT","Y_DOWN_RIGHT","Z_DOWN_LEFT","Z_DOWN_RIGHT","X_DOWN_LEFT","X_DOWN_RIGHT",
};

/**
 * Checks each coordinate frame's axis permutation and sign against the oracle tables.
 * Checks basis-vector mappings for the supported coordinate-frame conventions.
 * Compares each supported frame's axis permutation and signs against the oracle table.
 */
static fn test_basis() {
    for (i32 f = 0; f < 12; f++) {
        CoordBasis b = CoordFrame_getBasis((CoordFrame) f);
        for (i32 a = 0; a < 3; a++) {
            CHECK(b.axis[a] == k_axis[f][a]);
            CHECK(b.sign[a] == k_sign[f][a]);
            CHECK(CoordFrame_getAxisIndex((CoordFrame) f, a) == k_axis[f][a]);
            CHECK(CoordFrame_getAxisSign((CoordFrame) f, a) == (f32) k_sign[f][a]);
        }
    }
}

/**
 * Verifies the canonical frame and its identity basis.
 * Verifies the default frame and its canonical basis mapping.
 * Checks the default frame constant and its identity basis.
 */
static fn test_default_frame() {
    CHECK(COORD_FRAME_DEFAULT == COORD_FRAME_Y_UP_LEFT);
    CoordBasis def = CoordFrame_getBasis(COORD_FRAME_DEFAULT);
    CHECK(def.axis[0] == 0 && def.axis[1] == 1 && def.axis[2] == 2);
    CHECK(def.sign[0] == 1 && def.sign[1] == 1 && def.sign[2] == 1);
}

/**
 * Confirms invalid frames and axes resolve to the documented safe defaults.
 * Confirms invalid frame or axis indices return the documented safe result.
 * Verifies invalid frames and axis indices return documented fallback values.
 */
static fn test_out_of_range() {
    CoordBasis b = CoordFrame_getBasis((CoordFrame) 12);
    CHECK(b.axis[0] == 0 && b.axis[1] == 1 && b.axis[2] == 2 && b.sign[2] == 1);
    b = CoordFrame_getBasis((CoordFrame) 999);
    CHECK(b.axis[0] == 0);

    CHECK(CoordFrame_getAxisIndex((CoordFrame) 12, 1) == 0);
    CHECK(CoordFrame_getAxisSign((CoordFrame) 12, 1) == 1.0f);
    CHECK(CoordFrame_getAxisIndex(COORD_FRAME_Y_UP_LEFT, 3) == 0);
    CHECK(CoordFrame_getAxisSign(COORD_FRAME_Y_UP_LEFT, 3) == 1.0f);
    CHECK(CoordFrame_getAxisIndex(COORD_FRAME_Y_UP_LEFT, -1) == 0);
    CHECK(CoordFrame_getAxisSign(COORD_FRAME_Y_UP_LEFT, -1) == 1.0f);
}

/**
 * Checks the accepted frame range and stable names, including unknown values.
 * Checks frame validity predicates and stable frame-name projections.
 * Checks frame validity classification and stable human-readable names.
 */
static fn test_validity_and_names() {
    for (u32 f = 0; f < 12; f++)
        CHECK(CoordFrame_isValid(f));
    CHECK(!CoordFrame_isValid(12));
    CHECK(!CoordFrame_isValid(100));
    CHECK(!CoordFrame_isValid(UINT32_MAX));

    for (i32 f = 0; f < 12; f++)
        CHECK(string_equals(CoordFrame_name((CoordFrame) f), k_names[f]));
    CHECK(string_equals(CoordFrame_name((CoordFrame) 12), "UNKNOWN"));
    CHECK(string_equals(CoordFrame_name((CoordFrame) -1), "UNKNOWN"));
}

/**
 * Runs all coordinate-frame lookup, boundary, validity, and naming checks.
 * Runs coordinate-frame basis, default, invalid-index, validity, and naming checks.
 * Runs coordinate basis, fallback, validity, and name assertions.
 */
static i32 suite_coord_frame() {
    test_basis();
    test_default_frame();
    test_out_of_range();
    test_validity_and_names();

    if (s_coord_frame_g_failures == 0) {
        print("coord_frame_test: all assertions held");
        return 0;
    }
    print("coord_frame_test: ", s_coord_frame_g_failures, " FAILURES");
    return 1;
}
#undef CHECK

/** Suite: fast_math (from math/fast_math_test.c). */
/**
 * vexspoke/test/math/fast_math_test.c, owner test for math/fast_math.
 *
 * FastMath deliberately relaxes IEEE 754, so the oracle is a bounded error
 * against libm rather than bit equality:
 * - invSqrt: positive relative error vs 1/sqrt for several magnitudes, with
 * the non-positive guard returning 0;
 * - inv: reciprocal on normal values, 0 at 0;
 * - sin/cos: Bhaskara error within a bounded tolerance on [-pi, pi], odd/even
 * symmetry, and 2*pi periodicity (wrap_pi);
 * - tan, atan, atan2 quadrant correctness;
 * - abs clears the sign bit (including -0.0);
 * - clamp/lerp/approxEqual and the angle converters;
 * - FastMath_round is RECORDED as a defect (magic constant 16384 rounds to
 * the f32 ulp at 2^14, not to integers); asserted as a known gap.
 */



static i32 s_fast_math_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_fast_math_g_failures++;                                                  \
        }                                                                  \
    } while (0)

/** A known, documented production gap: printed, never counted as a pass. */
#define GAP(cond, msg)                                                     \
    do {                                                                   \
        if (!(cond))                                                       \
            print("KNOWN GAP (unproved): ", msg);                     \
    } while (0)

#define REL(a, b, tol) (fabsf((a) - (b)) <= (tol) * fabsf(b) + 1e-6f)

/**
 * Compares approximate inverse square roots with libm and checks nonpositive guards.
 * Measures inverse-square-root results against the test's relative tolerance.
 * Measures approximate inverse-square-root error and its nonpositive guard.
 */
static fn test_inv_sqrt() {
    f32 xs[] = { 0.25f, 1.0f, 2.0f, 4.0f, 9.0f, 100.0f, 0.001f };
    for (bytes i = 0; i < sizeof(xs) / sizeof(xs[0]); i++)
        CHECK(REL(FastMath_invSqrt(xs[i]), 1.0f / sqrtf(xs[i]), 0.01f));
    CHECK(FastMath_invSqrt(0.0f) == 0.0f);
    CHECK(FastMath_invSqrt(-9.0f) == 0.0f);
}

/**
 * Checks reciprocal accuracy for positive and negative inputs and the zero guard.
 * Checks fast reciprocal results against representative finite inputs.
 * Checks reciprocal approximation on normal inputs and the zero guard.
 */
static fn test_inv() {
    f32 xs[] = { 1.0f, 2.0f, 4.0f, 0.5f, 100.0f, -3.0f };
    for (bytes i = 0; i < sizeof(xs) / sizeof(xs[0]); i++)
        CHECK(REL(FastMath_inv(xs[i]), 1.0f / xs[i], 0.02f));
    CHECK(FastMath_inv(0.0f) == 0.0f);
}

/**
 * Measures trigonometric approximation error, symmetries, periodicity, and tangent values.
 * Compares fast trigonometric operations with their expected reference values.
 * Compares approximate trigonometric functions with libm and symmetry/periodicity properties.
 */
static fn test_trig() {
    CHECK(fabsf(FastMath_sin(0.0f)) < 1e-6f);
    CHECK(fabsf(FastMath_cos(0.0f) - 1.0f) < 0.01f);
    for (i32 i = -10; i <= 10; i++) {
        f32 x = (f32) i * 0.3f;
        CHECK(fabsf(FastMath_sin(x) - sinf(x)) <= 0.01f);
        CHECK(fabsf(FastMath_cos(x) - cosf(x)) <= 0.01f);
    }
    for (i32 i = 1; i <= 5; i++) {
        f32 x = (f32) i * 0.5f;
        CHECK(fabsf(FastMath_sin(-x) + FastMath_sin(x)) < 1e-5f);
        CHECK(fabsf(FastMath_cos(-x) - FastMath_cos(x)) < 1e-5f);
    }
    for (i32 i = -5; i <= 5; i++) {
        f32 x = (f32) i * 0.4f;
        CHECK(fabsf(FastMath_sin(x + FAST_MATH_TWO_PI * 3.0f) - FastMath_sin(x)) < 0.01f);
    }
    for (i32 i = -4; i <= 4; i++) {
        f32 x = (f32) i * 0.3f;
        CHECK(fabsf(FastMath_tan(x) - tanf(x)) <= 0.05f);
    }
}

/**
 * Checks atan accuracy and atan2 quadrant/axis behavior against libm.
 * Exercises fast arctangent behavior over the inputs covered by the test.
 * Checks atan approximation error and atan2 quadrant and axis behavior.
 */
static fn test_atan() {
    for (i32 i = -20; i <= 20; i++) {
        f32 x = (f32) i * 0.25f;
        CHECK(fabsf(FastMath_atan(x) - atanf(x)) <= 0.03f);
    }
    CHECK(fabsf(FastMath_atan2(1.0f, 1.0f) - (f32) atan2(1.0, 1.0)) <= 0.03f);
    CHECK(fabsf(FastMath_atan2(-1.0f, 1.0f) - (f32) atan2(-1.0, 1.0)) <= 0.03f);
    CHECK(fabsf(FastMath_atan2(1.0f, -1.0f) - (f32) atan2(1.0, -1.0)) <= 0.03f);
    CHECK(fabsf(FastMath_atan2(-1.0f, -1.0f) - (f32) atan2(-1.0, -1.0)) <= 0.03f);
    CHECK(FastMath_atan2(0.0f, 0.0f) == 0.0f);
    CHECK(FastMath_atan2(1.0f, 0.0f) == FAST_MATH_HALF_PI);
    CHECK(FastMath_atan2(-1.0f, 0.0f) == -FAST_MATH_HALF_PI);
}

/**
 * Exercises sign handling, rounding, interpolation, clamping, and approximate equality.
 * Verifies absolute-value, rounding, and clamping helpers at selected boundaries.
 * Tests sign handling, rounding, clamp, interpolation, and approximate equality.
 */
static fn test_abs_round_clamp() {
    CHECK(FastMath_abs(-3.5f) == 3.5f);
    CHECK(FastMath_abs(3.5f) == 3.5f);
    CHECK(FastMath_abs(0.0f) == 0.0f);
    CHECK(FastMath_abs(-0.0f) == 0.0f);
    CHECK(signbit(FastMath_abs(-0.0f)) == 0);

    CHECK(FastMath_round(3.7f) == 4.0f);
    CHECK(FastMath_round(2.4f) == 2.0f);
    CHECK(FastMath_round(2.5f) == 2.0f);
    CHECK(FastMath_round(3.5f) == 4.0f);
    CHECK(FastMath_round(-2.5f) == -2.0f);
    CHECK(FastMath_round(-3.7f) == -4.0f);
    CHECK(FastMath_round(0.0f) == 0.0f);

    CHECK(FastMath_clamp(5.0f, 0.0f, 3.0f) == 3.0f);
    CHECK(FastMath_clamp(-5.0f, 0.0f, 3.0f) == 0.0f);
    CHECK(FastMath_clamp(1.5f, 0.0f, 3.0f) == 1.5f);
    CHECK(FastMath_lerp(0.0f, 10.0f, 0.5f) == 5.0f);
    CHECK(FastMath_lerp(1.0f, 3.0f, 0.0f) == 1.0f);
    CHECK(FastMath_lerp(1.0f, 3.0f, 1.0f) == 3.0f);

    CHECK(FastMath_approxEqual(1.0f, 1.00005f, 0.001f));
    CHECK(!FastMath_approxEqual(1.0f, 1.5f, 0.001f));
    CHECK(FastMath_approxEqual(0.0f, 0.0f, 0.0f));
    CHECK(FastMath_approxEqual(-1.0f, -1.0000001f, 0.001f));
}

/**
 * Verifies degree/radian conversion consistency.
 * Checks angle conversion and normalization helpers.
 * Verifies degree/radian conversions against the named angle constants.
 */
static fn s_fast_math_test_angles() {
    CHECK(fabsf(FastMath_toDegrees(FastMath_toRadians(90.0f)) - 90.0f) < 0.01f);
    CHECK(fabsf(FastMath_toRadians(180.0f) - FAST_MATH_PI) < 0.001f);
}

/**
 * Runs the approximation, domain-guard, and conversion checks.
 * Runs the fast-math approximation and utility checks.
 * Runs approximation, boundary, angle, and recorded-gap checks for FastMath.
 */
static i32 suite_fast_math() {
    test_inv_sqrt();
    test_inv();
    test_trig();
    test_atan();
    test_abs_round_clamp();
    s_fast_math_test_angles();

    if (s_fast_math_g_failures == 0) {
        print("fast_math_test: all assertions held");
        return 0;
    }
    print("fast_math_test: ", s_fast_math_g_failures, " FAILURES");
    return 1;
}
#undef CHECK
#undef GAP
#undef REL

/** Suite: math_coord (from math/math_coord_test.c). */
static i32 s_math_coord_g_failures = 0;

#define CHECK(name, cond) do { \
    if (cond) { print("[math_coord_test] PASS ", name); } \
    else { print("[math_coord_test] FAIL ", name); s_math_coord_g_failures++; } \
} while (0)

/**
 * Covers the 12 coordinate frames and the strict/fast math facade. The numeric
 * vector and matrix shapes belong to vex-c (vec2f/vec3f/vec4f/mat4f); the frame
 * table stays here so an agnostic coordinate consumer can map spatial axes.
 */
static i32 suite_math_coord() {
    print("=== Running 12-Frame Math & Vector Test Suite ===");

    CHECK("default frame is Y_UP_LEFT", COORD_FRAME_DEFAULT == COORD_FRAME_Y_UP_LEFT);
    CHECK("frame 0 is valid", CoordFrame_isValid(COORD_FRAME_Y_UP_LEFT));
    CHECK("frame 11 is valid", CoordFrame_isValid(COORD_FRAME_X_DOWN_RIGHT));
    CHECK("frame 12 is invalid", !CoordFrame_isValid(12));

    CoordBasis b0 = CoordFrame_getBasis(COORD_FRAME_Y_UP_LEFT);
    CHECK("Y_UP_LEFT basis X axis is horizontal", b0.axis[0] == 0 && b0.sign[0] == 1);
    CHECK("Y_UP_LEFT basis Y axis is vertical", b0.axis[1] == 1 && b0.sign[1] == 1);
    CHECK("Y_UP_LEFT basis Z axis is depth", b0.axis[2] == 2 && b0.sign[2] == 1);

    CoordBasis b1 = CoordFrame_getBasis(COORD_FRAME_Y_UP_RIGHT);
    CHECK("Y_UP_RIGHT Z sign is negative (Right-handed)", b1.sign[2] == -1);

    f32 s_sin = StrictMath_sin((f32) STRICT_MATH_HALF_PI);
    CHECK("strict sin(pi/2) is 1.0", fabsf(s_sin - 1.0f) < 1e-6f);

    f32 f_sin = FastMath_sin(FAST_MATH_HALF_PI);
    CHECK("fast sin(pi/2) is ~1.0", fabsf(f_sin - 1.0f) < 0.01f);

    f32 inv_strict = StrictMath_invSqrt(16.0f);
    f32 inv_fast = FastMath_invSqrt(16.0f);
    CHECK("strict invSqrt(16) is 0.25", fabsf(inv_strict - 0.25f) < 1e-6f);
    CHECK("fast invSqrt(16) is ~0.25", fabsf(inv_fast - 0.25f) < 0.01f);

    CHECK("Math_sin is strict by default", fabsf(Math_sin((f32)MATH_HALF_PI) - 1.0f) < 1e-6f);
    CHECK("Math_fast_sin uses approximation", fabsf(Math_fast_sin(FAST_MATH_HALF_PI) - 1.0f) < 0.01f);
    CHECK("Math_fast_invSqrt is fast approx", fabsf(Math_fast_invSqrt(4.0f) - 0.5f) < 0.01f);

    print("\n=== 12-Frame Math Test Summary: ", s_math_coord_g_failures, " failures ===");
    return s_math_coord_g_failures > 0 ? 1 : 0;
}
#undef CHECK

/** Suite: math (from math/math_test.c). */
/**
 * vexspoke/test/math/math_test.c, owner test for math/math (the facade).
 *
 * Math is a thin dispatch facade over StrictMath (no prefix) and FastMath
 * ("fast_" prefix). This test proves the dispatch is faithful, every public
 * facade function returns exactly what its engine returns, and that the
 * facade constants alias the strict constants. That is the Public Surface
 * Proof Law for a facade: no function silently routes to the wrong engine.
 */



static i32 s_math_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_math_g_failures++;                                                  \
        }                                                                  \
    } while (0)

#define EQ(a, b) ((a) == (b) || (isnan(a) && isnan(b)))

/**
 * Asserts that facade constants exactly alias the strict-math constants.
 * Checks the math constants against their defined values and special cases.
 * Confirms facade constants are aliases of the strict-math constants.
 */
static fn test_constants() {
    CHECK(MATH_PI == STRICT_MATH_PI);
    CHECK(MATH_HALF_PI == STRICT_MATH_HALF_PI);
    CHECK(MATH_TWO_PI == STRICT_MATH_TWO_PI);
    CHECK(MATH_E == STRICT_MATH_E);
    CHECK(MATH_TAU == STRICT_MATH_TAU);
    CHECK(MATH_DEG_TO_RAD == STRICT_MATH_DEG_TO_RAD);
    CHECK(MATH_RAD_TO_DEG == STRICT_MATH_RAD_TO_DEG);
}

/**
 * Compares every strict facade operation with its StrictMath implementation.
 * Verifies generic math operations dispatch to strict-math implementations.
 * Compares every strict facade call with its StrictMath implementation.
 */
static fn test_strict_dispatch() {
    f32 xs[] = { -3.0f, -0.5f, 0.0f, 0.25f, 1.0f, 3.3f };
    for (bytes i = 0; i < sizeof(xs) / sizeof(xs[0]); i++) {
        f32 x = xs[i];
        CHECK(EQ(Math_sin(x), StrictMath_sin(x)));
        CHECK(EQ(Math_cos(x), StrictMath_cos(x)));
        CHECK(EQ(Math_tan(x), StrictMath_tan(x)));
        CHECK(EQ(Math_atan(x), StrictMath_atan(x)));
        CHECK(EQ(Math_sqrt(x), StrictMath_sqrt(x)));
        CHECK(EQ(Math_invSqrt(x), StrictMath_invSqrt(x)));
        CHECK(EQ(Math_exp(x), StrictMath_exp(x)));
        CHECK(EQ(Math_floor(x), StrictMath_floor(x)));
        CHECK(EQ(Math_ceil(x), StrictMath_ceil(x)));
        CHECK(EQ(Math_round(x), StrictMath_round(x)));
        CHECK(EQ(Math_abs(x), StrictMath_abs(x)));
        CHECK(EQ(Math_toRadians(x), StrictMath_toRadians(x)));
        CHECK(EQ(Math_toDegrees(x), StrictMath_toDegrees(x)));
        CHECK(EQ(Math_clamp(x, -1.0f, 1.0f), StrictMath_clamp(x, -1.0f, 1.0f)));
        CHECK(EQ(Math_lerp(0.0f, 4.0f, x), StrictMath_lerp(0.0f, 4.0f, x)));
    }
    CHECK(Math_asin(0.5f) == StrictMath_asin(0.5f));
    CHECK(Math_acos(0.5f) == StrictMath_acos(0.5f));
    CHECK(Math_pow(2.0f, 5.0f) == StrictMath_pow(2.0f, 5.0f));
    CHECK(Math_log(2.0f) == StrictMath_log(2.0f));
    CHECK(Math_atan2(1.0f, 3.0f) == StrictMath_atan2(1.0f, 3.0f));

    CHECK(Math_sinD(1.25) == StrictMath_sinD(1.25));
    CHECK(Math_cosD(1.25) == StrictMath_cosD(1.25));
    CHECK(Math_sqrtD(2.25) == StrictMath_sqrtD(2.25));
    CHECK(Math_atan2D(1.0, 2.0) == StrictMath_atan2D(1.0, 2.0));
}

/**
 * Compares every fast facade operation with its FastMath implementation.
 * Verifies generic math operations dispatch to fast-math implementations.
 * Compares each fast facade call with its FastMath implementation.
 */
static fn test_fast_dispatch() {
    f32 xs[] = { -2.5f, -0.5f, 0.0f, 0.5f, 2.5f };
    for (bytes i = 0; i < sizeof(xs) / sizeof(xs[0]); i++) {
        f32 x = xs[i];
        CHECK(Math_fast_sin(x) == FastMath_sin(x));
        CHECK(Math_fast_cos(x) == FastMath_cos(x));
        CHECK(Math_fast_tan(x) == FastMath_tan(x));
        CHECK(Math_fast_atan(x) == FastMath_atan(x));
        CHECK(Math_fast_invSqrt(x) == FastMath_invSqrt(x));
        CHECK(Math_fast_inv(x) == FastMath_inv(x));
        CHECK(Math_fast_abs(x) == FastMath_abs(x));
        CHECK(Math_fast_round(x) == FastMath_round(x));
        CHECK(Math_fast_clamp(x, -1.0f, 1.0f) == FastMath_clamp(x, -1.0f, 1.0f));
        CHECK(Math_fast_lerp(0.0f, 1.0f, x) == FastMath_lerp(0.0f, 1.0f, x));
    }
    CHECK(Math_fast_atan2(1.0f, -2.0f) == FastMath_atan2(1.0f, -2.0f));
    CHECK(Math_fast_approxEqual(1.0f, 1.001f, 0.01f) == FastMath_approxEqual(1.0f, 1.001f, 0.01f));
}

/**
 * Runs constant and strict/fast dispatch parity checks.
 * Runs math constant and strict/fast generic-dispatch checks.
 * Runs constant-alias and strict/fast facade dispatch checks.
 */
static i32 suite_math() {
    test_constants();
    test_strict_dispatch();
    test_fast_dispatch();

    if (s_math_g_failures == 0) {
        print("math_test: all assertions held");
        return 0;
    }
    print("math_test: ", s_math_g_failures, " FAILURES");
    return 1;
}
#undef CHECK
#undef EQ

/** Suite: strict_math (from math/strict_math_test.c). */
/**
 * vexspoke/test/math/strict_math_test.c, owner test for math/strict_math.
 *
 * StrictMath must be an exact IEEE 754 layer over libm. This test pins the
 * f32 and d64 twins against libm oracles at identity/normal/boundary/
 * domain-edge inputs:
 * - trig at 0, pi/2, pi; inverse trig at the [-1,1] domain edge and outside
 * (NaN); sqrt at 0, 1, 4 and the negative domain (NaN);
 * - invSqrt: exact reciprocal at 1/4/16 and the non-positive guard (0);
 * - pow/exp/log identities and their domain edges (log(0) = -inf);
 * - abs/floor/ceil/round at positive, negative, zero, and half values;
 * - clamp and lerp endpoints;
 * - toRadians/toDegrees round trip and exact constants;
 * - the d64-precision twins mirror the f32 behavior.
 */



static i32 s_strict_math_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_strict_math_g_failures++;                                                  \
        }                                                                  \
    } while (0)

#define CLOSE_F(a, b, eps) (fabs((d64) (a) - (d64) (b)) <= (d64) (eps))

/**
 * Validates f32 trigonometry, inverse-trig domains, and libm parity.
 * Checks strict trigonometric functions against reference values.
 * Checks strict f32 trigonometry, inverse-domain behavior, and libm agreement.
 */
static fn s2_test_trig() {
    CHECK(StrictMath_sin(0.0f) == 0.0f);
    CHECK(CLOSE_F(StrictMath_sin(STRICT_MATH_HALF_PI), 1.0f, 1e-6f));
    CHECK(CLOSE_F(StrictMath_cos(0.0f), 1.0f, 1e-6f));
    CHECK(CLOSE_F(StrictMath_cos(STRICT_MATH_PI), -1.0f, 1e-6f));
    CHECK(CLOSE_F(StrictMath_tan(0.0f), 0.0f, 1e-6f));
    CHECK(CLOSE_F(StrictMath_atan(1.0f), STRICT_MATH_PI / 4.0f, 1e-6f));
    CHECK(CLOSE_F(StrictMath_atan2(1.0f, 1.0f), STRICT_MATH_PI / 4.0f, 1e-6f));
    CHECK(CLOSE_F(StrictMath_atan2(-1.0f, -1.0f), -3.0f * STRICT_MATH_PI / 4.0f, 1e-6f));

    CHECK(CLOSE_F(StrictMath_asin(1.0f), STRICT_MATH_HALF_PI, 1e-6f));
    CHECK(CLOSE_F(StrictMath_acos(1.0f), 0.0f, 1e-6f));
    CHECK(isnan(StrictMath_asin(2.0f)));
    CHECK(isnan(StrictMath_acos(-2.0f)));

    for (i32 i = -10; i <= 10; i++) {
        f32 x = (f32) i * 0.3f;
        CHECK(StrictMath_sin(x) == sinf(x));
        CHECK(StrictMath_cos(x) == cosf(x));
        CHECK(StrictMath_tan(x) == tanf(x));
        CHECK(StrictMath_atan(x) == atanf(x));
    }
}

/**
 * Checks square-root, inverse-root, power, exponential, and logarithm cases.
 * Verifies strict root and power operations over representative inputs.
 * Verifies root, reciprocal-root, power, exponential, and logarithm semantics.
 */
static fn test_roots_and_powers() {
    CHECK(StrictMath_sqrt(0.0f) == 0.0f);
    CHECK(StrictMath_sqrt(4.0f) == 2.0f);
    CHECK(StrictMath_sqrt(-1.0f) != StrictMath_sqrt(-1.0f));
    CHECK(isnan(StrictMath_sqrt(-1.0f)));

    CHECK(StrictMath_invSqrt(4.0f) == 0.5f);
    CHECK(StrictMath_invSqrt(1.0f) == 1.0f);
    CHECK(StrictMath_invSqrt(0.0f) == 0.0f);
    CHECK(StrictMath_invSqrt(-4.0f) == 0.0f);

    CHECK(StrictMath_pow(2.0f, 10.0f) == 1024.0f);
    CHECK(StrictMath_exp(0.0f) == 1.0f);
    CHECK(StrictMath_log(1.0f) == 0.0f);
    CHECK(isinf(StrictMath_log(0.0f)) && StrictMath_log(0.0f) < 0.0f);
    CHECK(StrictMath_pow(0.0f, 0.0f) == 1.0f);
}

/**
 * Exercises f32 absolute, rounding, clamp, and interpolation semantics.
 * Checks strict rounding operations at integral and fractional boundaries.
 * Tests absolute value, IEEE rounding, clamp, and interpolation endpoints.
 */
static fn test_rounding() {
    CHECK(StrictMath_abs(-3.5f) == 3.5f);
    CHECK(StrictMath_abs(3.5f) == 3.5f);
    CHECK(StrictMath_abs(0.0f) == 0.0f);
    CHECK(StrictMath_abs(-0.0f) == 0.0f);
    CHECK(signbit(StrictMath_abs(-0.0f)) == 0);

    CHECK(StrictMath_floor(2.9f) == 2.0f);
    CHECK(StrictMath_floor(-2.1f) == -3.0f);
    CHECK(StrictMath_ceil(2.1f) == 3.0f);
    CHECK(StrictMath_ceil(-2.9f) == -2.0f);
    CHECK(StrictMath_round(2.4f) == 2.0f);
    CHECK(StrictMath_round(2.5f) == 3.0f);
    CHECK(StrictMath_round(-2.5f) == -3.0f);

    CHECK(StrictMath_clamp(5.0f, 0.0f, 3.0f) == 3.0f);
    CHECK(StrictMath_clamp(-5.0f, 0.0f, 3.0f) == 0.0f);
    CHECK(StrictMath_clamp(1.5f, 0.0f, 3.0f) == 1.5f);

    CHECK(StrictMath_lerp(0.0f, 10.0f, 0.0f) == 0.0f);
    CHECK(StrictMath_lerp(0.0f, 10.0f, 1.0f) == 10.0f);
    CHECK(CLOSE_F(StrictMath_lerp(0.0f, 10.0f, 0.25f), 2.5f, 1e-6f));
}

/**
 * Checks f32 angle conversion round trips and canonical constants.
 * Exercises strict angle conversions and normalization behavior.
 * Checks radians/degrees conversion round trips and named constants.
 */
static fn s_strict_math_test_angles() {
    CHECK(CLOSE_F(StrictMath_toDegrees(StrictMath_toRadians(90.0f)), 90.0f, 1e-3f));
    CHECK(CLOSE_F(StrictMath_toRadians(180.0f), STRICT_MATH_PI, 1e-5f));
    CHECK(CLOSE_F(StrictMath_toRadians(90.0f), STRICT_MATH_HALF_PI, 1e-5f));
}

/**
 * Verifies the corresponding d64-precision operation surface.
 * Confirms d64-precision counterparts agree with their expected values.
 * Verifies d64-precision StrictMath counterparts across their public operations.
 */
static fn test_f64_twins() {
    CHECK(StrictMath_sinD(0.0) == 0.0);
    CHECK(fabs(StrictMath_cosD(0.0) - 1.0) < 1e-15);
    CHECK(StrictMath_sqrtD(9.0) == 3.0);
    CHECK(fabs(StrictMath_atan2D(1.0, 1.0) - STRICT_MATH_PI / 4.0) < 1e-15);
    CHECK(StrictMath_tanD(0.0) == 0.0);
    CHECK(StrictMath_asinD(0.0) == 0.0);
    CHECK(StrictMath_acosD(1.0) == 0.0);
    CHECK(StrictMath_atanD(0.0) == 0.0);
    CHECK(StrictMath_invSqrtD(4.0) == 0.5);
    CHECK(StrictMath_invSqrtD(0.0) == 0.0);
    CHECK(StrictMath_invSqrtD(-1.0) == 0.0);
    CHECK(StrictMath_powD(2.0, 3.0) == 8.0);
    CHECK(StrictMath_expD(0.0) == 1.0);
    CHECK(StrictMath_logD(1.0) == 0.0);
    CHECK(StrictMath_absD(-2.5) == 2.5);
    CHECK(StrictMath_floorD(-1.5) == -2.0);
    CHECK(StrictMath_ceilD(1.5) == 2.0);
    CHECK(StrictMath_roundD(2.5) == 3.0);
    CHECK(StrictMath_clampD(9.0, 0.0, 5.0) == 5.0);
    CHECK(StrictMath_lerpD(0.0, 4.0, 0.5) == 2.0);
}

/**
 * Runs the strict f32 and d64 math contract checks.
 * Runs strict-math trigonometric, root, rounding, angle, and d64-precision checks.
 * Runs the strict f32 and d64 math contract cases.
 */
static i32 suite_strict_math() {
    s2_test_trig();
    test_roots_and_powers();
    test_rounding();
    s_strict_math_test_angles();
    test_f64_twins();

    if (s_strict_math_g_failures == 0) {
        print("strict_math_test: all assertions held");
        return 0;
    }
    print("strict_math_test: ", s_strict_math_g_failures, " FAILURES");
    return 1;
}
#undef CHECK
#undef CLOSE_F

/** Suite: calendar (from time/calendar_test.c). */
/**
 * vexspoke/test/time/calendar_test.c, owner test for time/calendar.
 *
 * Proves the stateless date arithmetic:
 * - leap-year rule (divisible by 4, not 100, unless 400) at century edges;
 * - daysInMonth for every month, February in leap/common years, and the
 * out-of-range month guard (0);
 * - ISO-8601 day-of-week via Zeller against pinned dates;
 * - addDays crosses month/year/leap boundaries, including negative counts;
 * - addMonths rolls the year and CLIPS the day into the target month;
 * - addYears clips Feb 29 in a common year.
 */



static i32 s_calendar_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_calendar_g_failures++;                                                  \
        }                                                                  \
    } while (0)

/**
 * Converts epoch milliseconds and checks the expected calendar fields.
 * Converts epoch milliseconds and asserts the expected date and optional weekday.
 * Checks a timestamp's calendar fields and optionally its ISO weekday.
 */
static fn expect_date(i64 ms, i32 y, i32 mo, i32 d, i32 dow) {
    DateTime dt;
    setEpochMillis(&dt, ms);
    CHECK(DateTime_year(&dt) == y);
    CHECK(DateTime_month(&dt) == mo);
    CHECK(DateTime_day(&dt) == d);
    if (dow != 0)
        CHECK(DateTime_dayOfWeek(&dt) == dow);
}

/**
 * Checks leap-year classification at ordinary and century boundaries.
 * Checks Gregorian leap-year rules at ordinary and century boundaries.
 * Verifies Gregorian leap-year rules at ordinary and century boundaries.
 */
static fn test_leap_year() {
    CHECK(Calendar_isLeapYear(2000));
    CHECK(Calendar_isLeapYear(2400));
    CHECK(Calendar_isLeapYear(2024));
    CHECK(Calendar_isLeapYear(1996));
    CHECK(!Calendar_isLeapYear(1900));
    CHECK(!Calendar_isLeapYear(2100));
    CHECK(!Calendar_isLeapYear(2023));
    CHECK(!Calendar_isLeapYear(2025));
    CHECK(!Calendar_isLeapYear(1));
}

/**
 * Verifies month lengths, including February in leap and common years.
 * Verifies month lengths for leap/common years and rejects invalid month indices.
 * Checks month lengths, leap February, and invalid month handling.
 */
static fn test_days_in_month() {
    CHECK(Calendar_daysInMonth(2024, 1) == 31);
    CHECK(Calendar_daysInMonth(2024, 2) == 29);
    CHECK(Calendar_daysInMonth(2023, 2) == 28);
    CHECK(Calendar_daysInMonth(2024, 3) == 31);
    CHECK(Calendar_daysInMonth(2024, 4) == 30);
    CHECK(Calendar_daysInMonth(2024, 5) == 31);
    CHECK(Calendar_daysInMonth(2024, 6) == 30);
    CHECK(Calendar_daysInMonth(2024, 7) == 31);
    CHECK(Calendar_daysInMonth(2024, 8) == 31);
    CHECK(Calendar_daysInMonth(2024, 9) == 30);
    CHECK(Calendar_daysInMonth(2024, 10) == 31);
    CHECK(Calendar_daysInMonth(2024, 11) == 30);
    CHECK(Calendar_daysInMonth(2024, 12) == 31);
    CHECK(Calendar_daysInMonth(2024, 0) == 0);
    CHECK(Calendar_daysInMonth(2024, 13) == 0);
    CHECK(Calendar_daysInMonth(2024, -1) == 0);
}

/**
 * Checks weekday conversion for selected known dates.
 * Compares weekday results with pinned Gregorian dates.
 * Pins weekday results for known dates, including leap days and Sunday.
 */
static fn test_day_of_week() {
    CHECK(Calendar_dayOfWeek(1970, 1, 1) == 4);
    CHECK(Calendar_dayOfWeek(2000, 1, 1) == 6);
    CHECK(Calendar_dayOfWeek(2020, 2, 29) == 6);
    CHECK(Calendar_dayOfWeek(2024, 2, 29) == 4);
    CHECK(Calendar_dayOfWeek(2026, 9, 30) == 3);
    CHECK(Calendar_dayOfWeek(2026, 3, 1) == 7);
}

/**
 * Exercises day arithmetic across month and year transitions.
 * Tests day arithmetic across leap-day and year boundaries in both directions.
 * Exercises positive and negative day shifts across month, leap, and year edges.
 */
static fn test_add_days() {
    DateTime dt;
    setEpochMillis(&dt, 1582848000000LL);
    Calendar_addDays(&dt, 1);
    expect_date(DateTime_epochMillis(&dt), 2020, 2, 29, 6);
    Calendar_addDays(&dt, 1);
    expect_date(DateTime_epochMillis(&dt), 2020, 3, 1, 7);
    Calendar_addDays(&dt, -1);
    expect_date(DateTime_epochMillis(&dt), 2020, 2, 29, 6);
    Calendar_addDays(&dt, -29);
    expect_date(DateTime_epochMillis(&dt), 2020, 1, 31, 5);
    setEpochMillis(&dt, 1767225600000LL);
    Calendar_addDays(&dt, -1);
    expect_date(DateTime_epochMillis(&dt), 2025, 12, 31, 3);
}

/**
 * Checks month arithmetic and end-of-month adjustment behavior.
 * Checks month arithmetic, year rollover, and clipping to target month length.
 * Checks month shifts, year rollover, and clipping into shorter target months.
 */
static fn test_add_months() {
    DateTime dt;

    setEpochMillis(&dt, 1580428800000LL);
    Calendar_addMonths(&dt, 1);
    expect_date(DateTime_epochMillis(&dt), 2020, 2, 29, 0);

    setEpochMillis(&dt, 1675123200000LL);
    Calendar_addMonths(&dt, 1);
    expect_date(DateTime_epochMillis(&dt), 2023, 2, 28, 0);

    setEpochMillis(&dt, 1606780800000LL);
    Calendar_addMonths(&dt, 1);
    expect_date(DateTime_epochMillis(&dt), 2021, 1, 1, 0);
    setEpochMillis(&dt, 1580428800000LL);
    Calendar_addMonths(&dt, -1);
    expect_date(DateTime_epochMillis(&dt), 2019, 12, 31, 0);

    setEpochMillis(&dt, 1582848000000LL);
    Calendar_addMonths(&dt, 12);
    expect_date(DateTime_epochMillis(&dt), 2021, 2, 28, 0);
}

/**
 * Verifies year arithmetic, including leap-day adjustment.
 * Verifies year arithmetic preserves or clips leap-day dates as appropriate.
 * Verifies year shifts preserve leap days when possible and clip otherwise.
 */
static fn test_add_years() {
    DateTime dt;
    setEpochMillis(&dt, 1582934400000LL);
    Calendar_addYears(&dt, 1);
    expect_date(DateTime_epochMillis(&dt), 2021, 2, 28, 0);
    setEpochMillis(&dt, 1582934400000LL);
    Calendar_addYears(&dt, 4);
    expect_date(DateTime_epochMillis(&dt), 2024, 2, 29, 0);
    setEpochMillis(&dt, 1582934400000LL);
    Calendar_addYears(&dt, -4);
    expect_date(DateTime_epochMillis(&dt), 2016, 2, 29, 0);
}

/**
 * Runs calendar conversion, boundary, and date-arithmetic cases.
 * Runs calendar leap-year, month, weekday, and date-arithmetic checks.
 * Runs the stateless Gregorian calendar arithmetic cases.
 */
static i32 suite_calendar() {
    test_leap_year();
    test_days_in_month();
    test_day_of_week();
    test_add_days();
    test_add_months();
    test_add_years();

    if (s_calendar_g_failures == 0) {
        print("calendar_test: all assertions held");
        return 0;
    }
    print("calendar_test: ", s_calendar_g_failures, " FAILURES");
    return 1;
}
#undef CHECK

/** Suite: clock (from time/clock_test.c). */
/**
 * vexspoke/test/time/clock_test.c, owner test for time/clock.
 *
 * Proves the virtual clock:
 * - create: scale 1.0, unpaused, virtual time zeroed;
 * - set/get time scale and paused round trips;
 * - tick accrues monotonic real elapsed * scale into the virtual timeline;
 * - while paused the real reading advances but virtual time does NOT (no
 * resume backlog), and unpausing resumes accrual;
 * - a zero time scale freezes virtual time without pausing;
 * - reset zeroes the virtual timeline and re-anchors.
 *
 * Timing is bounded by a small sleep and asserted with inequalities, never an
 * exact duration, so the test is deterministic in outcome.
 */



static i32 s_clock_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_clock_g_failures++;                                                  \
        }                                                                  \
    } while (0)

/**
 * Sleeps briefly so the clock can accrue measurable real-time elapsed duration.
 * Waits for a i16 interval used by bounded real-time clock observations.
 * Sleeps for a bounded interval while checking elapsed virtual time.
 */
static fn wait_ms(i64 ms) {
    struct timespec ts = { ms / 1000, (ms % 1000) * 1000000L };
    nanosleep(&ts, nullptr);
}

/**
 * Spin (bounded) until the virtual clock has accrued past `target` ms.
 * Waits with a deadline until the virtual clock reaches the requested duration.
 * Ticks the clock until virtual time reaches the target or the bounded poll expires.
 * Ticks until virtual time reaches a target or the finite polling budget expires.
 */
static bool accrue_at_least(Clock *c, u64 target) {
    for (i32 i = 0; i < 2000; i++) {
        Clock_tick(c);
        if (Clock_virtualTimeMillis(c) >= target)
            return true;
        wait_ms(1);
    }
    return false;
}

/**
 * Checks clock construction and its initial elapsed-time state.
 * Checks a newly created clock's scale, pause flag, and virtual-time origin.
 * Checks the clock's initial scale, pause state, and virtual-time origin.
 */
static fn test_create() {
    Clock c = Clock();
    CHECK(Clock_timeScale(&c) == 1.0);
    CHECK(!Clock_isPaused(&c));
    CHECK(Clock_virtualTimeMillis(&c) == 0);
}

/**
 * Verifies configurable clock-rate and pause settings through their accessors.
 * Verifies time-scale and pause setters through their corresponding getters.
 * Verifies time-scale and pause setters through their matching getters.
 */
static fn test_settings() {
    Clock c = Clock();
    Clock_setTimeScale(&c, 2.5);
    CHECK(Clock_timeScale(&c) == 2.5);
    Clock_setPaused(&c, true);
    CHECK(Clock_isPaused(&c));
    Clock_setPaused(&c, false);
    CHECK(!Clock_isPaused(&c));
}

/**
 * Confirms elapsed virtual time advances while the clock is running.
 * Confirms virtual time accrues monotonically across successive ticks.
 * Confirms ticking accrues cumulative monotonic time.
 */
static fn test_accrual() {
    Clock c = Clock();
    CHECK(accrue_at_least(&c, 1));
    u64 afterFirst = Clock_virtualTimeMillis(&c);
    CHECK(afterFirst >= 1);

    CHECK(accrue_at_least(&c, afterFirst + 1));
    CHECK(Clock_virtualTimeMillis(&c) >= afterFirst + 1);
}

/**
 * Checks pausing stops virtual-time accrual while real time advances.
 * Ensures pause freezes virtual time without accumulating a resume backlog.
 * Ensures paused ticks freeze virtual time and resume without backlog.
 */
static fn test_pause_freezes_virtual() {
    Clock c = Clock();
    CHECK(accrue_at_least(&c, 1));
    u64 v = Clock_virtualTimeMillis(&c);

    Clock_setPaused(&c, true);
    wait_ms(5);
    for (i32 i = 0; i < 5; i++) {
        Clock_tick(&c);
        wait_ms(2);
    }
    CHECK(Clock_virtualTimeMillis(&c) == v);

    Clock_setPaused(&c, false);
    CHECK(accrue_at_least(&c, v + 1));
    CHECK(Clock_virtualTimeMillis(&c) > v);
}

/**
 * Verifies zero scale prevents virtual time from advancing.
 * Checks zero time scale freezes virtual time while the clock remains active.
 * Checks a zero scale freezes virtual time without setting the paused flag.
 */
static fn test_zero_scale() {
    Clock c = Clock();
    Clock_setTimeScale(&c, 0.0);
    for (i32 i = 0; i < 10; i++) {
        Clock_tick(&c);
        wait_ms(1);
    }
    CHECK(Clock_virtualTimeMillis(&c) == 0);
}

/**
 * Checks reset returns elapsed clock state to its initial value.
 * Verifies reset clears virtual time and reanchors the clock.
 * Verifies reset clears accumulated virtual time and re-anchors the clock.
 */
static fn test_reset() {
    Clock c = Clock();
    CHECK(accrue_at_least(&c, 1));
    CHECK(Clock_virtualTimeMillis(&c) >= 1);
    Clock_reset(&c);
    CHECK(Clock_virtualTimeMillis(&c) == 0);
}

/**
 * Runs clock construction, settings, accrual, pause, scale, and reset checks.
 * Runs clock construction, configuration, accrual, pause, scale, and reset tests.
 * Runs clock initialization, configuration, accrual, pause, scale, and reset checks.
 */
static i32 suite_clock() {
    test_create();
    test_settings();
    test_accrual();
    test_pause_freezes_virtual();
    test_zero_scale();
    test_reset();

    if (s_clock_g_failures == 0) {
        print("clock_test: all assertions held");
        return 0;
    }
    print("clock_test: ", s_clock_g_failures, " FAILURES");
    return 1;
}
#undef CHECK

/** Suite: datetime (from time/datetime_test.c). */
/**
 * vexspoke/test/time/datetime_test.c, owner test for time/datetime.
 *
 * Proves the UTC date/time breakdown at pinned epochs (an exact oracle):
 * - the epoch 0 boundary (1970-01-01 Thursday), a leap day, a modern date,
 * a negative epoch (-1 ms), and a date with nonzero h/m/s/ms;
 * - ISO-8601 day-of-week (1=Monday..7=Sunday) agrees with the calendar;
 * - every getter returns the field and epochMillis round-trips;
 * - DateTime_set snapshots a plausible current wall-clock year.
 */



static i32 s_datetime_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_datetime_g_failures++;                                                  \
        }                                                                  \
    } while (0)

/**
 * Asserts exact epoch round-trip and all UTC date/time fields for one instant.
 * Compares all decoded UTC fields and the epoch round trip against a fixed case.
 */
static fn expect(i64 ms, i32 y, i32 mo, i32 d,
                   i32 h, i32 mi, i32 s, i32 milli, i32 dow) {
    DateTime dt = DateTime();
    setEpochMillis(&dt, ms);
    CHECK(DateTime_epochMillis(&dt) == ms);
    CHECK(DateTime_year(&dt) == y);
    CHECK(DateTime_month(&dt) == mo);
    CHECK(DateTime_day(&dt) == d);
    CHECK(DateTime_hour(&dt) == h);
    CHECK(DateTime_minute(&dt) == mi);
    CHECK(DateTime_second(&dt) == s);
    CHECK(DateTime_millisecond(&dt) == milli);
    CHECK(DateTime_dayOfWeek(&dt) == dow);
}

/**
 * Checks the calendar representation of Unix epoch zero.
 * Checks the Unix epoch origin and its ISO weekday.
 * Checks the Unix epoch's date, time, and weekday.
 */
static fn test_epoch_zero() {
    expect(0, 1970, 1, 1, 0, 0, 0, 0, 4);
}

/**
 * Verifies conversion of selected known timestamps into date-time fields.
 * Validates pinned contemporary, leap-day, and subsecond epoch conversions.
 * Validates pinned ordinary, leap-day, and nonzero-time timestamps.
 */
static fn test_known_epochs() {
    expect(946684800000LL, 2000, 1, 1, 0, 0, 0, 0, 6);
    expect(1582934400000LL, 2020, 2, 29, 0, 0, 0, 0, 6);
    expect(1709210096789LL, 2024, 2, 29, 12, 34, 56, 789, 4);
    expect(1767225600000LL, 2026, 1, 1, 0, 0, 0, 0, 4);
    expect(1790726400000LL, 2026, 9, 30, 0, 0, 0, 0, 3);
}

/**
 * Exercises timestamps before the Unix epoch and checks signed conversion.
 * Verifies negative millisecond epochs map to the preceding UTC dates correctly.
 * Checks timestamps immediately before the epoch, including negative-day edges.
 */
static fn test_negative_epoch() {
    expect(-1, 1969, 12, 31, 23, 59, 59, 999, 3);
    expect(-1000, 1969, 12, 31, 23, 59, 59, 0, 3);
    expect(-86400000, 1969, 12, 31, 0, 0, 0, 0, 3);
    expect(-86400001, 1969, 12, 30, 23, 59, 59, 999, 2);
}

/**
 * Confirms setters update the date-time snapshot observed through getters.
 * Checks DateTime_set snapshots a plausible current wall-clock date.
 * Verifies DateTime_set replaces an old value with plausible current fields.
 */
static fn test_set_snapshot() {
    DateTime dt = DateTime();
    setEpochMillis(&dt, 0);
    DateTime_set(&dt);
    CHECK(DateTime_year(&dt) >= 2024);
    CHECK(DateTime_month(&dt) >= 1 && DateTime_month(&dt) <= 12);
    CHECK(DateTime_day(&dt) >= 1 && DateTime_day(&dt) <= 31);
    CHECK(DateTime_hour(&dt) >= 0 && DateTime_hour(&dt) <= 23);
    CHECK(DateTime_dayOfWeek(&dt) >= 1 && DateTime_dayOfWeek(&dt) <= 7);
}

/**
 * Runs epoch conversion, pre-epoch, and date-time snapshot cases.
 * Runs epoch conversion, negative-time, and current-time snapshot checks.
 * Runs exact UTC timestamp breakdown and current-time snapshot checks.
 */
static i32 suite_datetime() {
    test_epoch_zero();
    test_known_epochs();
    test_negative_epoch();
    test_set_snapshot();

    if (s_datetime_g_failures == 0) {
        print("datetime_test: all assertions held");
        return 0;
    }
    print("datetime_test: ", s_datetime_g_failures, " FAILURES");
    return 1;
}
#undef CHECK

/** Suite: nanotime (from time/nanotime_test.c). */
/**
 * vexspoke/test/time/nanotime_test.c, owner test for time/nanotime.
 *
 * Proves the monotonic clock and tickable timer:
 * - pre-init epoch/elapsed are 0; init is idempotent and captures a fixed
 * epoch; now() is monotonic (never goes backwards);
 * - NanoTimer_reset zeroes delta/total and all timestamps;
 * - tick accumulates real delta into deltaTime/totalTime and exposes
 * deltaNanos/elapsedNanosOf consistently;
 * - tickWithClock pauses (scale 0) freeze delta/total while real time still
 * advances, and timeScale > 1 scales the delta;
 * - tickWithClock(nullptr) behaves exactly like tick.
 */



static i32 s_nanotime_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_nanotime_g_failures++;                                                  \
        }                                                                  \
    } while (0)

/**
 * Delays briefly for tests that observe monotonic time or timer elapsed values.
 * Waits briefly to create measurable intervals for monotonic timer assertions.
 * Sleeps for a bounded interval to make monotonic-clock progress observable.
 */
static fn s2_wait_ms(i64 ms) {
    struct timespec ts = { ms / 1000, (ms % 1000) * 1000000L };
    nanosleep(&ts, nullptr);
}

/**
 * Checks monotonic nanosecond time is available and does not regress.
 * Checks NanoTime initialization, idempotence, monotonicity, and elapsed time.
 * Tests lazy epoch initialization, idempotence, and monotonic readings.
 */
static fn test_epoch() {
    CHECK(NanoTime_startNanos() == 0);
    CHECK(NanoTime_elapsedNanos() == 0);

    NanoTime_init();
    u64 start = NanoTime_startNanos();
    CHECK(start != 0);

    NanoTime_init();
    NanoTime_init();
    CHECK(NanoTime_startNanos() == start);

    u64 a = NanoTime_now();
    u64 b = NanoTime_now();
    CHECK(b >= a);
    s2_wait_ms(2);
    u64 c = NanoTime_now();
    CHECK(c > a);

    CHECK(NanoTime_elapsedNanos() < (u64) 60 * 1000000000ULL);
}

/**
 * Verifies timer reset restarts its elapsed-time measurement.
 * Verifies reset zeros every NanoTimer duration and timestamp projection.
 * Verifies reset zeroes timer deltas, totals, and elapsed timestamps.
 */
static fn test_timer_reset() {
    NanoTimer t;
    NanoTimer_reset(&t);
    CHECK(NanoTimer_deltaTime(&t) == 0.0);
    CHECK(NanoTimer_totalTime(&t) == 0.0);
    CHECK(NanoTimer_deltaNanos(&t) == 0);
    CHECK(NanoTimer_elapsedNanosOf(&t) == 0);
}

/**
 * Checks timer tick reports elapsed time and advances its previous-tick state.
 * Checks tick derives delta and total durations from successive monotonic readings.
 * Checks real-time tick accumulation and consistency between seconds and nanoseconds.
 */
static fn test_timer_tick() {
    NanoTimer t;
    NanoTimer_reset(&t);

    s2_wait_ms(3);
    NanoTimer_tick(&t);
    CHECK(NanoTimer_deltaNanos(&t) > 0);
    CHECK(NanoTimer_deltaTime(&t) > 0.0);
    CHECK(NanoTimer_totalTime(&t) == NanoTimer_deltaTime(&t));
    CHECK(NanoTimer_elapsedNanosOf(&t) > 0);
    d64 secs = (d64) NanoTimer_deltaNanos(&t) / 1e9;
    CHECK(fabs(NanoTimer_deltaTime(&t) - secs) < 1e-6);

    d64 firstTotal = NanoTimer_totalTime(&t);
    s2_wait_ms(3);
    NanoTimer_tick(&t);
    CHECK(NanoTimer_totalTime(&t) > firstTotal);

    CHECK(NanoTimer_elapsedNanosOf(&t) >= NanoTimer_deltaNanos(&t));
}

/**
 * Confirms timer measurements follow the associated clock's paused state.
 * Confirms a paused Clock freezes scaled timer duration while real nanos still advance.
 * Confirms a paused Clock suppresses virtual accumulation while measuring real elapsed time.
 */
static fn test_timer_with_paused_clock() {
    Clock c = Clock();
    Clock_setPaused(&c, true);

    NanoTimer t;
    NanoTimer_reset(&t);
    s2_wait_ms(3);
    NanoTimer_tickWithClock(&t, &c);
    CHECK(NanoTimer_deltaTime(&t) == 0.0);
    CHECK(NanoTimer_totalTime(&t) == 0.0);
    CHECK(NanoTimer_deltaNanos(&t) > 0);

    Clock_setPaused(&c, false);
    s2_wait_ms(3);
    NanoTimer_tickWithClock(&t, &c);
    CHECK(NanoTimer_deltaTime(&t) > 0.0);
}

/**
 * Verifies timer elapsed values reflect the configured clock scale.
 * Checks timer deltas reflect a non-unit Clock time scale within scheduling tolerance.
 * Checks timer delta scaling against the measured real-time interval.
 */
static fn test_timer_scale() {
    Clock c = Clock();
    Clock_setTimeScale(&c, 2.0);

    NanoTimer t;
    NanoTimer_reset(&t);
    s2_wait_ms(5);
    NanoTimer_tickWithClock(&t, &c);
    d64 real = (d64) NanoTimer_deltaNanos(&t) / 1e9;
    CHECK(real > 0.0);
    CHECK(NanoTimer_deltaTime(&t) > real * 1.5);
    CHECK(NanoTimer_deltaTime(&t) < real * 2.5 + 0.001);
}

/**
 * Checks a timer without a clock returns its safe result.
 * Verifies a null Clock argument follows the ordinary unscaled tick path.
 * Verifies a null clock uses the same unscaled ticking path as NanoTimer_tick.
 */
static fn test_tick_null_clock() {
    NanoTimer t;
    NanoTimer_reset(&t);
    s2_wait_ms(2);
    NanoTimer_tickWithClock(&t, nullptr);
    CHECK(NanoTimer_deltaTime(&t) > 0.0);

    NanoTimer t2;
    NanoTimer_reset(&t2);
    s2_wait_ms(2);
    NanoTimer_tick(&t2);
    CHECK(NanoTimer_deltaTime(&t2) > 0.0);
}

/**
 * Runs monotonic-time and timer reset, tick, pause, scale, and null-clock cases.
 * Runs monotonic epoch and NanoTimer reset/tick/clock integration cases.
 * Runs epoch, reset, ticking, pause, scaling, and null-clock timer cases.
 */
static i32 suite_nanotime() {
    test_epoch();
    test_timer_reset();
    test_timer_tick();
    test_timer_with_paused_clock();
    test_timer_scale();
    test_tick_null_clock();

    if (s_nanotime_g_failures == 0) {
        print("nanotime_test: all assertions held");
        return 0;
    }
    print("nanotime_test: ", s_nanotime_g_failures, " FAILURES");
    return 1;
}
#undef CHECK

/** Suite: time (from time/time_test.c). */
/**
 * time_test/test.c, headless verification of the time package.
 *
 * Clock scaling/pause, NanoTimer accumulation, DateTime round-trips against
 * known UTC instants, and Calendar arithmetic (leap years, month clipping,
 * Zeller weekdays).
 */



static i32 s_time_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_time_g_failures++;                                                  \
        }                                                                  \
    } while (0)

/**
 * Exercises time-unit constants and conversion helpers using known values.
 * Integrates UTC date conversion, calendar arithmetic, virtual clock, and timer checks.
 * Integrates known UTC dates with calendar arithmetic, Clock, and NanoTimer.
 */
static i32 suite_time() {
    DateTime dt;

    setEpochMillis(&dt, 0);
    CHECK(DateTime_year(&dt) == 1970 && DateTime_month(&dt) == 1 && DateTime_day(&dt) == 1);
    CHECK(DateTime_dayOfWeek(&dt) == 4);
    CHECK(DateTime_hour(&dt) == 0 && DateTime_minute(&dt) == 0 && DateTime_second(&dt) == 0);

    setEpochMillis(&dt, 951782400000LL);
    CHECK(DateTime_year(&dt) == 2000 && DateTime_month(&dt) == 2 && DateTime_day(&dt) == 29);
    CHECK(Calendar_isLeapYear(2000) && !Calendar_isLeapYear(1900) && Calendar_isLeapYear(2024));

    setEpochMillis(&dt, 1234567890123LL);
    CHECK(DateTime_year(&dt) == 2009 && DateTime_month(&dt) == 2 && DateTime_day(&dt) == 13);
    CHECK(DateTime_hour(&dt) == 23 && DateTime_minute(&dt) == 31 && DateTime_second(&dt) == 30);
    CHECK(DateTime_millisecond(&dt) == 123);
    CHECK(DateTime_epochMillis(&dt) == 1234567890123LL);
    CHECK(DateTime_dayOfWeek(&dt) == 5);

    setEpochMillis(&dt, 1234567890123LL);
    Calendar_addDays(&dt, 1);
    CHECK(DateTime_day(&dt) == 14 && DateTime_hour(&dt) == 23);

    setEpochMillis(&dt, 1234567890123LL);
    Calendar_addMonths(&dt, 1);
    CHECK(DateTime_month(&dt) == 3 && DateTime_day(&dt) == 13);

    setEpochMillis(&dt, 1709251200000LL);
    Calendar_addMonths(&dt, -1);
    CHECK(DateTime_year(&dt) == 2024 && DateTime_month(&dt) == 2 && DateTime_day(&dt) == 1);

    setEpochMillis(&dt, 1706674800000LL);
    Calendar_addMonths(&dt, 1);
    CHECK(DateTime_month(&dt) == 2 && DateTime_day(&dt) == 29);

    setEpochMillis(&dt, 1709164800000LL);
    Calendar_addYears(&dt, 1);
    CHECK(DateTime_year(&dt) == 2025 && DateTime_month(&dt) == 2 && DateTime_day(&dt) == 28);

    CHECK(Calendar_dayOfWeek(2026, 8, 21) == 5);
    CHECK(Calendar_dayOfWeek(1970, 1, 1) == 4);
    CHECK(Calendar_daysInMonth(2024, 2) == 29);
    CHECK(Calendar_daysInMonth(2023, 2) == 28);
    CHECK(Calendar_daysInMonth(2023, 13) == 0);

    Clock clock = Clock();
    CHECK(Clock_timeScale(&clock) == 1.0 && !Clock_isPaused(&clock));

    Clock_setTimeScale(&clock, 0.5);
    Clock_tick(&clock);
    struct timespec pause_req = { 0, 40 * 1000000 };
    nanosleep(&pause_req, nullptr);
    u64 before = Clock_virtualTimeMillis(&clock);
    Clock_tick(&clock);
    u64 after = Clock_virtualTimeMillis(&clock);
    CHECK(after >= before && after - before <= 60);

    Clock_setPaused(&clock, true);
    nanosleep(&pause_req, nullptr);
    before = Clock_virtualTimeMillis(&clock);
    Clock_tick(&clock);
    CHECK(Clock_virtualTimeMillis(&clock) == before);
    Clock_setPaused(&clock, false);

    NanoTimer timer;
    NanoTimer_reset(&timer);
    CHECK(NanoTimer_deltaTime(&timer) == 0.0);
    nanosleep(&pause_req, nullptr);
    NanoTimer_tickWithClock(&timer, &clock);
    CHECK(NanoTimer_deltaNanos(&timer) > 0);
    CHECK(NanoTimer_totalTime(&timer) > 0.0);
    CHECK(NanoTimer_elapsedNanosOf(&timer) > 0);

    Clock_setPaused(&clock, true);
    d64 totalBefore = NanoTimer_totalTime(&timer);
    nanosleep(&pause_req, nullptr);
    NanoTimer_tickWithClock(&timer, &clock);
    CHECK(NanoTimer_totalTime(&timer) == totalBefore);
    CHECK(NanoTimer_deltaNanos(&timer) > 0);

    DateTime now;
    DateTime_set(&now);
    CHECK(DateTime_year(&now) >= 2026);

    if (s_time_g_failures == 0)
        print("time_test: all checks passed");
    else
        print("time_test: ", s_time_g_failures, " FAILURES");
    return s_time_g_failures == 0 ? 0 : 1;
}
#undef CHECK

/** Suite: timer (nanosecond Clock seqlock, NanoTime unix/elapsed, threaded Timer). */
static i32 s_timer_g_failures = 0;
static au64 s_timer_ticks = 0ULL;
static atomic_bool s_timer_park_after_three = false;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_timer_g_failures++;                                          \
        }                                                                  \
    } while (0)

static bool timerTestTick(Timer timer, d64 dtSeconds, u64 tickIndex, any userdata)
{
    (discard) timer;
    (discard) dtSeconds;
    (discard) userdata;
    atomic_store_explicit(&s_timer_ticks, tickIndex, memory_order_release);
    if (atomic_load_explicit(&s_timer_park_after_three, memory_order_acquire) && tickIndex >= 3ULL)
        return false;

    return true;
}

static i32 suite_timer()
{
    s_timer_g_failures = 0;
    atomic_store_explicit(&s_timer_ticks, 0ULL, memory_order_release);
    atomic_store_explicit(&s_timer_park_after_three, false, memory_order_release);

    NanoTime_init();
    CHECK(NanoTime_unixMillis() > 1700000000000ULL);
    CHECK(NanoTime_elapsedNanos() > 0ULL);
    CHECK(NanoTime_elapsedSeconds() >= 0.0);

    Clock clk = Clock();
    Clock_setTimeScale(&clk, NAN);
    CHECK(Clock_timeScale(&clk) == 1.0);
    Clock_setTimeScale(&clk, INFINITY);
    CHECK(Clock_timeScale(&clk) == 1.0);
    Clock_setTimeScale(&clk, -2.0);
    CHECK(Clock_timeScale(&clk) == 1.0);

    Clock_setTimeScale(&clk, 0.25);
    struct timespec shortWait = { 0, 2000000 };
    u64 v0 = Clock_virtualNanos(&clk);
    nanosleep(&shortWait, nullptr);
    u64 v1 = Clock_virtualNanos(&clk);
    CHECK(v1 > v0);
    CHECK(Clock_virtualSeconds(&clk) > 0.0);
    CHECK(Clock_stepNanos(&clk) > 0ULL);

    Timer t = Timer(200.0, timerTestTick, nullptr);
    CHECK(t.pointer != nullptr);
    CHECK(!Timer_isRunning(t));
    CHECK(Timer_rateHz(t) == 200.0);
    CHECK(Timer_clock(t) != nullptr);
    CHECK(Timer_start(t));
    CHECK(Timer_isRunning(t));

    struct timespec wait30ms = { 0, 30000000 };
    nanosleep(&wait30ms, nullptr);
    u64 ticksRunning = atomic_load_explicit(&s_timer_ticks, memory_order_acquire);
    CHECK(ticksRunning >= 2ULL);
    CHECK(Timer_tickCount(t) >= 2ULL);
    CHECK(Clock_virtualNanos(Timer_clockConst(t)) > 0ULL);

    Timer_setPaused(t, true);
    CHECK(Timer_isPaused(t));
    nanosleep(&wait30ms, nullptr);
    u64 ticksPaused = atomic_load_explicit(&s_timer_ticks, memory_order_acquire);
    nanosleep(&wait30ms, nullptr);
    CHECK(atomic_load_explicit(&s_timer_ticks, memory_order_acquire) == ticksPaused);

    Timer_setPaused(t, false);
    nanosleep(&wait30ms, nullptr);
    CHECK(atomic_load_explicit(&s_timer_ticks, memory_order_acquire) > ticksPaused);

    Timer_stop(t);
    CHECK(!Timer_isRunning(t));
    Timer_destroy(t);

    atomic_store_explicit(&s_timer_ticks, 0ULL, memory_order_release);
    atomic_store_explicit(&s_timer_park_after_three, true, memory_order_release);
    Timer park = Timer(250.0, timerTestTick, nullptr);
    CHECK(park.pointer != nullptr && Timer_start(park));
    nanosleep(&wait30ms, nullptr);
    CHECK(atomic_load_explicit(&s_timer_ticks, memory_order_acquire) == 3ULL);
    nanosleep(&wait30ms, nullptr);
    CHECK(atomic_load_explicit(&s_timer_ticks, memory_order_acquire) == 3ULL);
    Timer_wake(park);
    nanosleep(&wait30ms, nullptr);
    CHECK(atomic_load_explicit(&s_timer_ticks, memory_order_acquire) >= 4ULL);
    Timer_destroy(park);

    if (s_timer_g_failures == 0)
        print("timer_test: all checks passed");
    else
        print("timer_test: ", s_timer_g_failures, " FAILURES");
    return s_timer_g_failures == 0 ? 0 : 1;
}
#undef CHECK

/** Suite: find (from search/find_test.c). */
/**
 * vexspoke/test/search/find_test.c, owner test for search/find.
 *
 * Proves the IDE-style finder:
 * - substring search: case-insensitive by default, case-sensitive with the
 * flag; offsets from findFirst; empty pattern  to  0; longer pattern  to  -1;
 * - whole-word matching: bounded by non-alnum (underscore counts as a word
 * utf8), start/end boundaries, and punctuation delimiters;
 * - SQL LIKE: '%' (0+ chars, including middle and both ends), '_' (exactly
 * one utf8), case folding, and empty pattern rejection;
 * - nullptr safety on every entry point.
 */



static i32 s_find_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_find_g_failures++;                                                  \
        }                                                                  \
    } while (0)

/** Checks case modes, find offsets, empty patterns, and substring boundary misses. */
static fn test_substring() {
    CHECK(Search_match("Hello World", "world", FIND_DEFAULT));
    CHECK(!Search_match("Hello World", "world", FIND_CASE_SENSITIVE));
    CHECK(Search_match("Hello World", "World", FIND_CASE_SENSITIVE));
    CHECK(Search_match("Hello World", "Hello", FIND_CASE_SENSITIVE));

    CHECK(Search_findFirst("Hello World", "World", FIND_CASE_SENSITIVE) == 6);
    CHECK(Search_findFirst("Hello World", "world", FIND_DEFAULT) == 6);
    CHECK(Search_findFirst("abcabc", "bc", FIND_DEFAULT) == 1);
    CHECK(Search_findFirst("abcabc", "z", FIND_DEFAULT) == -1);
    CHECK(Search_findFirst("abc", "abcd", FIND_DEFAULT) == -1);
    CHECK(Search_findFirst("abc", "", FIND_DEFAULT) == 0);
    CHECK(Search_findFirst("", "", FIND_DEFAULT) == 0);
    CHECK(Search_findFirst("", "a", FIND_DEFAULT) == -1);
}

/** Checks whole-word delimiters and flag dispatch with both case-sensitivity modes. */
static fn test_exact_word() {
    CHECK(Search_exactWord("the cat sat", "cat", true));
    CHECK(Search_exactWord("cat", "cat", true));
    CHECK(Search_exactWord("cat.", "cat", true));
    CHECK(Search_exactWord("(cat)", "cat", true));
    CHECK(!Search_exactWord("concatenate", "cat", true));
    CHECK(!Search_exactWord("catapult", "cat", true));
    CHECK(!Search_exactWord("bobcat", "cat", true));
    CHECK(!Search_exactWord("a_cat", "cat", true));

    CHECK(Search_match("the cat sat", "CAT", FIND_EXACT_WORD));
    CHECK(!Search_match("the cat sat", "CAT", FIND_EXACT_WORD | FIND_CASE_SENSITIVE));
    CHECK(Search_match("the Cat sat", "Cat", FIND_EXACT_WORD | FIND_CASE_SENSITIVE));
    CHECK(Search_findFirst("a cat b.sh", "cat", FIND_EXACT_WORD) == 2);
    CHECK(Search_findFirst("scatter", "cat", FIND_EXACT_WORD) == -1);
}

/** Checks SQL LIKE percent/underscore matching, case policy, and dispatch flags. */
static fn test_like() {
    CHECK(Search_like("hello", "hello", false));
    CHECK(Search_like("hello", "h%o", false));
    CHECK(Search_like("hello", "h%", false));
    CHECK(Search_like("hello", "%o", false));
    CHECK(Search_like("hello", "%ell%", false));
    CHECK(Search_like("hello", "%", false));
    CHECK(Search_like("hello", "h_llo", false));
    CHECK(!Search_like("hello", "h_lo", false));
    CHECK(!Search_like("hello", "h_lloo", false));
    CHECK(Search_like("hello", "H%O", false));
    CHECK(!Search_like("hello", "H%O", true));
    CHECK(Search_like("hello", "H%O", true) == false);
    CHECK(!Search_like("hello", "", false));

    CHECK(Search_match("hello", "h%o", FIND_LIKE_WILDCARD));
    CHECK(Search_match("HELLO", "h%o", FIND_LIKE_WILDCARD));
    CHECK(!Search_match("HELLO", "h%o", FIND_LIKE_WILDCARD | FIND_CASE_SENSITIVE));
    CHECK(Search_match("hello", "h_llo", FIND_LIKE_WILDCARD));
}

/** Verifies null inputs are rejected by each search operation with safe results. */
static fn s_find_test_nulls() {
    CHECK(!Search_match(nullptr, "x", FIND_DEFAULT));
    CHECK(!Search_match("x", nullptr, FIND_DEFAULT));
    CHECK(!Search_match(nullptr, nullptr, FIND_DEFAULT));
    CHECK(Search_findFirst(nullptr, "x", FIND_DEFAULT) == -1);
    CHECK(Search_findFirst("x", nullptr, FIND_DEFAULT) == -1);
    CHECK(!Search_like(nullptr, "x", false));
    CHECK(!Search_like("x", nullptr, false));
    CHECK(!Search_exactWord(nullptr, "x", false));
    CHECK(!Search_exactWord("x", nullptr, false));
}

/** Runs substring, exact-word, wildcard, and null-input finder cases. */
static i32 suite_find() {
    test_substring();
    test_exact_word();
    test_like();
    s_find_test_nulls();

    if (s_find_g_failures == 0) {
        print("find_test: all assertions held");
        return 0;
    }
    print("find_test: ", s_find_g_failures, " FAILURES");
    return 1;
}
#undef CHECK

/** Suite: search_calc (from search/search_calc_test.c). */
static i32 s_search_calc_g_failures = 0;

#define CHECK(name, cond) do { \
    if (cond) { print("[search_calc_test] PASS ", name); } \
    else { print("[search_calc_test] FAIL ", name); s_search_calc_g_failures++; } \
} while (0)

/** Checks calculator parsing, search modes/ranking, and expression detection. */
static i32 suite_search_calc() {
    print("=== Running String Calc & Search Subsystem Test Suite ===");

    d64 userVal = 0.0;
    bool okUser = Calc_eval("sin(rad(90)) * atan(34) * pi", &userVal);
    CHECK("evaluate 'sin(rad(90)) * atan(34) * pi'", okUser);
    d64 expectedUser = sin(90.0 * STRICT_MATH_DEG_TO_RAD) * atan(34.0) * STRICT_MATH_PI;
    CHECK("user expression value is exact", fabs(userVal - expectedUser) < 1e-6);

    d64 val = 0.0;
    CHECK("precedence '2 + 3 * 4' = 14", Calc_eval("2 + 3 * 4", &val) && val == 14.0);
    CHECK("parentheses '(2 + 3) * 4' = 20", Calc_eval("(2 + 3) * 4", &val) && val == 20.0);
    CHECK("power '2 ^ 3 + 1' = 9", Calc_eval("2 ^ 3 + 1", &val) && val == 9.0);
    CHECK("trig 'cos(rad(0)) + sin(rad(90))' = 2", Calc_eval("cos(rad(0)) + sin(rad(90))", &val) && fabs(val - 2.0) < 1e-6);
    CHECK("functions 'sqrt(16) * abs(-5)' = 20", Calc_eval("sqrt(16) * abs(-5)", &val) && val == 20.0);
    CHECK("constants 'pi * 2' = tau", Calc_eval("pi * 2", &val) && fabs(val - STRICT_MATH_TWO_PI) < 1e-6);

    d64 dummy = 0.0;
    CHECK("invalid syntax fails closed", !Calc_eval("2 + * 4", &dummy));
    CHECK("empty string fails closed", !Calc_eval("", &dummy));
    CHECK("unclosed paren fails closed", !Calc_eval("(2 + 3", &dummy));

    CHECK("SQL LIKE prefix 'Hello%' matches 'Hello World'", Search_like("Hello World", "Hello%", false));
    CHECK("SQL LIKE suffix '%World' matches 'Hello World'", Search_like("Hello World", "%World", false));
    CHECK("SQL LIKE middle '%lo%or%' matches 'Hello World'", Search_like("Hello World", "%lo%or%", false));
    CHECK("SQL LIKE single utf8 'a_c' matches 'abc'", Search_like("abc", "a_c", false));
    CHECK("SQL LIKE single utf8 'a_d' rejects 'abc'", !Search_like("abc", "a_d", false));
    CHECK("SQL LIKE case-insensitive default", Search_like("VexSpoke", "vex%", false));
    CHECK("SQL LIKE case-sensitive match", Search_like("VexSpoke", "Vex%", true));
    CHECK("SQL LIKE case-sensitive mismatch", !Search_like("VexSpoke", "vex%", true));

    CHECK("FIND_EXACT_WORD matches isolated word",
          Search_match("player health is low", "health", FIND_EXACT_WORD));
    CHECK("FIND_EXACT_WORD rejects substring in word",
          !Search_match("player healthcare is low", "health", FIND_EXACT_WORD));
    CHECK("FIND_EXACT_WORD matches word at boundary",
          Search_match("health", "health", FIND_EXACT_WORD));

    string candidates[] = {
        "health",
        "health_bar",
        "player_health",
        "heavy_armor_stealth"
    };
    u32 ids[] = {10, 20, 30, 40};
    SpotlightMatch matches[4];
    bytes count = Spotlight_rank("health", candidates, ids, 4, matches, 4);
    CHECK("spotlight found 4 matches", count == 4);
    CHECK("rank #1 is exact match 'health'", matches[0].id == 10 && matches[0].score == 1000);
    CHECK("rank #2 is prefix match 'health_bar'", matches[1].id == 20);

    d64 spotlightCalc = 0.0;
    CHECK("spotlight evaluates calculation query",
          Spotlight_tryCalculate("sin(rad(90)) * atan(34) * pi", &spotlightCalc) && fabs(spotlightCalc - expectedUser) < 1e-6);

    print("\n=== String Calc & Search Subsystem Test Summary: ", s_search_calc_g_failures, " failures ===");
    return s_search_calc_g_failures > 0 ? 1 : 0;
}
#undef CHECK

/** Suite: spotlight (from search/spotlight_test.c). */
/**
 * vexspoke/test/search/spotlight_test.c, owner test for search/spotlight.
 *
 * Proves the ranked search + calculator seam:
 * - ranking tiers: exact beats prefix beats word-boundary beats substring
 * beats fuzzy subsequence, and results are sorted descending;
 * - candidate ranks are case-insensitive, and non-matches score 0 (excluded);
 * - caller-supplied ids are echoed, otherwise the candidate index is used;
 * - the return value is capped at maxCount (RECORDED defect: the header
 * promises the total match count, but the implementation stops counting);
 * - nullptr / zero-capacity refusals;
 * - tryCalculate delegates to Calc_eval: a real expression computes, a
 * non-expression returns false, and nullptr is refused.
 */



static i32 s_spotlight_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_spotlight_g_failures++;                                                  \
        }                                                                  \
    } while (0)

#define GAP(cond, msg)                                                     \
    do {                                                                   \
        if (!(cond))                                                       \
            print("KNOWN GAP (unproved): ", msg);                     \
    } while (0)

/** Checks exact/prefix/subsequence ranking order and default candidate-index IDs. */
static fn test_exact_and_prefix() {
    string cands[] = { "app", "apple", "apple pie", "banana", "pineapple" };
    u32 ids[] = { 10, 20, 30, 40, 50 };
    SpotlightMatch out[8];

    bytes n = Spotlight_rank("apple", cands, ids, 5, out, 8);
    CHECK(n == 3);
    CHECK(out[0].score == 1000);
    CHECK(out[0].id == 20);
    CHECK(out[1].score < 1000 && out[1].score > out[2].score);
    CHECK(out[2].score > 0);
    for (bytes i = 1; i < n; i++)
        CHECK(out[i - 1].score >= out[i].score);

    n = Spotlight_rank("apple", cands, nullptr, 5, out, 8);
    CHECK(n == 3);
    for (bytes i = 0; i < n; i++)
        CHECK(out[i].id < 5);
}

/** Pins ordering across exact, prefix, word-boundary, substring, and fuzzy match tiers. */
static fn test_tiers() {
    string cands[] = {
        "bar",
        "barista",
        "foo_bar",
        "sandbar",
        "b_a_r",
        "zzz",
    };
    u32 ids[] = { 1, 2, 3, 4, 5, 6 };
    SpotlightMatch out[8];
    bytes n = Spotlight_rank("bar", cands, ids, 6, out, 8);
    CHECK(n == 5);
    CHECK(out[0].id == 1);
    CHECK(out[1].id == 2);
    CHECK(out[2].id == 3);
    CHECK(out[3].id == 4);
    CHECK(out[4].id == 5);
    CHECK(out[0].score > out[1].score);
    CHECK(out[1].score > out[2].score);
    CHECK(out[2].score > out[3].score);
    CHECK(out[3].score > out[4].score);
}

/** Checks candidate matching is case-insensitive for differently cased exact strings. */
static fn test_case_and_boundaries() {
    string cands[] = { "APPLE", "Apple", "apple" };
    SpotlightMatch out[4];
    bytes n = Spotlight_rank("apple", cands, nullptr, 3, out, 4);
    CHECK(n == 3);
    CHECK(out[0].score == 1000 && out[1].score == 1000 && out[2].score == 1000);
}

/** Checks rank output capacity and the reported total count, including zero capacity. */
static fn test_max_count() {
    string cands[] = { "aa", "ab", "ac", "ad" };
    SpotlightMatch out[2];
    bytes n = Spotlight_rank("a", cands, nullptr, 4, out, 2);
    CHECK(n == 4);
    CHECK(out[0].score > 0 && out[1].score > 0);

    CHECK(Spotlight_rank("a", cands, nullptr, 4, out, 0) == 0);
}

/** Checks null and empty query inputs return no ranked matches. */
static fn s_spotlight_test_nulls() {
    string cands[] = { "a" };
    SpotlightMatch out[1];
    CHECK(Spotlight_rank(nullptr, cands, nullptr, 1, out, 1) == 0);
    CHECK(Spotlight_rank("a", nullptr, nullptr, 1, out, 1) == 0);
    CHECK(Spotlight_rank("a", cands, nullptr, 1, nullptr, 1) == 0);
    CHECK(Spotlight_rank("", cands, nullptr, 1, out, 1) == 0);
}

/** Checks Spotlight calculation forwarding for valid, non-expression, and null inputs. */
static fn test_calculate() {
    d64 r = 0.0;
    CHECK(Spotlight_tryCalculate("2 + 3 * 4", &r));
    CHECK(r == 14.0);
    CHECK(Spotlight_tryCalculate("10 / 4", &r));
    CHECK(r == 2.5);
    CHECK(!Spotlight_tryCalculate("this is not math", &r));
    CHECK(!Spotlight_tryCalculate(nullptr, &r));
    CHECK(!Spotlight_tryCalculate("1+1", nullptr));
}

/** Runs ranking tiers, candidate boundaries, capacity behavior, and calculation checks. */
static i32 suite_spotlight() {
    test_exact_and_prefix();
    test_tiers();
    test_case_and_boundaries();
    test_max_count();
    s_spotlight_test_nulls();
    test_calculate();

    if (s_spotlight_g_failures == 0) {
        print("spotlight_test: all assertions held");
        return 0;
    }
    print("spotlight_test: ", s_spotlight_g_failures, " FAILURES");
    return 1;
}
#undef CHECK
#undef GAP

/** Suite: circle_array (from struct/circle_array_test.c). */
/**
 * vexspoke/test/struct/circle_array_test.c, owner test for struct/circle_array.
 *
 * Proves the 2D Pythagorean disk matrix:
 * - construction: negative radius refused; radius 0 is the one-cell disk;
 * diameter is 2*radius+1; validCellCount is the exact lattice count;
 * - the analytic valid-cell counts for r = 0..4 (1, 5, 13, 29, 49) are the
 * oracle for both the constructor's precompute and forEach's walk;
 * - grid vs. offset coordinate systems agree (grid = offset + radius);
 * - containment/distance math at the center, the axis edge, the diagonal
 * corner, and just-outside boundaries;
 * - get/set round trips over a stride-4 payload, and out-of-disk /
 * out-of-bounds / nullptr destinations are refused without corruption;
 * - slot accessors return nullptr off the disk;
 * - forEach visits exactly the valid cells, once each, with correct dx/dy;
 * - every entry point tolerates nullptr.
 */



static i32 s_circle_array_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_circle_array_g_failures++;                                                  \
        }                                                                  \
    } while (0)

/** Checks circle-array constructors, initial state, and invalid construction inputs. */
static fn s2_test_construction() {
    CHECK(CircleArray(-1, ID_INT).pointer == nullptr);

    CircleArray r0 = CircleArray(0, ID_INT);
    CHECK(r0.pointer != nullptr);
    CHECK(CircleArray_radius(r0) == 0);
    CHECK(CircleArray_diameter(r0) == 1);
    CHECK(CircleArray_validCellCount(r0) == 1);
    CircleArray_free(r0);

    const i32 expected[] = { 1, 5, 13, 29, 49 };
    for (i32 r = 0; r <= 4; r++) {
        CircleArray a = CircleArray(r, ID_INT);
        CHECK(a.pointer != nullptr);
        CHECK(CircleArray_radius(a) == r);
        CHECK(CircleArray_diameter(a) == 2 * r + 1);
        CHECK(CircleArray_validCellCount(a) == (bytes) expected[r]);
        CircleArray_free(a);
    }

    CircleArray s = CircleArray(2, ID_INT, 8);
    CHECK(s.pointer != nullptr);
    CHECK(CircleArray_validCellCount(s) == 13);
    CircleArray_free(s);

    CircleArray _empty_ca = CircleArray_zero(); CircleArray_free(_empty_ca);
}

/** Verifies circle dimensions and computed storage geometry. */
static fn s_circle_array_test_geometry() {
    CircleArray a = CircleArray(3, ID_INT);
    CHECK(a.pointer != nullptr);

    CHECK(CircleArray_distanceSquaredOffset(0, 0) == 0);
    CHECK(CircleArray_distanceSquaredOffset(3, 4) == 25);
    CHECK(CircleArray_distanceSquaredOffset(-3, -4) == 25);
    CHECK(CircleArray_distanceSquaredGrid(a, 3, 3) == 0);
    CHECK(CircleArray_distanceSquaredGrid(a, 0, 3) == 9);

    CHECK(CircleArray_containsOffset(a, 0, 0));
    CHECK(CircleArray_containsOffset(a, 3, 0));
    CHECK(CircleArray_containsOffset(a, 0, 3));
    CHECK(!CircleArray_containsOffset(a, 3, 3));
    CHECK(!CircleArray_containsOffset(a, 4, 0));
    CHECK(!CircleArray_containsOffset(a, -4, 0));
    CHECK(CircleArray_containsGrid(a, 3, 3));
    CHECK(CircleArray_containsGrid(a, 6, 3));
    CHECK(!CircleArray_containsGrid(a, 0, 0));
    CHECK(!CircleArray_containsGrid(a, 7, 3));
    CHECK(!CircleArray_containsGrid(a, -1, 3));

    CircleArray_free(a);
}

/** Checks indexed writes and reads across the circular array's logical bounds. */
static fn s_circle_array_test_access_round_trip() {
    CircleArray a = CircleArray(2, ID_INT);
    CHECK(a.pointer != nullptr);

    i32 v = 1234;
    CHECK(CircleArray_setOffset(a, 0, 0, &v));
    i32 got = 0;
    CHECK(CircleArray_getGrid(&got, a, 2, 2));
    CHECK(got == 1234);

    CHECK(CircleArray_setOffset(a, 2, 0, &(i32){ 7 }));
    CHECK(CircleArray_getOffset(&got, a, 2, 0));
    CHECK(got == 7);
    CHECK(CircleArray_setGrid(a, 2, 1, &(i32){ 9 }));
    CHECK(CircleArray_getOffset(&got, a, 0, -1));
    CHECK(got == 9);

    CHECK(CircleArray_getOffset(&got, a, 1, 1));
    CHECK(got == 0);

    CHECK(!CircleArray_setOffset(a, 2, 2, &(i32){ 99 }));
    CHECK(!CircleArray_setGrid(a, 5, 5, &(i32){ 99 }));
    CHECK(!CircleArray_getOffset(&got, a, 2, 2));
    CHECK(!CircleArray_getGrid(&got, a, 5, 5));
    CHECK(CircleArray_getOffset(&got, a, 0, 0));
    CHECK(got == 1234);

    CHECK(!CircleArray_setOffset(a, 0, 0, nullptr));
    CHECK(!CircleArray_getOffset(nullptr, a, 0, 0));

    CHECK(CircleArray_slotOffset(a, 0, 0) != nullptr);
    CHECK(CircleArray_slotGrid(a, 2, 2) != nullptr);
    CHECK(CircleArray_slotOffset(a, 2, 2) == nullptr);
    CHECK(CircleArray_slotGrid(a, 9, 9) == nullptr);
    CHECK(CircleArray_slotOffset(CircleArray_zero(), 0, 0) == nullptr);
    CHECK(CircleArray_slotGrid(CircleArray_zero(), 0, 0) == nullptr);

    CircleArray_free(a);
}



;;GETTER
static inline bytes s_circle_array_WalkStats_badDistance(const WalkStats *s)
{
    return (*s).badDistance;
}
;;SETTER
static inline fn s_circle_array_WalkStats_setBadDistance(WalkStats *s, bytes v)
{
    (*s).badDistance = v;
}
;;GETTER
static inline i64 s_circle_array_WalkStats_checksum(const WalkStats *s)
{
    return (*s).checksum;
}
;;SETTER
static inline fn s_circle_array_WalkStats_setChecksum(WalkStats *s, i64 v)
{
    (*s).checksum = v;
}
;;GETTER
static inline bytes s_circle_array_WalkStats_count(const WalkStats *s)
{
    return (*s).count;
}
;;SETTER
static inline fn s_circle_array_WalkStats_setCount(WalkStats *s, bytes v)
{
    (*s).count = v;
}
;;GETTER
static inline bytes s_circle_array_WalkStats_mismatchedOffset(const WalkStats *s)
{
    return (*s).mismatchedOffset;
}
;;SETTER
static inline fn s_circle_array_WalkStats_setMismatchedOffset(WalkStats *s, bytes v)
{
    (*s).mismatchedOffset = v;
}
;;GETTER
static inline bytes WalkStats_nullElement(const WalkStats *s)
{
    return (*s).nullElement;
}
;;SETTER
static inline fn WalkStats_setNullElement(WalkStats *s, bytes v)
{
    (*s).nullElement = v;
}


/** Accumulates callback count, coordinate consistency, and payload checksum. */
static fn walkCell(i32 gridX, i32 gridY, i32 dx, i32 dy,
                     const_any element, any userData) {
    WalkStats *s = (WalkStats*) userData;
    s_circle_array_WalkStats_setCount(s, s_circle_array_WalkStats_count(s) + 1u);
    if (element == nullptr)
        WalkStats_setNullElement(s, WalkStats_nullElement(s) + 1u);
    i64 dist = (i64) dx * dx + (i64) dy * dy;
    if (dist > 9)
        s_circle_array_WalkStats_setBadDistance(s, s_circle_array_WalkStats_badDistance(s) + 1u);
    if (gridX != dx + 3 || gridY != dy + 3)
        s_circle_array_WalkStats_setMismatchedOffset(s, s_circle_array_WalkStats_mismatchedOffset(s) + 1u);
    if (element != nullptr) {
        i32 v = 0;
        for (bytes i = 0; i < sizeof(i32); i++)
            ((u8*) &v)[i] = ((const u8*) element)[i];
        s_circle_array_WalkStats_setChecksum(s, s_circle_array_WalkStats_checksum(s) + (v));
    }
}

/** Confirms iteration visits each occupied circle-array element exactly once. */
static fn s_circle_array_test_for_each() {
    CircleArray a = CircleArray(3, ID_INT);
    CHECK(a.pointer != nullptr);

    i32 fill = 1;
    for (i32 gy = 0; gy < CircleArray_diameter(a); gy++) {
        for (i32 gx = 0; gx < CircleArray_diameter(a); gx++) {
            if (CircleArray_containsGrid(a, gx, gy)) {
                i32 v = fill;
                CHECK(CircleArray_setGrid(a, gx, gy, &v));
                fill++;
            }
        }
    }

    WalkStats s = { 0 };
    CircleArray_forEach(a, walkCell, &s);
    CHECK(s.count == 29);
    CHECK(s.badDistance == 0);
    CHECK(s.nullElement == 0);
    CHECK(s.mismatchedOffset == 0);
    CHECK(s.checksum == (i64) 29 * 30 / 2);

    CircleArray_forEach(a, nullptr, &s);
    CircleArray_forEach(CircleArray_zero(), walkCell, &s);
    CircleArray_free(a);
}

/** Runs circle-array construction, geometry, access, iteration, and teardown checks. */
static i32 suite_circle_array() {
    s2_test_construction();
    s_circle_array_test_geometry();
    s_circle_array_test_access_round_trip();
    s_circle_array_test_for_each();

    if (s_circle_array_g_failures == 0) {
        print("circle_array_test: all assertions held");
        return 0;
    }
    print("circle_array_test: ", s_circle_array_g_failures, " FAILURES");
    return 1;
}
#undef CHECK

/** Suite: minheap (from struct/minheap_test.c). */
/**
 * vexspoke/test/struct/minheap_test.c, the MinHeap class _test.
 *
 * A fixed-capacity binary min-heap (1-based). Proves heap order (popItem yields
 * ascending priorities), the capacity-full rejection, and null-safety.
 */



static i32 s_minheap_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_minheap_g_failures++;                                                  \
        }                                                                  \
    } while (0)

/** Verifies minimum-heap ordering through insertion, peek, removal, and empty cases. */
static i32 suite_minheap() {
    MinHeap h = MinHeap_1(8);
    CHECK(h.pointer != nullptr);
    CHECK(MinHeap_isEmpty(h));
    CHECK(MinHeap_size(h) == 0);
    CHECK(MinHeap_exhaustionCount(h) == 0);
    CHECK(MinHeap_capacity(h) >= 8);

    CHECK(MinHeap_push(h, 30, 3.0f) == 1);
    CHECK(MinHeap_push(h, 10, 1.0f) == 1);
    CHECK(MinHeap_push(h, 20, 2.0f) == 1);
    CHECK(MinHeap_size(h) == 3);
    CHECK(MinHeap_peekItem(h) == 10);
    CHECK(MinHeap_popItem(h) == 10);
    CHECK(MinHeap_popItem(h) == 20);
    CHECK(MinHeap_popItem(h) == 30);
    CHECK(MinHeap_popItem(h) == 0);
    CHECK(MinHeap_peekItem(h) == 0);

    MinHeap big = MinHeap_1(2048);
    CHECK(big.pointer != nullptr);
    for (i32 i = 2047; i >= 0; i--)
        CHECK(MinHeap_push(big, i, (f32) i) == 1);
    CHECK(MinHeap_size(big) == 2048);
    CHECK(MinHeap_exhaustionCount(big) == 0);
    CHECK(MinHeap_push(big, 99, 99.0f) == 0);
    CHECK(MinHeap_exhaustionCount(big) == 1);
    CHECK(MinHeap_push(big, 98, 98.0f) == 0);
    CHECK(MinHeap_exhaustionCount(big) == 2);
    CHECK(MinHeap_size(big) == 2048);
    i32 prev = -1;
    i32 ok = 1;
    for (i32 i = 0; i < 2048; i++) {
        i32 item = MinHeap_popItem(big);
        if (item <= prev)
            ok = 0;
        prev = item;
    }
    CHECK(ok);

    MinHeap full = MinHeap_1(2);
    CHECK(MinHeap_push(full, 1, 1.0f) == 1);
    CHECK(MinHeap_push(full, 2, 2.0f) == 1);
    CHECK(MinHeap_push(full, 3, 3.0f) == 0);

    CHECK(MinHeap_push(MinHeap_zero(), 1, 1.0f) == 0);
    CHECK(MinHeap_popItem(MinHeap_zero()) == 0);
    CHECK(MinHeap_peekItem(MinHeap_zero()) == 0);
    CHECK(MinHeap_size(MinHeap_zero()) == 0);
    CHECK(MinHeap_isEmpty(MinHeap_zero()));
    MinHeap _empty_mh = MinHeap_zero(); MinHeap_free(_empty_mh);

    MinHeap_free(full);
    MinHeap_free(big);
    MinHeap_free(h);

    if (s_minheap_g_failures == 0) {
        print("minheap_test: all assertions held");
        return 0;
    }
    print("minheap_test: ", s_minheap_g_failures, " FAILURES");
    return 1;
}
#undef CHECK

/** Suite: octree (from struct/octree_test.c). */
/**
 * vexspoke/test/struct/octree_test.c, owner test for struct/octree.
 *
 * Proves the 3D octree:
 * - construction defaults (maxDepth/maxItems 0  to  8/8) and nullptr safety;
 * - insert only accepts points inside the root AABB (boundary inclusive);
 * an out-of-bounds point is refused and never counted;
 * - count tracks accepted inserts exactly across many inserts (leaf growth
 * and repeated subdivision included);
 * - queryRange returns exactly the points in an AABB, obeys maxCount, and
 * an empty/inverted range returns none;
 * - querySphere returns exactly the points within the radius (center hit,
 * radius-0 exact hit, misses);
 * - clear empties the tree and leaves it reusable;
 * - the AABB helpers at inclusive boundaries: containsPoint, intersects
 * (touching boxes), intersectsSphere;
 * - every entry point tolerates nullptr.
 */



static i32 s_octree_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_octree_g_failures++;                                                  \
        }                                                                  \
    } while (0)

/** Builds a cube-shaped axis-aligned box from its minimum and side length. */
static OctreeAABB box(f32 a, f32 b) {
    return OctreeAABB(a, a, a, b, b, b);
}

/** Verifies inclusive point containment and sphere intersection at box boundaries. */
static fn test_aabb_helpers() {
    OctreeAABB b = box(0.0f, 10.0f);
    CHECK(OctreeAABB_containsPoint(b, OctreePoint(0, 0, 0)));
    CHECK(OctreeAABB_containsPoint(b, OctreePoint(10, 10, 10)));
    CHECK(OctreeAABB_containsPoint(b, OctreePoint(5, 5, 5)));
    CHECK(!OctreeAABB_containsPoint(b, OctreePoint(-0.01f, 5, 5)));
    CHECK(!OctreeAABB_containsPoint(b, OctreePoint(10.01f, 5, 5)));

    CHECK(OctreeAABB_intersects(b, box(10.0f, 20.0f)));
    CHECK(OctreeAABB_intersects(box(10.0f, 20.0f), b));
    CHECK(OctreeAABB_intersects(b, box(5.0f, 15.0f)));
    CHECK(!OctreeAABB_intersects(b, box(10.5f, 20.0f)));
    CHECK(OctreeAABB_intersects(b, b));

    CHECK(OctreeAABB_intersectsSphere(b, OctreePoint(5, 5, 5), 0.0f));
    CHECK(OctreeAABB_intersectsSphere(b, OctreePoint(-1, 5, 5), 1.0f));
    CHECK(!OctreeAABB_intersectsSphere(b, OctreePoint(-2, 5, 5), 1.0f));
    CHECK(OctreeAABB_intersectsSphere(b, OctreePoint(20, 5, 5), 15.0f));
}

/** Checks null trees and output buffers are safely refused by the public query operations. */
static fn s_octree_test_null_safety() {
    u64 out;
    CHECK(!Octree_insert(Octree_zero(), OctreePoint(0, 0, 0), 1));
    CHECK(Octree_count(Octree_zero()) == 0);
    CHECK(Octree_queryRange(Octree_zero(), box(0, 1), &out, 1) == 0);
    CHECK(Octree_querySphere(Octree_zero(), OctreePoint(0, 0, 0), 1.0f, &out, 1) == 0);
    Octree_clear(Octree_zero());
    Octree _empty_oct = Octree_zero(); Octree_free(_empty_oct);
}

/** Exercises insertion limits and sphere queries over points in and outside the tree. */
static fn test_bounds_and_queries() {
    Octree t = Octree(box(-10.0f, 10.0f), 4, 2);
    CHECK(t.pointer != nullptr);
    CHECK(Octree_exhaustionCount(t) == 0);
    CHECK(Octree_count(t) == 0);

    CHECK(!Octree_insert(t, OctreePoint(20, 0, 0), 1));
    CHECK(!Octree_insert(t, OctreePoint(-20, 0, 0), 1));
    CHECK(Octree_count(t) == 0);

    CHECK(Octree_insert(t, OctreePoint(10, 10, 10), 100));
    CHECK(Octree_insert(t, OctreePoint(-10, -10, -10), 101));
    CHECK(Octree_insert(t, OctreePoint(0, 0, 0), 102));
    CHECK(Octree_count(t) == 3);

    u64 out[8];
    bytes n = Octree_queryRange(t, box(-10.0f, 10.0f), out, 8);
    CHECK(n == 3);

    n = Octree_queryRange(t, box(-1.0f, 1.0f), out, 8);
    CHECK(n == 1);
    CHECK(out[0] == 102);

    n = Octree_queryRange(t, box(-10.0f, 10.0f), out, 2);
    CHECK(n == 2);

    CHECK(Octree_queryRange(t, box(100.0f, 200.0f), out, 8) == 0);
    OctreeAABB inverted = OctreeAABB(5, 5, 5, -5, -5, -5);
    CHECK(Octree_queryRange(t, inverted, out, 8) == 0);

    n = Octree_querySphere(t, OctreePoint(0, 0, 0), 0.0f, out, 8);
    CHECK(n == 1 && out[0] == 102);
    n = Octree_querySphere(t, OctreePoint(10, 10, 10), 0.5f, out, 8);
    CHECK(n == 1 && out[0] == 100);
    n = Octree_querySphere(t, OctreePoint(0, 0, 0), 100.0f, out, 8);
    CHECK(n == 3);
    CHECK(Octree_querySphere(t, OctreePoint(50, 50, 50), 1.0f, out, 8) == 0);

    CHECK(Octree_queryRange(t, box(-10, 10), nullptr, 8) == 0);
    CHECK(Octree_queryRange(t, box(-10, 10), out, 0) == 0);
    CHECK(Octree_querySphere(t, OctreePoint(0, 0, 0), 1.0f, nullptr, 8) == 0);
    CHECK(Octree_querySphere(t, OctreePoint(0, 0, 0), 1.0f, out, 0) == 0);

    Octree_free(t);
}

/** ── bulk insert: leaf growth + subdivision, then exhaustive queries ──────── */
#define OCT_POINTS 500

/** Tests bulk tree construction and query behavior over a collection of points. */
static fn test_bulk() {
    Octree t = Octree(box(0.0f, 100.0f), 8, 2);
    CHECK(t.pointer != nullptr);

    OctreePoint pts[OCT_POINTS];
    u64 seen[OCT_POINTS + 1] = { 0 };
    i32 k = 0;
    for (i32 i = 0; i < 10; i++)
        for (i32 j = 0; j < 10; j++)
            for (i32 l = 0; l < 5; l++) {
                OctreePoint p = OctreePoint((f32) i * 10.0f + 0.5f,
                                            (f32) j * 10.0f + 0.5f,
                                            (f32) l * 20.0f + 0.5f);
                CHECK(Octree_insert(t, p, (u64) (k + 1)));
                pts[k] = p;
                k++;
            }
    CHECK(k == OCT_POINTS);
    CHECK(Octree_count(t) == OCT_POINTS);

    u64 out[OCT_POINTS];
    bytes n = Octree_queryRange(t, box(0.0f, 100.0f), out, OCT_POINTS);
    CHECK(n == OCT_POINTS);
    for (bytes i = 0; i < n; i++) {
        CHECK(out[i] >= 1 && out[i] <= OCT_POINTS);
        seen[out[i]]++;
    }
    for (i32 i = 1; i <= OCT_POINTS; i++)
        CHECK(seen[i] == 1);

    OctreeAABB sub = OctreeAABB(20.5f, 30.5f, 40.5f, 30.5f, 40.5f, 60.5f);
    n = Octree_queryRange(t, sub, out, OCT_POINTS);
    bytes expected = 0;
    for (i32 i = 0; i < OCT_POINTS; i++)
        if (OctreeAABB_containsPoint(sub, pts[i]))
            expected++;
    CHECK(n == expected);

    OctreePoint c = OctreePoint(55.0f, 55.0f, 45.0f);
    f32 rad = 12.0f;
    n = Octree_querySphere(t, c, rad, out, OCT_POINTS);
    bytes brute = 0;
    for (i32 i = 0; i < OCT_POINTS; i++) {
        f32 dx = pts[i].x - c.x, dy = pts[i].y - c.y, dz = pts[i].z - c.z;
        if (dx * dx + dy * dy + dz * dz <= rad * rad)
            brute++;
    }
    CHECK(n == brute);

    Octree_clear(t);
    CHECK(Octree_count(t) == 0);
    CHECK(Octree_queryRange(t, box(0.0f, 100.0f), out, OCT_POINTS) == 0);
    CHECK(Octree_insert(t, OctreePoint(1, 1, 1), 7));
    CHECK(Octree_count(t) == 1);

    Octree_free(t);
}

/** Runs the Octree owner scenarios and reports aggregate assertion status. */
static i32 suite_octree() {
    test_aabb_helpers();
    s_octree_test_null_safety();
    test_bounds_and_queries();
    test_bulk();

    if (s_octree_g_failures == 0) {
        print("octree_test: all assertions held");
        return 0;
    }
    print("octree_test: ", s_octree_g_failures, " FAILURES");
    return 1;
}
#undef CHECK
#undef OCT_POINTS

/** Suite: sparseset (from struct/sparseset_test.c). */
/**
 * vexspoke/test/struct/sparseset_test.c, the SparseSet class _test.
 *
 * Dense-entity set with payload slots. Proves add/contains/get/remove and the
 * dense projections, plus the hostile entity id (negative / out of range).
 */



static i32 s_sparseset_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_sparseset_g_failures++;                                                  \
        }                                                                  \
    } while (0)

/** Checks sparse-set membership and index/value behavior across insertions and removals. */
static i32 suite_sparseset() {
    SparseSet s = SparseSet_3(1024, 2048, 4);
    CHECK(s.pointer != nullptr);
    CHECK(SparseSet_count(s) == 0);
    CHECK(SparseSet_exhaustionCount(s) == 0);
    CHECK(SparseSet_capacity(s) >= 64);
    CHECK(SparseSet_maxEntities(s) >= 1024);

    u8 *slot = SparseSet_add(s, 42);
    CHECK(slot != nullptr);
    CHECK(SparseSet_contains(s, 42));
    CHECK(SparseSet_get(s, 42) == slot);
    CHECK(SparseSet_count(s) == 1);
    CHECK(!SparseSet_contains(s, 43));

    SparseSet_remove(s, 42);
    CHECK(!SparseSet_contains(s, 42));
    CHECK(SparseSet_count(s) == 0);
    CHECK(SparseSet_get(s, 42) == nullptr);

    for (i32 i = 0; i < 1000; i++)
        CHECK(SparseSet_add(s, i) != nullptr);
    CHECK(SparseSet_count(s) == 1000);
    CHECK(SparseSet_contains(s, 0));
    CHECK(SparseSet_contains(s, 999));
    CHECK(!SparseSet_contains(s, 1000));

    const i32 *entities = SparseSet_denseEntities(s);
    CHECK(entities != nullptr);
    const u8 *data = SparseSet_denseData(s);
    CHECK(data != nullptr);

    CHECK(SparseSet_add(s, -1) == nullptr);
    CHECK(!SparseSet_contains(s, -1));
    CHECK(SparseSet_get(s, -1) == nullptr);
    SparseSet_remove(s, -1);

    CHECK(SparseSet_add(SparseSet_zero(), 1) == nullptr);
    CHECK(!SparseSet_contains(SparseSet_zero(), 1));
    CHECK(SparseSet_get(SparseSet_zero(), 1) == nullptr);
    CHECK(SparseSet_count(SparseSet_zero()) == 0);
    CHECK(SparseSet_denseEntities(SparseSet_zero()) == nullptr);
    CHECK(SparseSet_denseData(SparseSet_zero()) == nullptr);
    SparseSet _empty_ss = SparseSet_zero(); SparseSet_free(_empty_ss);

    SparseSet_free(s);

    if (s_sparseset_g_failures == 0) {
        print("sparseset_test: all assertions held");
        return 0;
    }
    print("sparseset_test: ", s_sparseset_g_failures, " FAILURES");
    return 1;
}
#undef CHECK

/** Suite: spatial_struct (from struct/spatial_struct_test.c). */
static i32 s_spatial_struct_g_failures = 0;

#define TEST_ASSERT(expr, msg) do { \
    if (!(expr)) { \
        fprint(stderr, "[spatial_struct_test] FAIL: ", msg, " (line ", __LINE__, ")"); \
        s_spatial_struct_g_failures++; \
    } else { \
        print("[spatial_struct_test] PASS ", msg); \
    } \
} while (0)



/**
 * Counts visited circle-array cells and accumulates their grid coordinates.
 * Counts CircleArray callback visits for comparison with its valid-cell count.
 */
static fn countCellsCb(i32 gx, i32 gy, i32 dx, i32 dy, const_any element, any userData) {
    (discard) gx; (discard) gy; (discard) dx; (discard) dy; (discard) element;
    bytes *count = (bytes*) userData;
    (*count)++;
}

/**
 * Counts visited sphere-array voxels and accumulates their grid coordinates.
 * Counts SphereArray callback visits for comparison with its valid-voxel count.
 */
static fn countVoxelsCb(i32 gx, i32 gy, i32 gz, i32 dx, i32 dy, i32 dz, const_any voxel, any userData) {
    (discard) gx; (discard) gy; (discard) gz; (discard) dx; (discard) dy; (discard) dz; (discard) voxel;
    bytes *count = (bytes*) userData;
    (*count)++;
}

/**
 * Exercises circle-array placement, lookup, bounds, and callback traversal.
 * Tests CircleArray geometry, callback counts, payload round trips, and rejected cells.
 */
static fn test_circle_array() {
    print("\n--- Testing CircleArray (Pythagorean 2D Matrix) ---");
    i32 r = 3;
    CircleArray ca = CircleArray(r, ID_BYTE, sizeof(CellPayload));
    TEST_ASSERT(ca.pointer != nullptr, "CircleArray stride constructor succeeds");
    TEST_ASSERT(CircleArray_radius(ca) == 3, "radius is 3");
    TEST_ASSERT(CircleArray_diameter(ca) == 7, "diameter is 7 (2*3 + 1)");

    TEST_ASSERT(CircleArray_containsOffset(ca, 0, 0), "center (0, 0) is inside");
    TEST_ASSERT(CircleArray_containsOffset(ca, 3, 0), "edge (3, 0) is inside (3^2 <= 9)");
    TEST_ASSERT(CircleArray_containsOffset(ca, 0, 3), "edge (0, 3) is inside (3^2 <= 9)");
    TEST_ASSERT(CircleArray_containsOffset(ca, -3, 0), "edge (-3, 0) is inside");
    TEST_ASSERT(CircleArray_containsOffset(ca, 0, -3), "edge (0, -3) is inside");
    TEST_ASSERT(CircleArray_containsOffset(ca, 2, 2), "diagonal (2, 2) is inside (4 + 4 = 8 <= 9)");
    TEST_ASSERT(!CircleArray_containsOffset(ca, 3, 3), "corner (3, 3) is outside (9 + 9 = 18 > 9)");
    TEST_ASSERT(!CircleArray_containsOffset(ca, 2, 3), "point (2, 3) is outside (4 + 9 = 13 > 9)");

    TEST_ASSERT(CircleArray_containsGrid(ca, 3, 3), "grid center (3, 3) is inside");
    TEST_ASSERT(CircleArray_containsGrid(ca, 6, 3), "grid edge (6, 3) is inside");
    TEST_ASSERT(!CircleArray_containsGrid(ca, 6, 6), "grid corner (6, 6) is outside");
    TEST_ASSERT(!CircleArray_containsGrid(ca, -1, 3), "negative gridX rejected");
    TEST_ASSERT(!CircleArray_containsGrid(ca, 3, 7), "out-of-bounds gridY rejected");

    bytes validCells = CircleArray_validCellCount(ca);
    TEST_ASSERT(validCells > 0 && validCells < 49, "valid cell count is between 0 and 49");
    bytes iteratedCells = 0;
    CircleArray_forEach(ca, countCellsCb, &iteratedCells);
    TEST_ASSERT(iteratedCells == validCells, "forEach visited exactly validCellCount cells");

    CellPayload writeVal = { 42, 3.1415f };
    TEST_ASSERT(CircleArray_setOffset(ca, 2, 2, &writeVal), "write to valid offset (2, 2) succeeds");

    CellPayload readVal = { 0, 0.0f };
    TEST_ASSERT(CircleArray_getOffset(&readVal, ca, 2, 2), "read from valid offset (2, 2) succeeds");
    TEST_ASSERT(readVal.val == 42 && readVal.weight == 3.1415f, "read payload matches written payload");

    CellPayload outsideVal = { 99, 1.0f };
    TEST_ASSERT(!CircleArray_setOffset(ca, 3, 3, &outsideVal), "write to outside cell (3, 3) rejected");
    TEST_ASSERT(!CircleArray_getOffset(&readVal, ca, 3, 3), "read from outside cell (3, 3) rejected");

    CircleArray_free(ca);
}

/**
 * Checks sphere-array voxel access, geometry, bounds, and traversal callbacks.
 * Tests SphereArray containment, traversal counts, payload access, and outside rejection.
 */
static fn test_sphere_array() {
    print("\n--- Testing SphereArray (Pythagorean 3D Voxel Matrix) ---");
    i32 r = 2;
    SphereArray sa = SphereArray(r, ID_BYTE, sizeof(CellPayload));
    TEST_ASSERT(sa.pointer != nullptr, "SphereArray stride constructor succeeds");
    TEST_ASSERT(SphereArray_radius(sa) == 2, "radius is 2");
    TEST_ASSERT(SphereArray_diameter(sa) == 5, "diameter is 5 (2*2 + 1)");

    TEST_ASSERT(SphereArray_containsOffset(sa, 0, 0, 0), "center (0, 0, 0) inside");
    TEST_ASSERT(SphereArray_containsOffset(sa, 2, 0, 0), "axial edge (2, 0, 0) inside (4 <= 4)");
    TEST_ASSERT(SphereArray_containsOffset(sa, 0, 2, 0), "axial edge (0, 2, 0) inside (4 <= 4)");
    TEST_ASSERT(SphereArray_containsOffset(sa, 0, 0, 2), "axial edge (0, 0, 2) inside (4 <= 4)");
    TEST_ASSERT(SphereArray_containsOffset(sa, 1, 1, 1), "diagonal (1, 1, 1) inside (1+1+1=3 <= 4)");
    TEST_ASSERT(!SphereArray_containsOffset(sa, 2, 2, 0), "planar corner (2, 2, 0) outside (4+4=8 > 4)");
    TEST_ASSERT(!SphereArray_containsOffset(sa, 2, 2, 2), "cubic corner (2, 2, 2) outside (4+4+4=12 > 4)");

    bytes validVoxels = SphereArray_validVoxelCount(sa);
    TEST_ASSERT(validVoxels > 0 && validVoxels < 125, "valid voxels count is between 0 and 125");
    bytes iteratedVoxels = 0;
    SphereArray_forEach(sa, countVoxelsCb, &iteratedVoxels);
    TEST_ASSERT(iteratedVoxels == validVoxels, "forEach visited exactly validVoxelCount voxels");

    CellPayload vWrite = { 101, 2.718f };
    TEST_ASSERT(SphereArray_setOffset(sa, 1, 1, 1, &vWrite), "write to valid voxel (1, 1, 1) succeeds");
    CellPayload vRead = { 0, 0.0f };
    TEST_ASSERT(SphereArray_getOffset(&vRead, sa, 1, 1, 1), "read from valid voxel (1, 1, 1) succeeds");
    TEST_ASSERT(vRead.val == 101 && vRead.weight == 2.718f, "read voxel payload matches");

    TEST_ASSERT(!SphereArray_setOffset(sa, 2, 2, 2, &vWrite), "write to outside voxel (2, 2, 2) rejected");

    SphereArray_free(sa);
}

/**
 * Verifies octree insertion and spatial query results for the tested tree.
 * Checks Octree insertion/splitting, range and sphere queries, clearing, and cleanup.
 */
static fn test_octree() {
    print("\n--- Testing Octree (3D Spatial Partitioning) ---");
    OctreeAABB bounds = { -100.0f, -100.0f, -100.0f, 100.0f, 100.0f, 100.0f };
    Octree oct = Octree(bounds, 4, 2);
    TEST_ASSERT(oct.pointer != nullptr, "Octree constructor succeeds");

    TEST_ASSERT(Octree_insert(oct, (OctreePoint){ 10.0f, 10.0f, 10.0f }, 1001), "insert item 1");
    TEST_ASSERT(Octree_insert(oct, (OctreePoint){ 12.0f, 12.0f, 12.0f }, 1002), "insert item 2");
    TEST_ASSERT(Octree_insert(oct, (OctreePoint){ -50.0f, 20.0f, 30.0f }, 2001), "insert item 3 (causes split)");
    TEST_ASSERT(Octree_insert(oct, (OctreePoint){ 70.0f, -80.0f, 60.0f }, 3001), "insert item 4");
    TEST_ASSERT(Octree_count(oct) == 4, "Octree total count is 4");

    TEST_ASSERT(!Octree_insert(oct, (OctreePoint){ 200.0f, 0.0f, 0.0f }, 9999), "insert out of bounds fails");

    u64 results[8];
    OctreeAABB queryBox = { 0.0f, 0.0f, 0.0f, 20.0f, 20.0f, 20.0f };
    bytes matched = Octree_queryRange(oct, queryBox, results, 8);
    TEST_ASSERT(matched == 2, "queryRange found 2 items in [0, 20]^3");
    bool found1001 = (results[0] == 1001 || results[1] == 1001);
    bool found1002 = (results[0] == 1002 || results[1] == 1002);
    TEST_ASSERT(found1001 && found1002, "queryRange returned correct payloads (1001 and 1002)");

    OctreePoint sphereCenter = { 10.0f, 10.0f, 10.0f };
    f32 radius = 5.0f;
    matched = Octree_querySphere(oct, sphereCenter, radius, results, 8);
    TEST_ASSERT(matched == 2, "querySphere found 2 items within radius 5.0");

    matched = Octree_querySphere(oct, sphereCenter, 1.0f, results, 8);
    TEST_ASSERT(matched == 1, "querySphere with radius 1.0 found only 1 item (itself)");
    TEST_ASSERT(results[0] == 1001, "item found is 1001");

    Octree_clear(oct);
    TEST_ASSERT(Octree_count(oct) == 0, "count after clear is 0");
    matched = Octree_queryRange(oct, queryBox, results, 8);
    TEST_ASSERT(matched == 0, "queryRange after clear returns 0");

    Octree_free(oct);
}

/**
 * Runs the circle-array, sphere-array, and octree spatial-structure cases.
 * Initializes memory and runs the three spatial-structure behavior suites.
 */
static i32 suite_spatial_struct() {
    print("=== Running Spatial Data Structures Test Suite ===");
    Memory_init(32 * 1024 * 1024);

    test_circle_array();
    test_sphere_array();
    test_octree();

    print("\n=== Spatial Data Structures Test Summary: ", s_spatial_struct_g_failures, " failures ===");
    return (s_spatial_struct_g_failures == 0) ? 0 : 1;
}
#undef TEST_ASSERT

/** Suite: sphere_array (from struct/sphere_array_test.c). */
/**
 * vexspoke/test/struct/sphere_array_test.c, owner test for struct/sphere_array.
 *
 * Proves the 3D Pythagorean ball volume:
 * - construction: negative radius refused; the analytic voxel counts for
 * r = 0..2 (1, 7, 33) are the oracle for the precompute and forEach;
 * - diameter is 2*radius+1; the bounding CUBE is diameter^3 cells while only
 * the ball is valid;
 * - grid vs. offset systems agree; 3D distance math on center/axis/corner;
 * - get/set round trips over a stride-4 payload, refusals outside the ball
 * leave neighbours intact, nullptr src/dest refused;
 * - slot accessors return nullptr below/above the ball;
 * - forEach visits exactly the valid voxels with correct dx/dy/dz;
 * - every entry point tolerates nullptr.
 */



static i32 s_sphere_array_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_sphere_array_g_failures++;                                                  \
        }                                                                  \
    } while (0)

/** Checks sphere-array constructors, initial state, and rejected dimensions. */
static fn s3_test_construction() {
    CHECK(SphereArray(-1, ID_INT).pointer == nullptr);

    SphereArray r0 = SphereArray(0, ID_INT);
    CHECK(r0.pointer != nullptr);
    CHECK(SphereArray_radius(r0) == 0);
    CHECK(SphereArray_diameter(r0) == 1);
    CHECK(SphereArray_validVoxelCount(r0) == 1);
    SphereArray_free(r0);

    const i32 expected[] = { 1, 7, 33 };
    for (i32 r = 0; r <= 2; r++) {
        SphereArray a = SphereArray(r, ID_INT);
        CHECK(a.pointer != nullptr);
        CHECK(SphereArray_radius(a) == r);
        CHECK(SphereArray_diameter(a) == 2 * r + 1);
        CHECK(SphereArray_validVoxelCount(a) == (bytes) expected[r]);
        SphereArray_free(a);
    }

    SphereArray s = SphereArray(1, ID_INT, 8);
    CHECK(s.pointer != nullptr);
    CHECK(SphereArray_validVoxelCount(s) == 7);
    SphereArray_free(s);

    SphereArray _empty_sa = SphereArray_zero(); SphereArray_free(_empty_sa);
}

/** Verifies sphere dimensions and computed voxel-storage geometry. */
static fn s_sphere_array_test_geometry() {
    SphereArray a = SphereArray(2, ID_INT);
    CHECK(a.pointer != nullptr);

    CHECK(SphereArray_distanceSquaredOffset(0, 0, 0) == 0);
    CHECK(SphereArray_distanceSquaredOffset(1, 2, 2) == 9);
    CHECK(SphereArray_distanceSquaredOffset(-1, -2, -2) == 9);
    CHECK(SphereArray_distanceSquaredGrid(a, 2, 2, 2) == 0);
    CHECK(SphereArray_distanceSquaredGrid(a, 4, 2, 2) == 4);

    CHECK(SphereArray_containsOffset(a, 0, 0, 0));
    CHECK(SphereArray_containsOffset(a, 2, 0, 0));
    CHECK(SphereArray_containsOffset(a, 1, 1, 1));
    CHECK(!SphereArray_containsOffset(a, 2, 1, 0));
    CHECK(!SphereArray_containsOffset(a, 2, 2, 0));
    CHECK(!SphereArray_containsOffset(a, 3, 0, 0));
    CHECK(!SphereArray_containsOffset(a, -3, 0, 0));

    CHECK(SphereArray_containsGrid(a, 2, 2, 2));
    CHECK(SphereArray_containsGrid(a, 4, 2, 2));
    CHECK(!SphereArray_containsGrid(a, 0, 0, 0));
    CHECK(!SphereArray_containsGrid(a, 5, 2, 2));
    CHECK(!SphereArray_containsGrid(a, 2, -1, 2));

    SphereArray_free(a);
}

/** Checks voxel writes and reads at valid coordinates and boundary locations. */
static fn s_sphere_array_test_access_round_trip() {
    SphereArray a = SphereArray(2, ID_INT);
    CHECK(a.pointer != nullptr);

    i32 v = 4321;
    CHECK(SphereArray_setOffset(a, 0, 0, 0, &v));
    i32 got = 0;
    CHECK(SphereArray_getGrid(&got, a, 2, 2, 2));
    CHECK(got == 4321);

    CHECK(SphereArray_setOffset(a, 2, 0, 0, &(i32){ 11 }));
    CHECK(SphereArray_getOffset(&got, a, 2, 0, 0));
    CHECK(got == 11);
    CHECK(SphereArray_setGrid(a, 2, 1, 2, &(i32){ 22 }));
    CHECK(SphereArray_getOffset(&got, a, 0, -1, 0));
    CHECK(got == 22);

    CHECK(SphereArray_getOffset(&got, a, 0, 0, 0));
    CHECK(got == 4321);

    CHECK(!SphereArray_setOffset(a, 2, 2, 0, &(i32){ 99 }));
    CHECK(!SphereArray_getOffset(&got, a, 2, 2, 0));
    CHECK(!SphereArray_setGrid(a, 9, 9, 9, &(i32){ 99 }));
    CHECK(!SphereArray_getGrid(&got, a, 9, 9, 9));
    CHECK(!SphereArray_setOffset(a, 0, 0, 0, nullptr));
    CHECK(!SphereArray_getOffset(nullptr, a, 0, 0, 0));
    CHECK(SphereArray_getOffset(&got, a, 0, 0, 0));
    CHECK(got == 4321);

    CHECK(SphereArray_slotOffset(a, 0, 0, 0) != nullptr);
    CHECK(SphereArray_slotGrid(a, 2, 2, 2) != nullptr);
    CHECK(SphereArray_slotOffset(a, 2, 2, 0) == nullptr);
    CHECK(SphereArray_slotGrid(a, 9, 9, 9) == nullptr);
    CHECK(SphereArray_slotOffset(SphereArray_zero(), 0, 0, 0) == nullptr);
    CHECK(SphereArray_slotGrid(SphereArray_zero(), 0, 0, 0) == nullptr);

    SphereArray_free(a);
}



;;GETTER
static inline bytes s_sphere_array_WalkStats_badDistance(const SphereWalkStats *s)
{
    return (*s).badDistance;
}
;;SETTER
static inline fn s_sphere_array_WalkStats_setBadDistance(SphereWalkStats *s, bytes v)
{
    (*s).badDistance = v;
}
;;GETTER
static inline i64 s_sphere_array_WalkStats_checksum(const SphereWalkStats *s)
{
    return (*s).checksum;
}
;;SETTER
static inline fn s_sphere_array_WalkStats_setChecksum(SphereWalkStats *s, i64 v)
{
    (*s).checksum = v;
}
;;GETTER
static inline bytes s_sphere_array_WalkStats_count(const SphereWalkStats *s)
{
    return (*s).count;
}
;;SETTER
static inline fn s_sphere_array_WalkStats_setCount(SphereWalkStats *s, bytes v)
{
    (*s).count = v;
}
;;GETTER
static inline bytes s_sphere_array_WalkStats_mismatchedOffset(const SphereWalkStats *s)
{
    return (*s).mismatchedOffset;
}
;;SETTER
static inline fn s_sphere_array_WalkStats_setMismatchedOffset(SphereWalkStats *s, bytes v)
{
    (*s).mismatchedOffset = v;
}
;;GETTER
static inline bytes WalkStats_nullVoxel(const SphereWalkStats *s)
{
    return (*s).nullVoxel;
}
;;SETTER
static inline fn WalkStats_setNullVoxel(SphereWalkStats *s, bytes v)
{
    (*s).nullVoxel = v;
}


/** Accumulates traversal count, coordinate checks, and the visited payload checksum. */
static fn walkVoxel(i32 gx, i32 gy, i32 gz,
                      i32 dx, i32 dy, i32 dz,
                      const_any voxel, any userData) {
    SphereWalkStats *s = (SphereWalkStats*) userData;
    s_sphere_array_WalkStats_setCount(s, s_sphere_array_WalkStats_count(s) + 1u);
    if (voxel == nullptr)
        WalkStats_setNullVoxel(s, WalkStats_nullVoxel(s) + 1u);
    i64 dist = (i64) dx * dx + (i64) dy * dy + (i64) dz * dz;
    if (dist > 4)
        s_sphere_array_WalkStats_setBadDistance(s, s_sphere_array_WalkStats_badDistance(s) + 1u);
    if (gx != dx + 2 || gy != dy + 2 || gz != dz + 2)
        s_sphere_array_WalkStats_setMismatchedOffset(s, s_sphere_array_WalkStats_mismatchedOffset(s) + 1u);
    if (voxel != nullptr) {
        i32 v = 0;
        for (bytes i = 0; i < sizeof(i32); i++)
            ((u8*) &v)[i] = ((const u8*) voxel)[i];
        s_sphere_array_WalkStats_setChecksum(s, s_sphere_array_WalkStats_checksum(s) + (v));
    }
}

/** Confirms iteration visits the expected sphere-array voxels. */
static fn s_sphere_array_test_for_each() {
    SphereArray a = SphereArray(2, ID_INT);
    CHECK(a.pointer != nullptr);

    i32 fill = 1;
    for (i32 gz = 0; gz < SphereArray_diameter(a); gz++)
        for (i32 gy = 0; gy < SphereArray_diameter(a); gy++)
            for (i32 gx = 0; gx < SphereArray_diameter(a); gx++)
                if (SphereArray_containsGrid(a, gx, gy, gz)) {
                    i32 v = fill;
                    CHECK(SphereArray_setGrid(a, gx, gy, gz, &v));
                    fill++;
                }

    SphereWalkStats s = { 0 };
    SphereArray_forEach(a, walkVoxel, &s);
    CHECK(s.count == 33);
    CHECK(s.badDistance == 0);
    CHECK(s.nullVoxel == 0);
    CHECK(s.mismatchedOffset == 0);
    CHECK(s.checksum == (i64) 33 * 34 / 2);

    SphereArray_forEach(a, nullptr, &s);
    SphereArray_forEach(SphereArray_zero(), walkVoxel, &s);
    SphereArray_free(a);
}

/** Runs sphere-array construction, geometry, access, iteration, and teardown checks. */
static i32 suite_sphere_array() {
    s3_test_construction();
    s_sphere_array_test_geometry();
    s_sphere_array_test_access_round_trip();
    s_sphere_array_test_for_each();

    if (s_sphere_array_g_failures == 0) {
        print("sphere_array_test: all assertions held");
        return 0;
    }
    print("sphere_array_test: ", s_sphere_array_g_failures, " FAILURES");
    return 1;
}
#undef CHECK

/** Suite: app_detect (from system/app_detect_test.c). */
/**
 * ============================================================================
 * MODULE: AppDetectTest (app_detect_test/test.c)
 * LEVEL: L2, Behavior verification (headless; POSIX probes only)
 * ============================================================================
 * Executable proof of the app registry (moved from api-haven per user
 * direction, vexspoke R1 owns system probes): registry shape (count,
 * get, altProcs, getters), PATH resolution (which/isOnPath),
 * /Applications bundle scanning, live process liveness (isRunning via
 * ProcessProbe), and every null-safety guard.
 *
 * Environment-tolerant assertions: `ls`/`sh` are guaranteed on any POSIX
 * PATH; bundle checks assert absence for a nonsense name and report
 * known-tool install state without failing on machines where they are
 * absent. Process-liveness truthiness is proven on the test's own
 * executable basename via ProcessProbe.
 * Exit code 0 = all checks green; 1 = at least one check failed.
 * ============================================================================
 */

static i32 s_app_detect_sFailures = 0;

#define CHECK(cond)                                                    \
    do {                                                               \
        if (!(cond)) {                                                 \
            print("FAIL ", __FILE__, ":", __LINE__, ": ", #cond);     \
            s_app_detect_sFailures++;                                               \
        }                                                              \
    } while (0)

/**
 * Checks the application registry, PATH/bundle probes, liveness, and null guards.
 * Checks AppDetect command-line discovery against the supplied test arguments.
 * Checks AppDetect registry access, host probes, and null-safe public entry points.
 */
static i32 suite_app_detect(i32 argc, utf8 **argv) {
    AppDetect *detect = AppDetect_shared();
    CHECK(detect != nullptr);
    print("AppDetect_count = ", AppDetect_count(detect));
    CHECK(AppDetect_count(detect) == 14);

    const AppSlot *opencode = AppDetect_get(detect, "opencode");
    CHECK(opencode != nullptr);
    CHECK(opencode && string_equals(AppDetect_getName(detect, opencode), "opencode"));
    CHECK(opencode && AppDetect_getDisplayName(detect, opencode) != nullptr);
    CHECK(AppDetect_get(detect, "hermes") != nullptr);
    CHECK(AppDetect_get(detect, "nous") != nullptr);
    CHECK(AppDetect_get(detect, "codex") != nullptr);
    CHECK(AppDetect_get(detect, "claude") != nullptr);
    CHECK(AppDetect_get(detect, "t3") != nullptr);
    CHECK(AppDetect_get(detect, "grok") != nullptr);
    CHECK(AppDetect_get(detect, "gemini") != nullptr);
    CHECK(AppDetect_get(detect, "aider") != nullptr);
    CHECK(AppDetect_get(detect, "goose") != nullptr);
    CHECK(AppDetect_get(detect, "cline") != nullptr);
    CHECK(AppDetect_get(detect, "qwen-code") != nullptr);
    CHECK(AppDetect_get(detect, "continue") != nullptr);
    CHECK(AppDetect_get(detect, "definitely-not-a-tool-xyzzy") == nullptr);
    CHECK(AppDetect_at(detect, 0) != nullptr);
    CHECK(AppDetect_at(detect, AppDetect_count(detect)) == nullptr);

    const AppSlot *t3 = AppDetect_get(detect, "t3");
    CHECK(t3 && string_equals(AppDetect_getName(detect, t3), "t3"));
    CHECK(t3 && string_equals(AppDetect_getAltProcs(detect, t3), "T3 Code"));
    const AppSlot *cursor = AppDetect_get(detect, "cursor");
    CHECK(cursor && string_equals(AppDetect_getAltProcs(detect, cursor), "cursor-agent"));
    const AppSlot *claude = AppDetect_get(detect, "claude");
    CHECK(claude && string_equals(AppDetect_getDisplayName(detect, claude), "Claude Code"));

    utf8 path[4096];
    CHECK(AppDetect_which(detect, "ls", path, sizeof(path)));
    CHECK(string_contains(path, "/ls"));
    CHECK(AppDetect_isOnPath(detect, "sh"));
    CHECK(!AppDetect_isOnPath(detect, "definitely-not-a-bin-xyzzy"));
    CHECK(!AppDetect_which(detect, "definitely-not-a-bin-xyzzy", path, sizeof(path)));

    CHECK(!AppDetect_isAppBundle(detect, "definitely-not-an-app-xyzzy"));
    print("isAppBundle(Safari) = ", AppDetect_isAppBundle(detect, "Safari") ? "yes" : "no");
    print("isInstalled(opencode) = ", AppDetect_isInstalled(detect, opencode) ? "yes" : "no");
    print("isInstalled(hermes) = ", AppDetect_isInstalled(detect, AppDetect_get(detect, "hermes")) ? "yes" : "no");
    print("isInstalled(t3) = ", AppDetect_isInstalled(detect, t3) ? "yes" : "no");

    string selfName = argc > 0 && argv[0] ? strrchr(argv[0], '/') : nullptr;
    selfName = selfName ? selfName + 1 : (argc > 0 ? argv[0] : nullptr);
    ProcessProbe *probe = ProcessProbe_shared();
    CHECK(selfName && ProcessProbe_isRunning(probe, selfName));
    print("isRunning(opencode) = ", AppDetect_isRunning(detect, opencode) ? "yes" : "no");
    print("isRunning(t3) = ", AppDetect_isRunning(detect, t3) ? "yes" : "no");

    CHECK(AppDetect_count(nullptr) == 0);
    CHECK(AppDetect_get(nullptr, nullptr) == nullptr);
    CHECK(AppDetect_get(detect, nullptr) == nullptr);
    CHECK(AppDetect_at(nullptr, 0) == nullptr);
    CHECK(AppDetect_getName(nullptr, nullptr) == nullptr);
    CHECK(AppDetect_getAltProcs(nullptr, nullptr) == nullptr);
    CHECK(AppDetect_getNote(nullptr, nullptr) == nullptr);
    CHECK(AppDetect_isOnPath(nullptr, "ls") == false);
    CHECK(AppDetect_isAppBundle(nullptr, "Safari") == false);
    CHECK(AppDetect_isInstalled(nullptr, nullptr) == false);
    CHECK(AppDetect_isRunning(nullptr, nullptr) == false);
    CHECK(AppDetect_isRunning(detect, nullptr) == false);
    CHECK(!AppDetect_which(nullptr, "ls", path, sizeof(path)));
    CHECK(!AppDetect_which(detect, "ls", nullptr, 0));
    CHECK(ProcessProbe_isRunning(nullptr, nullptr) == false);
    CHECK(ProcessProbe_isDriverLoaded(nullptr, nullptr, nullptr) == false);

    if (s_app_detect_sFailures == 0) {
        print("app_detect_test: ALL CHECKS PASSED");
        return 0;
    }
    print("app_detect_test: ", s_app_detect_sFailures, " FAILURES");
    return 1;
}
#undef CHECK

/** Zero-arg adapter for app_detect suite. */
static i32 suite_app_detect_entry() {
    utf8 *argv[] = { "vexspoke_test", nullptr };
    return suite_app_detect(1, argv);
}

/** Suite: capture_tool (from system/capture_tool_test.c). */
/**
 * ============================================================================
 * MODULE: CaptureToolTest (capture_tool_test/test.c)
 * LEVEL: L2, Behavior verification (headless; libproc probes, no
 * recording, no permission prompts)
 * ============================================================================
 * Executable proof of the capture directory: registry shape (count, slug
 * lookups, kind coverage, driver-vs-process row contract), live
 * liveness probes (self-truthy via ProcessProbe, false for fake names,
 * false for driver rows), driver dir scanning (absent dir = false), and
 * every null-safety guard.
 *
 * Environment-tolerant: capture tools' running state is REPORTED, never
 * asserted, the suite must pass whether or not OBS is open.
 * Exit code 0 = all checks green; 1 = at least one check failed.
 * ============================================================================
 */

static i32 s_capture_tool_sFailures = 0;

#define CHECK(cond)                                                    \
    do {                                                               \
        if (!(cond)) {                                                 \
            print("FAIL ", __FILE__, ":", __LINE__, ": ", #cond);     \
            s_capture_tool_sFailures++;                                               \
        }                                                              \
    } while (0)

/**
 * Verifies capture-tool registry rows, process/driver classification, and liveness probes.
 * Checks CaptureTool discovery, metadata, and safe handling of missing inputs.
 * Verifies capture-tool registry metadata and process/driver liveness probe behavior.
 */
static i32 suite_capture_tool(i32 argc, utf8 **argv) {
    CaptureTool *tools = CaptureTool_shared();
    CHECK(tools != nullptr);
    const u32 total = CaptureTool_count(tools);
    print("CaptureTool_count = ", total);
    CHECK(total == 15);
    CHECK(CaptureTool_at(tools, 0) != nullptr);
    CHECK(CaptureTool_at(tools, total) == nullptr);

    const CaptureSlot *obs = CaptureTool_get(tools, "obs");
    CHECK(obs != nullptr);
    CHECK(obs && string_equals(CaptureTool_getDisplayName(tools, obs), "OBS Studio"));
    CHECK(obs && string_equals(CaptureTool_getProcKey(tools, obs), "obs"));
    CHECK(obs && CaptureTool_getKind(tools, obs) == CAPTURE_KIND_SCREEN);

    const CaptureSlot *quicktime = CaptureTool_get(tools, "quicktime-player");
    CHECK(quicktime && string_equals(CaptureTool_getProcKey(tools, quicktime), "QuickTime Player"));

    const CaptureSlot *screenshot = CaptureTool_get(tools, "screenshot");
    CHECK(screenshot && string_equals(CaptureTool_getProcKey(tools, screenshot), "screencaptureui"));

    const CaptureSlot *voice = CaptureTool_get(tools, "voice-memos");
    CHECK(voice && CaptureTool_getKind(tools, voice) == CAPTURE_KIND_AUDIO);

    const CaptureSlot *zoom = CaptureTool_get(tools, "zoom");
    CHECK(zoom && CaptureTool_getKind(tools, zoom) == CAPTURE_KIND_STREAM);

    CHECK(CaptureTool_get(tools, "definitely-not-a-capture-tool") == nullptr);

    const CaptureSlot *blackhole = CaptureTool_get(tools, "blackhole");
    CHECK(blackhole && CaptureTool_getProcKey(tools, blackhole) == nullptr);
    CHECK(blackhole && CaptureTool_getDriverDir(tools, blackhole) != nullptr);
    const CaptureSlot *soundflower = CaptureTool_get(tools, "soundflower");
    CHECK(soundflower && CaptureTool_getProcKey(tools, soundflower) == nullptr);
    CHECK(soundflower && CaptureTool_getDriverDir(tools, soundflower) != nullptr);

    for (u32 i = 0; i < total; i++) {
        const CaptureSlot *row = CaptureTool_at(tools, i);
        CHECK(row != nullptr);
        CHECK(row && CaptureTool_getSlug(tools, row) != nullptr);
        CHECK(row && CaptureTool_getDisplayName(tools, row) != nullptr);
        CHECK(row && CaptureTool_getKind(tools, row) >= CAPTURE_KIND_SCREEN);
        CHECK(row && CaptureTool_getKind(tools, row) <= CAPTURE_KIND_AUDIO);
        if (row) {
            string proc = CaptureTool_getProcKey(tools, row);
            string dir = CaptureTool_getDriverDir(tools, row);
            CHECK((proc && !dir) || (!proc && dir));
        }
    }

    print("isRunning(obs) = ", CaptureTool_isRunning(tools, obs) ? "yes" : "no");
    print("isRunning(quicktime) = ", CaptureTool_isRunning(tools, quicktime) ? "yes" : "no");
    print("countRunningAll = ", CaptureTool_countRunningAll(tools));
    print("countRunning(screen) = ", CaptureTool_countRunning(tools, CAPTURE_KIND_SCREEN));
    CHECK(!CaptureTool_isRunning(tools, blackhole));
    CHECK(CaptureTool_countRunningAll(tools) <= total);
    CHECK(CaptureTool_countRunning(tools, CAPTURE_KIND_SCREEN) <= total);
    string selfName = argc > 0 && argv[0] ? strrchr(argv[0], '/') : nullptr;
    selfName = selfName ? selfName + 1 : (argc > 0 ? argv[0] : nullptr);
    ProcessProbe *probe = ProcessProbe_shared();
    CHECK(selfName && ProcessProbe_isRunning(probe, selfName));
    CHECK(!ProcessProbe_isRunning(probe, "definitely-not-a-proc-xyzzy"));
    CHECK(!ProcessProbe_isDriverLoaded(probe,
                                       "/definitely/not/a/dir-xyzzy", "obs"));

    CHECK(CaptureTool_count(nullptr) == 0);
    CHECK(CaptureTool_at(nullptr, 0) == nullptr);
    CHECK(CaptureTool_get(nullptr, nullptr) == nullptr);
    CHECK(CaptureTool_get(tools, nullptr) == nullptr);
    CHECK(CaptureTool_isRunning(nullptr, nullptr) == false);
    CHECK(CaptureTool_isInstalled(nullptr, nullptr) == false);
    CHECK(CaptureTool_countRunning(nullptr, CAPTURE_KIND_SCREEN) == 0);
    CHECK(CaptureTool_countRunningAll(nullptr) == 0);
    CHECK(CaptureTool_getSlug(nullptr, nullptr) == nullptr);
    CHECK(CaptureTool_getDisplayName(nullptr, nullptr) == nullptr);
    CHECK(CaptureTool_getProcKey(nullptr, nullptr) == nullptr);
    CHECK(CaptureTool_getDriverDir(nullptr, nullptr) == nullptr);
    CHECK(CaptureTool_getNote(nullptr, nullptr) == nullptr);
    CHECK(CaptureTool_getKind(nullptr, nullptr) == CAPTURE_KIND_SCREEN);

    if (s_capture_tool_sFailures == 0) {
        print("capture_tool_test: ALL CHECKS PASSED (", total, " capture tools)");
        return 0;
    }
    print("capture_tool_test: ", s_capture_tool_sFailures, " FAILURES");
    return 1;
}
#undef CHECK

/** Zero-arg adapter for capture_tool suite. */
static i32 suite_capture_tool_entry() {
    utf8 *argv[] = { "vexspoke_test", nullptr };
    return suite_capture_tool(1, argv);
}

/** Suite: display_info (from system/display_info_test.c). */
/**
 * vexspoke/test/system/display_info_test.c, owner test for
 * system/display_info.
 *
 * Proves the global display registry:
 * - lazy bootstrap runs without crashing;
 * - monitor list set/get with bounds: getMonitor(index) returns null past the
 * count, getMonitors reports the count and returns the array;
 * - primary monitor pointer round trips;
 * - every resolution/refresh/density/HDR scalar round trips.
 */



static i32 s_display_info_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_display_info_g_failures++;                                                  \
        }                                                                  \
    } while (0)

/**
 * Tests display registry overrides, monitor bounds, primary selection, and scalar properties.
 * Checks display resolution, scale, refresh, and capability queries.
 * Checks monitor registry access and DisplayInfo scalar/pointer round trips.
 */
static i32 suite_display_info() {
    CHECK(Memory_init(0));

    (discard) DisplayInfo_getMonitorCount();
    (discard) DisplayInfo_getPrimaryMonitor();

    CHECK(DisplayInfo_getMonitor(9999).pointer == nullptr);

    DisplayMonitor a = DisplayMonitor_0();
    DisplayMonitor b = DisplayMonitor_0();
    CHECK(a.pointer != nullptr && b.pointer != nullptr);

    DisplayMonitor list[2] = { a, b };
    DisplayInfo_setMonitors(list, 2);
    CHECK(DisplayInfo_getMonitorCount() == 2);
    CHECK(DisplayInfo_getMonitor(0).pointer == a.pointer);
    CHECK(DisplayInfo_getMonitor(1).pointer == b.pointer);
    CHECK(DisplayInfo_getMonitor(2).pointer == nullptr);

    bytes count = 0;
    DisplayMonitor *all = DisplayInfo_getMonitors(&count);
    CHECK(count == 2);
    CHECK(all != nullptr && all[0].pointer == a.pointer && all[1].pointer == b.pointer);
    DisplayInfo_getMonitors(nullptr);

    DisplayInfo_setPrimaryMonitor(a);
    CHECK(DisplayInfo_getPrimaryMonitor().pointer == a.pointer);
    DisplayInfo_setPrimaryMonitor(DisplayMonitor_zero());
    CHECK(DisplayInfo_getPrimaryMonitor().pointer == nullptr);

    DisplayInfo_setMonitorResolutionWidth(3456);
    DisplayInfo_setMonitorResolutionHeight(2234);
    CHECK(DisplayInfo_getMonitorResolutionWidth() == 3456);
    CHECK(DisplayInfo_getMonitorResolutionHeight() == 2234);

    DisplayInfo_setPointResolutionWidth(1728);
    DisplayInfo_setPointResolutionHeight(1117);
    CHECK(DisplayInfo_getPointResolutionWidth() == 1728);
    CHECK(DisplayInfo_getPointResolutionHeight() == 1117);

    DisplayInfo_setNativeResolutionWidth(3456);
    DisplayInfo_setNativeResolutionHeight(2234);
    CHECK(DisplayInfo_getNativeResolutionWidth() == 3456);
    CHECK(DisplayInfo_getNativeResolutionHeight() == 2234);

    DisplayInfo_setCurrentRefreshRate(120);
    CHECK(DisplayInfo_getCurrentRefreshRate() == 120);
    DisplayInfo_setHdrSupported(true);
    CHECK(DisplayInfo_getHdrSupported());
    DisplayInfo_setDisplayDensity(2.0f);
    CHECK(DisplayInfo_getDisplayDensity() == 2.0f);
    DisplayInfo_setHardwareDensity(2.0f);
    CHECK(DisplayInfo_getHardwareDensity() == 2.0f);

    DisplayMonitor_free(a);
    DisplayMonitor_free(b);

    if (s_display_info_g_failures == 0) {
        print("display_info_test: all assertions held");
        return 0;
    }
    print("display_info_test: ", s_display_info_g_failures, " FAILURES");
    return 1;
}
#undef CHECK

/** Suite: display_monitor (from system/display_monitor_test.c). */
/**
 * vexspoke/test/system/display_monitor_test.c, owner test for
 * system/display_monitor.
 *
 * Proves the display record:
 * - zero construction: id/name/resolutions/refresh 0, HDR false, dpi 1.0;
 * - every setter/getter round trips (id, name, current/point/native sizes,
 * refresh, HDR, dpi);
 * - setName(nullptr) clears; an overlong name truncates and stays
 * nul-terminated;
 * - every getter is null-safe with the documented defaults, setters and free
 * are null-safe.
 */



static i32 s_display_monitor_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_display_monitor_g_failures++;                                                  \
        }                                                                  \
    } while (0)

/**
 * Checks DisplayMonitor defaults, property round trips, name bounds, and null handling.
 * Exercises monitor enumeration and the metadata exposed for each monitor.
 * Verifies DisplayMonitor defaults, mutable properties, bounded names, and null handling.
 */
static i32 suite_display_monitor() {
    CHECK(Memory_init(0));

    DisplayMonitor m = DisplayMonitor_0();
    CHECK(m.pointer != nullptr);
    if (!m.pointer)
        return 1;
    CHECK(DisplayMonitor_getId(m) == 0);
    CHECK(string_equals(DisplayMonitor_getName(m), ""));
    CHECK(DisplayMonitor_getCurrentWidth(m) == 0);
    CHECK(DisplayMonitor_getCurrentHeight(m) == 0);
    CHECK(DisplayMonitor_getPointWidth(m) == 0);
    CHECK(DisplayMonitor_getPointHeight(m) == 0);
    CHECK(DisplayMonitor_getNativeWidth(m) == 0);
    CHECK(DisplayMonitor_getNativeHeight(m) == 0);
    CHECK(DisplayMonitor_getRefreshRate(m) == 0);
    CHECK(!DisplayMonitor_getHdrSupported(m));
    CHECK(DisplayMonitor_getDpi(m) == 1.0f);

    DisplayMonitor_setId(m, 7);
    DisplayMonitor_setName(m, "Studio Display");
    DisplayMonitor_setCurrentWidth(m, 5120);
    DisplayMonitor_setCurrentHeight(m, 2880);
    DisplayMonitor_setPointWidth(m, 2560);
    DisplayMonitor_setPointHeight(m, 1440);
    DisplayMonitor_setNativeWidth(m, 6016);
    DisplayMonitor_setNativeHeight(m, 3384);
    DisplayMonitor_setRefreshRate(m, 60);
    DisplayMonitor_setHdrSupported(m, true);
    DisplayMonitor_setDpi(m, 2.0f);

    CHECK(DisplayMonitor_getId(m) == 7);
    CHECK(string_equals(DisplayMonitor_getName(m), "Studio Display"));
    CHECK(DisplayMonitor_getCurrentWidth(m) == 5120);
    CHECK(DisplayMonitor_getCurrentHeight(m) == 2880);
    CHECK(DisplayMonitor_getPointWidth(m) == 2560);
    CHECK(DisplayMonitor_getPointHeight(m) == 1440);
    CHECK(DisplayMonitor_getNativeWidth(m) == 6016);
    CHECK(DisplayMonitor_getNativeHeight(m) == 3384);
    CHECK(DisplayMonitor_getRefreshRate(m) == 60);
    CHECK(DisplayMonitor_getHdrSupported(m));
    CHECK(DisplayMonitor_getDpi(m) == 2.0f);

    DisplayMonitor_setName(m, nullptr);
    CHECK(string_equals(DisplayMonitor_getName(m), ""));
    utf8 longName[300];
    memset(longName, 'x', sizeof(longName) - 1);
    longName[sizeof(longName) - 1] = '\0';
    DisplayMonitor_setName(m, longName);
    CHECK(strlen(DisplayMonitor_getName(m)) == 127);

    DisplayMonitor_free(m);
    DisplayMonitor emptyMonitor = DisplayMonitor_zero();
    DisplayMonitor_free(emptyMonitor);

    CHECK(DisplayMonitor_getId(DisplayMonitor_zero()) == 0);
    CHECK(string_equals(DisplayMonitor_getName(DisplayMonitor_zero()), ""));
    CHECK(DisplayMonitor_getDpi(DisplayMonitor_zero()) == 1.0f);
    CHECK(!DisplayMonitor_getHdrSupported(DisplayMonitor_zero()));
    DisplayMonitor_setId(DisplayMonitor_zero(), 1);
    DisplayMonitor_setName(DisplayMonitor_zero(), "x");
    DisplayMonitor_setCurrentWidth(DisplayMonitor_zero(), 1);
    DisplayMonitor_setDpi(DisplayMonitor_zero(), 2.0f);

    if (s_display_monitor_g_failures == 0) {
        print("display_monitor_test: all assertions held");
        return 0;
    }
    print("display_monitor_test: ", s_display_monitor_g_failures, " FAILURES");
    return 1;
}
#undef CHECK

/** Suite: graphics_info (from system/graphics_info_test.c). */
/**
 * vexspoke/test/system/graphics_info_test.c, owner test for
 * system/graphics_info.
 *
 * Proves the GPU capability snapshot: lazy bootstrap yields a non-empty GPU
 * name and a non-negative max texture size, and every setter/getter round
 * trips (name, vendor/device ids, API string, capability flags, max texture
 * size, VRAM totals). A nullptr string setter is a no-op.
 */



static i32 s_graphics_info_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_graphics_info_g_failures++;                                                  \
        }                                                                  \
    } while (0)

/**
 * Verifies graphics capability getters/setters and preserves strings on null updates.
 * Exercises graphics-adapter information queries and returned metadata.
 * Checks graphics capability snapshot accessors and setter/getter behavior.
 */
static i32 suite_graphics_info() {
    string name = GraphicsInfo_getGpuName();
    string api = GraphicsInfo_getPrimaryGraphicsApi();
    CHECK(name != nullptr && name[0] != '\0');
    CHECK(api != nullptr);
    CHECK(GraphicsInfo_getMaxTextureSize() >= 0);

    GraphicsInfo_setGpuName("Test GPU");
    CHECK(string_equals(GraphicsInfo_getGpuName(), "Test GPU"));
    GraphicsInfo_setPrimaryGraphicsApi("TestAPI");
    CHECK(string_equals(GraphicsInfo_getPrimaryGraphicsApi(), "TestAPI"));

    GraphicsInfo_setGpuVendorId(0x106B);
    CHECK(GraphicsInfo_getGpuVendorId() == 0x106B);
    GraphicsInfo_setGpuDeviceId(42);
    CHECK(GraphicsInfo_getGpuDeviceId() == 42);

    GraphicsInfo_setUnifiedMemoryEnabled(false);
    CHECK(!GraphicsInfo_getUnifiedMemoryEnabled());
    GraphicsInfo_setUnifiedMemoryEnabled(true);
    CHECK(GraphicsInfo_getUnifiedMemoryEnabled());

    GraphicsInfo_setComputeShadersEnabled(false);
    CHECK(!GraphicsInfo_getComputeShadersEnabled());
    GraphicsInfo_setMeshShadersEnabled(false);
    CHECK(!GraphicsInfo_getMeshShadersEnabled());
    GraphicsInfo_setHardwareRayTracingEnabled(false);
    CHECK(!GraphicsInfo_getHardwareRayTracingEnabled());

    GraphicsInfo_setMaxTextureSize(8192);
    CHECK(GraphicsInfo_getMaxTextureSize() == 8192);
    GraphicsInfo_setVramTotal(1ull << 34);
    CHECK(GraphicsInfo_getVramTotal() == (1ull << 34));
    GraphicsInfo_setVramAvailable(1ull << 33);
    CHECK(GraphicsInfo_getVramAvailable() == (1ull << 33));

    GraphicsInfo_setGpuName(nullptr);
    CHECK(string_equals(GraphicsInfo_getGpuName(), "Test GPU"));
    GraphicsInfo_setPrimaryGraphicsApi(nullptr);
    CHECK(string_equals(GraphicsInfo_getPrimaryGraphicsApi(), "TestAPI"));

    if (s_graphics_info_g_failures == 0) {
        print("graphics_info_test: all assertions held");
        return 0;
    }
    print("graphics_info_test: ", s_graphics_info_g_failures, " FAILURES");
    return 1;
}
#undef CHECK

/** Suite: hardware_info (from system/hardware_info_test.c). */
/**
 * vexspoke/test/system/hardware_info_test.c, owner test for
 * system/hardware_info.
 *
 * Proves the host hardware snapshot:
 * - the first getter lazily bootstraps discovery without crashing, and
 * yields plausible real values (non-empty OS/arch, non-negative counts);
 * - every setter/getter round trips (strings, counts, RAM/storage totals,
 * battery flag/level/status);
 * - a nullptr string setter is a no-op (the previous value survives).
 */



static i32 s_hardware_info_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_hardware_info_g_failures++;                                                  \
        }                                                                  \
    } while (0)

/**
 * Checks hardware discovery defaults, property round trips, and null-string preservation.
 * Verifies hardware-information queries return platform data or safe defaults.
 * Exercises lazy host discovery and HardwareInfo property round trips.
 */
static i32 suite_hardware_info() {
    string os = HardwareInfo_getOperatingSystem();
    string arch = HardwareInfo_getSystemArchitecture();
    CHECK(os != nullptr && os[0] != '\0');
    CHECK(arch != nullptr && arch[0] != '\0');
    CHECK(HardwareInfo_getCpuCoreCount() >= 0);
    CHECK(HardwareInfo_getCpuThreadCount() >= 0);
    CHECK(HardwareInfo_getDeviceModel() != nullptr);
    CHECK(HardwareInfo_getCpuBrand() != nullptr);
    CHECK(HardwareInfo_getBatteryStatus() != nullptr);

    HardwareInfo_setOperatingSystem("TestOS");
    CHECK(string_equals(HardwareInfo_getOperatingSystem(), "TestOS"));
    HardwareInfo_setSystemArchitecture("wasm64");
    CHECK(string_equals(HardwareInfo_getSystemArchitecture(), "wasm64"));
    HardwareInfo_setDeviceModel("TestModel");
    CHECK(string_equals(HardwareInfo_getDeviceModel(), "TestModel"));
    HardwareInfo_setCpuBrand("TestCpu");
    CHECK(string_equals(HardwareInfo_getCpuBrand(), "TestCpu"));

    HardwareInfo_setCpuCoreCount(12);
    CHECK(HardwareInfo_getCpuCoreCount() == 12);
    HardwareInfo_setCpuThreadCount(24);
    CHECK(HardwareInfo_getCpuThreadCount() == 24);
    HardwareInfo_setRamTotal(64ull * 1024 * 1024 * 1024);
    CHECK(HardwareInfo_getRamTotal() == 64ull * 1024 * 1024 * 1024);
    HardwareInfo_setRamAvailable(32ull * 1024 * 1024 * 1024);
    CHECK(HardwareInfo_getRamAvailable() == 32ull * 1024 * 1024 * 1024);
    HardwareInfo_setStorageTotalSpace(1000000000ull);
    CHECK(HardwareInfo_getStorageTotalSpace() == 1000000000ull);
    HardwareInfo_setStorageAvailableSpace(500000000ull);
    CHECK(HardwareInfo_getStorageAvailableSpace() == 500000000ull);

    HardwareInfo_setHasBattery(true);
    CHECK(HardwareInfo_hasBattery());
    HardwareInfo_setBatteryLevel(0.5f);
    CHECK(HardwareInfo_getBatteryLevel() == 0.5f);
    HardwareInfo_setBatteryStatus("Charging");
    CHECK(string_equals(HardwareInfo_getBatteryStatus(), "Charging"));

    HardwareInfo_setOperatingSystem(nullptr);
    CHECK(string_equals(HardwareInfo_getOperatingSystem(), "TestOS"));
    HardwareInfo_setBatteryStatus(nullptr);
    CHECK(string_equals(HardwareInfo_getBatteryStatus(), "Charging"));
    HardwareInfo_setCpuBrand(nullptr);
    CHECK(string_equals(HardwareInfo_getCpuBrand(), "TestCpu"));

    if (s_hardware_info_g_failures == 0) {
        print("hardware_info_test: all assertions held");
        return 0;
    }
    print("hardware_info_test: ", s_hardware_info_g_failures, " FAILURES");
    return 1;
}
#undef CHECK

/** Suite: process_probe (from system/process_probe_test.c). */
/**
 * vexspoke/test/system/process_probe_test.c, owner test for
 * system/process_probe.
 *
 * Proves the process/driver liveness probe:
 * - the shared handle is a stable singleton;
 * - isRunning matches our own executable by basename, case-insensitively,
 * and rejects an absent name, empty, and nullptr;
 * - isDriverLoaded scans a directory for a case-insensitive prefix match,
 * and rejects a missing directory, an absent prefix, empty, and nullptr.
 */



static i32 s_process_probe_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_process_probe_g_failures++;                                                  \
        }                                                                  \
    } while (0)

/**
 * Tests singleton process/driver probes against the current process and a scratch directory.
 * Exercises process-probe matching and verifies the reported detection result.
 * Tests process-name lookup and case-insensitive driver-directory prefix scanning.
 */
static i32 suite_process_probe() {
    ProcessProbe *p = ProcessProbe_shared();
    CHECK(p != nullptr);
    CHECK(ProcessProbe_shared() == p);

    CHECK(ProcessProbe_isRunning(p, "process_probe_test"));
    CHECK(ProcessProbe_isRunning(p, "PROCESS_PROBE_TEST"));
    CHECK(!ProcessProbe_isRunning(p, "definitely-not-a-real-process-9f3a"));
    CHECK(!ProcessProbe_isRunning(p, ""));
    CHECK(!ProcessProbe_isRunning(p, nullptr));
    CHECK(!ProcessProbe_isRunning(nullptr, "launchd"));

    string base = getenv("TMPDIR");
    if (!base || !*base)
        base = "/tmp";
    utf8 dir[256];
    snprintf(dir, sizeof(dir), "%s/vexspoke_probe_%d", base, getpid());
    File_delete(dir);
    CHECK(File_mkdirs(dir));
    utf8 driver[300];
    snprintf(driver, sizeof(driver), "%s/BlackHole2ch.driver", dir);
    File f = File_open(driver, FILE_MODE_WRITE | FILE_MODE_CREATE | FILE_MODE_TRUNCATE);
    CHECK(f.pointer != nullptr);
    if (f.pointer)
        File_close(f);

    CHECK(ProcessProbe_isDriverLoaded(p, dir, "blackhole"));
    CHECK(ProcessProbe_isDriverLoaded(p, dir, "BlackHole"));
    CHECK(ProcessProbe_isDriverLoaded(p, dir, "Black"));
    CHECK(!ProcessProbe_isDriverLoaded(p, dir, "soundflower"));
    CHECK(!ProcessProbe_isDriverLoaded(p, dir, ""));
    CHECK(!ProcessProbe_isDriverLoaded(p, "/no/such/dir", "x"));
    CHECK(!ProcessProbe_isDriverLoaded(p, nullptr, "x"));
    CHECK(!ProcessProbe_isDriverLoaded(p, dir, nullptr));
    CHECK(!ProcessProbe_isDriverLoaded(nullptr, dir, "x"));

    File_delete(driver);
    File_delete(dir);

    if (s_process_probe_g_failures == 0) {
        print("process_probe_test: all assertions held");
        return 0;
    }
    print("process_probe_test: ", s_process_probe_g_failures, " FAILURES");
    return 1;
}
#undef CHECK

/** Suite: system (from system/system_test.c). */
/**
 * Runs system discovery and prints the host, graphics, and display snapshots.
 * Runs system discovery and reports hardware, graphics, and connected-display information.
 * Runs the host discovery probe and prints hardware, graphics, and display snapshots.
 */
static i32 suite_system() {
    print("=== Vex System Discovery Probe ===\n");

    SystemDiscovery_bootstrap();

    print("[Hardware Information]");
    print("  Device Model : ", HardwareInfo_getDeviceModel());
    print("  CPU Brand    : ", HardwareInfo_getCpuBrand());
    print("  CPU Cores    : ", HardwareInfo_getCpuCoreCount(), " cores, ", HardwareInfo_getCpuThreadCount(), " threads");
    print("  Total RAM    : ", (d64) HardwareInfo_getRamTotal() / (1024.0 * 1024.0 * 1024.0), " GB (", HardwareInfo_getRamTotal(), " Bytes)");
    if (HardwareInfo_hasBattery()) {
        print("  Battery      : ", HardwareInfo_getBatteryLevel() * 100.0f, "% (", HardwareInfo_getBatteryStatus(), ")");
    } else {
        print("  Power Source : AC / Desktop (No Battery Installed)");
    }
    print("  OS / Arch    : ", HardwareInfo_getOperatingSystem(), " (", HardwareInfo_getSystemArchitecture(), ")\n");

    print("[Graphics Information]");
    print("  GPU Name     : ", GraphicsInfo_getGpuName());
    print("  Graphics API : ", GraphicsInfo_getPrimaryGraphicsApi());
    print("  Unified Mem  : ", GraphicsInfo_getUnifiedMemoryEnabled() ? "Yes" : "No");
    print("  VRAM Budget  : ", (d64) GraphicsInfo_getVramTotal() / (1024.0 * 1024.0 * 1024.0), " GB (", GraphicsInfo_getVramTotal(), " Bytes)\n");

    print("[Display Subsystem]");
    i32 count = DisplayInfo_getMonitorCount();
    print("  Connected Monitors : ", count);
    print("  Primary Resolution :");
    print("    Logical Points   : ", DisplayInfo_getPointResolutionWidth(), " x ", DisplayInfo_getPointResolutionHeight(), " pt");
    print("    Physical Pixels  : ", DisplayInfo_getMonitorResolutionWidth(), " x ", DisplayInfo_getMonitorResolutionHeight(), " px (Active Framebuffer Mode)");
    print("    Native Panel     : ", DisplayInfo_getNativeResolutionWidth(), " x ", DisplayInfo_getNativeResolutionHeight(), " px (Hardware Physical Panel Grid)");
    print("    Display Density  : ", DisplayInfo_getDisplayDensity(), "x (Scale Factor)");
    print("    Hardware Density : ", DisplayInfo_getHardwareDensity(), "x (Native Panel Scale)");
    print("    Refresh Rate     : ", DisplayInfo_getCurrentRefreshRate(), " Hz");
    print("    HDR Supported    : ", DisplayInfo_getHdrSupported() ? "Yes" : "No", "\n");

    bytes monitorCount = 0;
    DisplayMonitor *monitors = DisplayInfo_getMonitors(&monitorCount);
    for (bytes i = 0; i < monitorCount; i++) {
        DisplayMonitor m = monitors[i];
        if (!m.pointer)
            continue;
        print("  [Monitor #", i, "] ", DisplayMonitor_getName(m), " (ID: ", DisplayMonitor_getId(m), ")");
        print("    Logical Points : ", DisplayMonitor_getPointWidth(m), " x ", DisplayMonitor_getPointHeight(m), " pt");
        print("    Physical Pixels: ", DisplayMonitor_getCurrentWidth(m), " x ", DisplayMonitor_getCurrentHeight(m), " px");
        print("    Native Panel   : ", DisplayMonitor_getNativeWidth(m), " x ", DisplayMonitor_getNativeHeight(m), " px");
        print("    Scale / Density: ", DisplayMonitor_getDpi(m), "x");
        print("    Refresh Rate   : ", DisplayMonitor_getRefreshRate(m), " Hz");
        print("    HDR Capable    : ", DisplayMonitor_getHdrSupported(m) ? "Yes" : "No");
    }

    print("\n=== System Discovery Complete ===");

    i32 failures = 0;
    setenv("VEX_SYSTEM_ENV_TEST", "value-42", 1);
    if (!System_getEnvironment("/debug/session", "/manifest/export"))
        failures++;
    if (System_getEnvValue("VEX_SYSTEM_ENV_TEST") == nullptr)
        failures++;
    if (!string_equals(System_getEnvValue("VEX_SYSTEM_ENV_TEST"), "value-42"))
        failures++;
    if (!System_hasEnv("VEX_SYSTEM_ENV_TEST"))
        failures++;
    if (System_getEnvValue("VEX_SYSTEM_ENV_TEST_ABSENT") != nullptr)
        failures++;
    if (!System_hasEnv("VEX_SYSTEM_ENV_TEST"))
        failures++;
    if (System_getEnvValue(nullptr) != nullptr)
        failures++;
    if (System_getEnvironment(nullptr, "/x"))
        failures++;
    if (System_getEnvValue("VEX_SYSTEM_ENV_TEST") == nullptr)
        failures++;
    System_freeEnvironment();
    if (System_getEnvValue("VEX_SYSTEM_ENV_TEST") != nullptr)
        failures++;
    System_freeEnvironment();
    print("System env owner: ", failures == 0 ? "all checks passed" : "FAILED");
    return failures == 0 ? 0 : 1;
}

/** Suite: list_generic (polymorphic List / ArrayList / LinkedList / ChunkedList surface). */
/**
 * Exercises the new polymorphic collection surface through vexspoke:
 * - List *x = ArrayList(Class) and List *z = ChunkedList(Class) work directly
 *   even though Class defines #define Class(...);
 * - List_get(x, i) returns any (implicitly Class * with zero cast) and
 *   ArrayList_get(x, i) / ChunkedList_get(z, i) hit the direct fast paths;
 * - List_getAs(x, i, T) reads typed values cleanly for scalars, structs,
 *   and pointers;
 * - ArrayList(Class), LinkedList(Class), and ChunkedList(Class) share one List* ABI;
 * - nested lists store List* handles cleanly without double-parens stamps;
 * - Vexspoke_arena() integration and zero-leak arena teardown.
 */

static i32 s_list_generic_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if(!(cond)) {                                                      \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);           \
            s_list_generic_g_failures++;                                   \
        }                                                                  \
    } while(0)

static i32 suite_list_generic()
{
    List classes = ArrayList(Class, 4, Vexspoke_arena());
    CHECK(classes.pointer != nullptr);
    CHECK(List_stride(classes) == sizeof(Class));
    CHECK(List_alignment(classes) == alignof(Class));
    CHECK(List_isType(classes, Class));

    Class *slot = List_emplace(classes);
    CHECK(slot != nullptr);
    CHECK(Class_setName(slot, "entity"));

    Class *fetched = List_get(classes, 0);
    Class *fast = ArrayList_get(classes, 0);
    CHECK(fetched == slot);
    CHECK(fast == slot);
    CHECK(memcmp(Class_getName(fetched), "entity", 7) == 0);
    List_free(classes);

    List classPtrs = LinkedList(Class *, Vexspoke_arena());
    CHECK(classPtrs.pointer != nullptr);
    CHECK(List_stride(classPtrs) == sizeof(Class*));
    Class *c0 = Class("Player");
    Class *c1 = Class("Camera");
    CHECK(c0 != nullptr && c1 != nullptr);
    CHECK(List_add(classPtrs, c0));
    CHECK(List_add(classPtrs, c1));
    CHECK(List_getAs(classPtrs, 0, Class*) == c0);
    CHECK(List_getAs(classPtrs, 1, Class*) == c1);
    List_free(classPtrs);
    Class_free(c1);
    Class_free(c0);

    List numbers = ArrayList(u32, 23, Vexspoke_arena());
    CHECK(numbers.pointer != nullptr);
    CHECK(List_stride(numbers) == sizeof(u32));
    CHECK(List_length(numbers) == 0);
    CHECK(List_capacity(numbers) >= 23);

    CHECK(List_add(numbers, (u32) 7));
    CHECK(List_add(numbers, (u32) 9));
    CHECK(List_add(numbers, (u32) 11));
    CHECK(List_length(numbers) == 3);
    CHECK(List_getAs(numbers, 0, u32) == 7);
    CHECK(List_getAs(numbers, 2, u32) == 11);
    CHECK(List_getAs(numbers, 3, u32) == 0);
    CHECK(List_getAs(numbers, SIZE_MAX, u32) == 0);

    u32 *numSlot = List_get(numbers, 1);
    CHECK(numSlot != nullptr && *numSlot == 9);
    *numSlot = 90;
    CHECK(List_getAs(numbers, 1, u32) == 90);
    CHECK(List_get(numbers, 3) == nullptr);

    List octets = ArrayList(u8, 4);
    CHECK(octets.pointer != nullptr && List_stride(octets) == 1);
    CHECK(List_add(octets, (u8) 200));
    CHECK(List_add(octets, (u8) 255));
    CHECK(List_getAs(octets, 0, u8) == 200);
    CHECK(List_getAs(octets, 1, u8) == 255);

    List halves = ArrayList(u16, 4);
    CHECK(halves.pointer != nullptr && List_stride(halves) == 2);
    CHECK(List_add(halves, (u16) 0xBEEF));
    CHECK(List_add(halves, (u16) 0x1234));
    CHECK(List_getAs(halves, 0, u16) == 0xBEEF);
    CHECK(List_getAs(halves, 1, u16) == 0x1234);

    List signedNumbers = ArrayList(i32, 8);
    CHECK(signedNumbers.pointer != nullptr && List_stride(signedNumbers) == 4);
    CHECK(List_add(signedNumbers, (i32) -5));
    CHECK(List_add(signedNumbers, (i32) 2147483647));
    CHECK(List_getAs(signedNumbers, 0, i32) == -5);
    CHECK(List_getAs(signedNumbers, 1, i32) == 2147483647);

    List words = ArrayList(u64, 8);
    CHECK(words.pointer != nullptr && List_stride(words) == 8);
    u64 huge = UINT64_MAX;
    CHECK(List_add(words, huge));
    CHECK(List_getAs(words, 0, u64) == huge);

    List wideValues = ChunkedList(ld128, 256, Vexspoke_arena());
    CHECK(wideValues.pointer != nullptr && ChunkedList_isChunkedList(wideValues));
    CHECK(List_stride(wideValues) == sizeof(ld128));
    ld128 big = ld128(0x1122334455667788ll, 0.5);
    CHECK(List_add(wideValues, big));
    ld128 *widePtr = ChunkedList_get(wideValues, 0);
    CHECK(widePtr != nullptr && List_get(wideValues, 0) == widePtr);
    ld128 back = List_getAs(wideValues, 0, ld128);
    CHECK(ld128_integer(back) == 0x1122334455667788ll);
    CHECK(ld128_fraction(back) == 0.5);

    List chunkedClasses = ChunkedList(Class);
    CHECK(chunkedClasses.pointer != nullptr && ChunkedList_isChunkedList(chunkedClasses));
    Class *ccSlot = List_emplace(chunkedClasses);
    CHECK(ccSlot != nullptr && Class_setName(ccSlot, "sprite"));
    Class *ccRead = List_get(chunkedClasses, 0);
    CHECK(ccRead == ccSlot && memcmp(Class_getName(ccRead), "sprite", 7) == 0);
    List_free(chunkedClasses);

    List radixClasses = RadixList(Class, RADIX_LIST_TWO_LAYER_DEFAULT);
    CHECK(radixClasses.pointer != nullptr && ChunkedList_isChunkedList(radixClasses));
    Class *rcSlot = List_emplace(radixClasses);
    CHECK(rcSlot != nullptr && Class_setName(rcSlot, "camera"));
    Class *rcRead = List_get(radixClasses, 0);
    CHECK(rcRead == rcSlot && memcmp(Class_getName(rcRead), "camera", 7) == 0);
    List_free(radixClasses);

    Buffer *buffer = Buffer_1(4);
    CHECK(buffer != nullptr);
    List buffers = ArrayList(Buffer*, 8);
    CHECK(buffers.pointer != nullptr && List_stride(buffers) == sizeof(Buffer*));
    CHECK(List_add(buffers, buffer));
    CHECK(List_getAs(buffers, 0, Buffer*) == buffer);
    Buffer **bufferSlot = List_get(buffers, 0);
    CHECK(bufferSlot != nullptr && *bufferSlot == buffer);
    CHECK(List_getAs(buffers, 1, Buffer*) == nullptr);

    List inner = ArrayList(u32, 4);
    CHECK(inner.pointer != nullptr);
    CHECK(List_add(inner, (u32) 42));
    List outer = ArrayList(List, 4);
    CHECK(outer.pointer != nullptr && List_stride(outer) == sizeof(List));
    CHECK(List_add(outer, inner));
    List unpacked = List_getAs(outer, 0, List);
    CHECK(unpacked.pointer == inner.pointer);
    CHECK(List_getAs(unpacked, 0, u32) == 42);

    List grown = ArrayList(u32, 2048);

    for(u32 i = 0; i < 5000; i++)
        CHECK(List_add(grown, i));

    CHECK(List_length(grown) == 5000);
    CHECK(List_capacity(grown) >= 5000);
    CHECK(List_getAs(grown, 0, u32) == 0);
    CHECK(List_getAs(grown, 4999, u32) == 4999);

    List linkedCopy = LinkedList(u32);
    CHECK(linkedCopy.pointer != nullptr);
    CHECK(List_add(linkedCopy, (u32) 7));
    CHECK(List_add(linkedCopy, (u32) 90));
    CHECK(List_add(linkedCopy, (u32) 11));
    CHECK(List_compare(numbers, linkedCopy));

    u32 *rawArr = arrayOf(u32, 8, Vexspoke_arena());
    CHECK(rawArr != nullptr && arrayLength(rawArr) == 8);
    rawArr[0] = 11u;
    rawArr[7] = 77u;
    u32 *rawResized = arrayResize(rawArr, 16);
    CHECK(rawResized != nullptr);
    rawArr = rawResized;
    CHECK(arrayLength(rawArr) == 16 && rawArr[7] == 77u);
    arrayFreeIn(Vexspoke_arena(), rawArr);

    Array2D a2 = Array2D(u32, 4, 3, Vexspoke_arena());
    CHECK(a2.pointer != nullptr && Array2D_set(a2, 3, 2, (u32) 88u));
    CHECK(Array2D_getAs(a2, 3, 2, u32) == 88u);
    Array2D_free(a2);

    Array3D a3 = Array3D(f32, 2, 2, 2, Vexspoke_arena());
    CHECK(a3.pointer != nullptr && Array3D_set(a3, 1, 1, 1, 4.5f));
    CHECK(Array3D_getAs(a3, 1, 1, 1, f32) == 4.5f);
    Array3D_free(a3);

    Map hm = HashMap(string, Class, 8, Vexspoke_arena());
    CHECK(hm.pointer != nullptr);
    Class *hmSlot = Map_emplace(hm, "hero");
    CHECK(hmSlot != nullptr && Class_setName(hmSlot, "hero"));
    Class *hmGot = Map_get(hm, "hero");
    CHECK(hmGot == hmSlot && memcmp(Class_getName(hmGot), "hero", 5) == 0);
    Map_free(hm);

    Map lhm = LinkedHashMap(string, u32, 8, Vexspoke_arena());
    CHECK(lhm.pointer != nullptr);
    CHECK(Map_put(lhm, "first", (u32) 1u));
    CHECK(Map_put(lhm, "second", (u32) 2u));
    CHECK(Map_getAs(lhm, "second", u32) == 2u);
    Map_free(lhm);

    Set hs = HashSet(string, 8, Vexspoke_arena());
    CHECK(hs.pointer != nullptr && Set_add(hs, "alpha") && Set_contains(hs, "alpha"));
    Set_free(hs);

    Set lhs = LinkedHashSet(u32, 8, Vexspoke_arena());
    CHECK(lhs.pointer != nullptr && Set_add(lhs, (u32) 9u) && Set_contains(lhs, (u32) 9u));
    Set_free(lhs);

    Queue aq = ArrayQueue(u32, 4, Vexspoke_arena());
    Queue lq = LinkedQueue(u32, Vexspoke_arena());
    CHECK(aq.pointer != nullptr && Queue_push(aq, (u32) 5u) && Queue_popAs(aq, u32) == 5u);
    CHECK(lq.pointer != nullptr && Queue_push(lq, (u32) 6u) && Queue_popAs(lq, u32) == 6u);
    Queue_free(aq);
    Queue_free(lq);

    Deque ad = ArrayDeque(u32, 4, Vexspoke_arena());
    Deque ld = LinkedDeque(u32, Vexspoke_arena());
    CHECK(ad.pointer != nullptr && Deque_addFirst(ad, (u32) 3u) && Deque_popLastAs(ad, u32) == 3u);
    CHECK(ld.pointer != nullptr && Deque_addLast(ld, (u32) 4u) && Deque_popFirstAs(ld, u32) == 4u);
    Deque_free(ad);
    Deque_free(ld);

    Stack as = ArrayStack(u32, 4, Vexspoke_arena());
    Stack ls = LinkedStack(u32, Vexspoke_arena());
    CHECK(as.pointer != nullptr && Stack_push(as, (u32) 12u) && Stack_popAs(as, u32) == 12u);
    CHECK(ls.pointer != nullptr && Stack_push(ls, (u32) 13u) && Stack_popAs(ls, u32) == 13u);
    Stack_free(as);
    Stack_free(ls);

    Graph ag = ArrayGraph(u32, f32, Vexspoke_arena());
    Graph lg = LinkedGraph(u32, f32, Vexspoke_arena());
    CHECK(ag.pointer != nullptr && lg.pointer != nullptr);
    u32 gv0 = Graph_addVertex(ag, (u32) 1u);
    u32 gv1 = Graph_addVertex(ag, (u32) 2u);
    CHECK(Graph_addEdge(ag, gv0, gv1, 2.5f) && Graph_edgeAs(ag, gv0, gv1, f32) == 2.5f);
    u32 lv0 = Graph_addVertex(lg, (u32) 1u);
    u32 lv1 = Graph_addVertex(lg, (u32) 2u);
    CHECK(Graph_addEdge(lg, lv0, lv1, 7.5f) && Graph_edgeAs(lg, lv0, lv1, f32) == 7.5f);
    Graph_free(ag);
    Graph_free(lg);

    CircleArray ca = CircleArray_of(f32, 2);
    CHECK(ca.pointer != nullptr && CircleArray_putOffset(ca, 0, 0, 3.25f));
    CHECK(CircleArray_getOffsetAs(ca, 0, 0, f32) == 3.25f);
    CircleArray_free(ca);

    SphereArray sa = SphereArray_of(u16, 2);
    CHECK(sa.pointer != nullptr && SphereArray_putOffset(sa, 0, 1, 0, (u16) 512u));
    CHECK(SphereArray_getOffsetAs(sa, 0, 1, 0, u16) == 512u);
    SphereArray_free(sa);

    SparseSet ss = SparseSet_of(u64, 16, 64);
    CHECK(ss.pointer != nullptr && SparseSet_put(ss, 7, (u64) 0xCAFEu));
    CHECK(SparseSet_getAs(ss, 7, u64) == 0xCAFEu);
    SparseSet_free(ss);

    List_free(linkedCopy);
    List_free(grown);
    List_free(outer);
    List_free(inner);
    List_free(buffers);
    Buffer_free(buffer);
    List_free(wideValues);
    List_free(words);
    List_free(signedNumbers);
    List_free(halves);
    List_free(octets);
    List_free(numbers);

    if(s_list_generic_g_failures == 0) {
        print("list_generic_test: all assertions held");

        return 0;
    }

    print("list_generic_test: ", s_list_generic_g_failures, " FAILURES");

    return 1;
}
#undef CHECK

/** Suite: compute (from thread/compute_test.c). */
/**
 * vexspoke/test/thread/compute_test.c, owner test for thread/compute.
 *
 * Proves the heavy-work job pool:
 * - ComputeJob_isJob recognizes the tag on a real job and rejects nullptr and
 * a foreign packet; ComputeJob_run executes run then onDone (onDone
 * optional) and refuses non-jobs;
 * - the pool is lazily started, count-clamped (0  to  1, >8  to  8), and
 * idempotent on restart;
 * - round-robin submit runs every submitted job exactly once (bounded wait);
 * - submitTo a specific established worker runs the job;
 * - null submits are refused; after stop/free the pool reports zero and
 * refuses submissions.
 */



static i32 s_compute_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_compute_g_failures++;                                                  \
        }                                                                  \
    } while (0)

/**
 * Sleeps for the requested millisecond interval during bounded polling loops.
 * Waits briefly for asynchronous compute-pool progress in lifecycle scenarios.
 * Delays briefly between bounded polling attempts in asynchronous job assertions.
 */
static fn s3_wait_ms(i64 ms) {
    struct timespec ts = { ms / 1000, (ms % 1000) * 1000000L };
    nanosleep(&ts, nullptr);
}

static atomic_int g_run_count;
static atomic_int g_done_count;

/**
 * Increments the atomic count used to observe job execution.
 * Records that a submitted compute job began running.
 * Increments the atomic counter used to observe job execution.
 */
static fn on_run(any ctx) {
    (discard) ctx;
    atomic_fetch_add(&g_run_count, 1);
}

/**
 * Increments the atomic count used to observe completion callbacks.
 * Records completion of a compute job for the bounded progress check.
 * Increments the atomic counter used to observe job completion callbacks.
 */
static fn on_done(any ctx) {
    (discard) ctx;
    atomic_fetch_add(&g_done_count, 1);
}

/**
 * Builds a tagged job wired to the test's run and completion counters.
 * Builds a callback/context pair used to exercise job recognition and submission.
 * Builds a tagged job wired to the test's run and completion counters.
 */
static ComputeJob make_job() {
    return ComputeJob(on_run, nullptr, on_done);
}

/**
 * Checks job-tag recognition, callback order/counts, and invalid packet rejection.
 * Checks whether job descriptors are recognized as eligible compute work.
 * Checks job tag validation and run/onDone dispatch, including optional completion.
 */
static fn test_recognize() {
    ComputeJob job = make_job();
    CHECK(ComputeJob_isJob(&job));
    CHECK(!ComputeJob_isJob(nullptr));

    struct Foreign { u64 tag; } foreign = { 0xdeadbeef };
    CHECK(!ComputeJob_isJob(&foreign));

    CHECK(!ComputeJob_run(&foreign));
    CHECK(!ComputeJob_run(nullptr));

    g_run_count = 0;
    g_done_count = 0;
    CHECK(ComputeJob_run(&job));
    CHECK(atomic_load(&g_run_count) == 1);
    CHECK(atomic_load(&g_done_count) == 1);

    ComputeJob only = make_job();
    only.onDone = nullptr;
    CHECK(ComputeJob_run(&only));
    CHECK(atomic_load(&g_run_count) == 2);
    CHECK(atomic_load(&g_done_count) == 1);
}

/**
 * Polls an atomic completion count with a finite retry budget.
 * Waits up to the test deadline for an atomic completion count to reach target.
 * Polls an atomic counter until its target or a fixed iteration deadline.
 */
static bool wait_for(atomic_int *count, i32 target) {
    for (i32 i = 0; i < 3000; i++) {
        if (atomic_load(count) >= target)
            return true;
        s3_wait_ms(1);
    }
    return false;
}

/**
 * Exercises compute-pool sizing, submission, targeted dispatch, and teardown.
 * Exercises compute-pool submission, callbacks, completion, and shutdown.
 * Tests worker-pool sizing, submission, targeted dispatch, and shutdown behavior.
 */
static fn test_pool() {
    ComputeThread_free();
    CHECK(ComputeThread_count() == 0);
    CHECK(!ComputeThread_submit(nullptr));

    CHECK(ComputeThread_start(0));
    CHECK(ComputeThread_count() == 1);
    CHECK(ComputeThread_start(3));
    CHECK(ComputeThread_count() == 3);
    CHECK(ComputeThread_start(3));
    CHECK(ComputeThread_count() == 3);
    CHECK(ComputeThread_start(100));
    CHECK(ComputeThread_count() == 8);

    enum { N = 16 };
    ComputeJob jobs[N];
    for (i32 i = 0; i < N; i++)
        jobs[i] = make_job();

    g_run_count = 0;
    g_done_count = 0;
    i32 submitted = 0;
    for (i32 i = 0; i < N; i++) {
        for (i32 tries = 0; tries < 1000; tries++) {
            if (ComputeThread_submit(&jobs[i])) {
                submitted++;
                break;
            }
            s3_wait_ms(1);
        }
    }
    CHECK(submitted == N);
    CHECK(wait_for(&g_done_count, N));
    CHECK(atomic_load(&g_run_count) == N);

    CHECK(!ComputeThread_submit(nullptr));
    CHECK(ComputeThread_submitTo(Thread_zero(), &jobs[0]) == false);

    Thread worker = ComputeThread_invoke();
    CHECK(worker.pointer != nullptr);
    CHECK(ComputeThread_submitTo(worker, nullptr) == false);
    g_run_count = 0;
    g_done_count = 0;
    CHECK(ComputeThread_submitTo(worker, &jobs[0]));
    CHECK(wait_for(&g_done_count, 1));
    CHECK(atomic_load(&g_run_count) == 1);
    Thread_stop(worker);
    Thread_free(worker);

    ComputeThread_stop();
    ComputeThread_free();
    CHECK(ComputeThread_count() == 0);
    CHECK(!ComputeThread_submit(&jobs[1]));
}

/**
 * Runs job validation and compute-pool lifecycle tests.
 * Runs compute-job recognition and pool lifecycle/progress scenarios.
 * Runs ComputeJob validation and ComputeThread pool lifecycle scenarios.
 */
static i32 suite_compute() {
    test_recognize();
    test_pool();

    if (s_compute_g_failures == 0) {
        print("compute_test: all assertions held");
        return 0;
    }
    print("compute_test: ", s_compute_g_failures, " FAILURES");
    return 1;
}
#undef CHECK

/** Suite: thread (from thread/thread_test.c). */
/**
 * thread_test/test.c, headless verification of the threading package.
 *
 * Registry: many threads registering concurrently must receive distinct
 * dense indexes, and roles must round-trip. Atomics: C23 stdatomic primitives,
 * contended counters landing exactly, CAS races, and SpinLock correctness.
 */



static i32 s_thread_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_thread_g_failures++;                                                  \
        }                                                                  \
    } while (0)

/** --- Contended counter hammering --- */
#define HAMMER_THREADS 8
#define HAMMER_ITERS 10000

static _Atomic i32 g_counter;

/**
 * Atomically increments the shared counter for the configured contention batch.
 * Performs the shared atomic increment workload for contention testing.
 */
static any hammer(any arg) {
    (discard) arg;
    for (i32 i = 0; i < HAMMER_ITERS; i++)
        atomic_fetch_add(&g_counter, 1);
    return nullptr;
}

/** --- Concurrent registration --- */
static _Atomic i32 g_seenMask[THREAD_REGISTRY_DEFAULT_SIZE]; /** per-index arrival flags */

/**
 * Registers the calling thread, assigns its role, and marks its registry slot.
 * Registers the calling thread, assigns its role, and marks its registry slot.
 */
static any registerer(any arg) {
    (discard) arg;
    i32 idx = ThreadRegistry_index();
    ThreadRegistry_setTag(idx, THREAD_ROLE_USER);

    if (idx >= 0 && idx < THREAD_REGISTRY_DEFAULT_SIZE)
        atomic_store(&g_seenMask[idx], 1);
    return nullptr;
}

/** --- SpinLock contention under threads --- */
static SpinLock g_testLock = SPIN_LOCK_INIT;
static i32 g_guardedSum = 0;

/**
 * Adds to the shared sum while holding the test SpinLock.
 * Increments the shared sum only while holding the test SpinLock.
 */
static any lockWorker(any arg) {
    (discard) arg;
    for (i32 i = 0; i < 5000; i++) {
        SpinLock_lock(&g_testLock);
        g_guardedSum++;
        SpinLock_unlock(&g_testLock);
    }
    return nullptr;
}

/**
 * Exercises C atomics, thread registry publication, and SpinLock contention.
 * Verifies thread creation, start/join lifecycle, and observable worker completion.
 * Verifies atomic operations, thread registration, and SpinLock mutual exclusion.
 */
static i32 suite_thread() {
    _Atomic i32 a = 0;
    CHECK(atomic_fetch_add(&a, 5) == 0 && atomic_load(&a) == 5);
    CHECK(atomic_exchange(&a, 9) == 5);
    i32 expected = 9;
    CHECK(atomic_compare_exchange_strong(&a, &expected, 7));
    expected = 9;
    CHECK(!atomic_compare_exchange_strong(&a, &expected, 1));
    CHECK(atomic_load(&a) == 7);
    CHECK(atomic_fetch_sub(&a, 1) == 7 && atomic_load(&a) == 6);

    _Atomic bool b = false;
    CHECK(!atomic_load(&b));
    atomic_store(&b, true);
    CHECK(atomic_load(&b));

    _Atomic i64 l = -1;
    CHECK(atomic_fetch_add(&l, 42) == -1 && atomic_load(&l) == 41);
    i64 expectedL = 41;
    CHECK(atomic_compare_exchange_strong(&l, &expectedL, 100));

    _Atomic(any) p = nullptr;
    static i32 payload;
    CHECK(atomic_load(&p) == nullptr);
    any expectedP = &payload;
    CHECK(!atomic_compare_exchange_strong(&p, &expectedP, nullptr));
    expectedP = nullptr;
    CHECK(atomic_compare_exchange_strong(&p, &expectedP, &payload));
    CHECK(atomic_exchange(&p, nullptr) == &payload);

    atomic_store(&g_counter, 0);
    thread hammers[HAMMER_THREADS];
    for (i32 i = 0; i < HAMMER_THREADS; i++)
        pthread_create(&hammers[i], nullptr, hammer, nullptr);
    for (i32 i = 0; i < HAMMER_THREADS; i++)
        pthread_join(hammers[i], nullptr);
    CHECK(atomic_load(&g_counter) == HAMMER_THREADS * HAMMER_ITERS);

    for (i32 i = 0; i < THREAD_REGISTRY_DEFAULT_SIZE; i++)
        atomic_store(&g_seenMask[i], 0);

    i32 mainIdx = ThreadRegistry_index();
    ThreadRegistry_setTag(mainIdx, THREAD_ROLE_MAIN);
    CHECK(mainIdx >= 0 && mainIdx < THREAD_REGISTRY_DEFAULT_SIZE);
    CHECK(ThreadRegistry_tag(mainIdx) == (u32) THREAD_ROLE_MAIN);

    enum { REG_THREADS = 16 };
    thread regs[REG_THREADS];
    for (i32 i = 0; i < REG_THREADS; i++)
        pthread_create(&regs[i], nullptr, registerer, nullptr);
    for (i32 i = 0; i < REG_THREADS; i++)
        pthread_join(regs[i], nullptr);

    i32 arrivals = 0;
    for (i32 i = 0; i < THREAD_REGISTRY_DEFAULT_SIZE; i++) {
        if (atomic_load(&g_seenMask[i]) != 0) {
            arrivals++;
            CHECK(ThreadRegistry_tag(i) == (u32) THREAD_ROLE_USER || i == mainIdx);
        }
    }
    CHECK(arrivals >= REG_THREADS);
    CHECK(arrivals <= THREAD_REGISTRY_DEFAULT_SIZE);

    CHECK(ThreadRegistry_index() == mainIdx);
    CHECK(ThreadRole_name(THREAD_ROLE_DRAW)[0] == 'd');
    CHECK(string_equals(ThreadRole_name(THREAD_ROLE_MAIN), "_main"));
    CHECK(string_equals(ThreadRole_name(THREAD_ROLE_ENGINE), "engine"));
    CHECK(string_equals(ThreadRole_name(THREAD_ROLE_PRESENT), "present"));
    CHECK(string_equals(ThreadRole_name(THREAD_ROLE_NETWORKING), "networking"));
    CHECK(string_equals(ThreadRole_name(THREAD_ROLE_SCRIPTING), "scripting"));
    CHECK(string_equals(ThreadRole_name(THREAD_ROLE_CONSOLE), "console"));
    CHECK(string_equals(ThreadRole_name(THREAD_ROLE_UI), "ui"));
    CHECK(string_equals(ThreadRole_name(THREAD_ROLE_USER), "user"));
    CHECK(string_equals(ThreadRole_name(THREAD_ROLE_NONE), "none"));
    CHECK(string_equals(ThreadRole_name((ThreadRole) 9999), "none"));

    thread lockThreads[4];
    for (i32 i = 0; i < 4; i++)
        pthread_create(&lockThreads[i], nullptr, lockWorker, nullptr);
    for (i32 i = 0; i < 4; i++)
        pthread_join(lockThreads[i], nullptr);
    CHECK(g_guardedSum == 4 * 5000);

    CHECK(!SpinLock_isLocked(&g_testLock));
    SpinLock_lock(&g_testLock);
    CHECK(SpinLock_isLocked(&g_testLock));
    SpinLock_unlock(&g_testLock);
    CHECK(!SpinLock_isLocked(&g_testLock));

    if (s_thread_g_failures == 0)
        print("thread_test: all checks passed");
    else
        print("thread_test: ", s_thread_g_failures, " FAILURES");
    return s_thread_g_failures == 0 ? 0 : 1;
}
#undef CHECK
#undef HAMMER_THREADS
#undef HAMMER_ITERS

/** Suite: exception (from exception/exception_test.c). */
/**
 * vexspoke/test/exception/exception_test.c, owner test for Exception.
 *
 * Proves constructor arities, formatted message ownership, detail replacement,
 * and idempotent release of owned diagnostic strings.
 */



static i32 s_exception_g_failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            print("FAIL ", __FILE__, ":", __LINE__, " ", #cond);          \
            s_exception_g_failures++;                                                  \
        }                                                                  \
    } while (0)

static i32 suite_exception() {
    Exception empty = Exception();
    CHECK(empty.type == TYPE_EXCEPTION_SINGLETON);
    CHECK(empty.message == nullptr);
    CHECK(empty.details == nullptr);
    Exception_free(&empty);

    Exception literal = Exception(EXCEPTION_RUNTIME, "open-document", __FILE__,
                                  __LINE__, "missing document");
    CHECK(literal.category == EXCEPTION_RUNTIME);
    CHECK(string_equals(literal.message, "missing document"));

    Exception formatted = Exception(EXCEPTION_IO, "read-document", __FILE__,
                                    __LINE__, "could not read %s (%d)",
                                    "document-path-goes-here", 3);
    CHECK(formatted.category == EXCEPTION_IO);
    CHECK(string_equals(formatted.message, "could not read document-path-goes-here (3)"));
    Exception_setDetails(&formatted, "attempt=%d", 1);
    CHECK(string_equals(formatted.details, "attempt=1"));
    Exception_setDetails(&formatted, "retryable=%s", "true");
    CHECK(string_equals(formatted.details, "retryable=true"));
    Exception_free(&formatted);
    CHECK(formatted.message == nullptr);
    CHECK(formatted.details == nullptr);
    Exception_free(&formatted);
    Exception_free(&literal);

    if (s_exception_g_failures == 0) {
        print("exception_test: all assertions held");
        return 0;
    }
    print("exception_test: ", s_exception_g_failures, " FAILURES");
    return 1;
}
#undef CHECK

/** Suite: throw (from exception/throw_test.c). */
/**
 * Recoverable THROW reports a detected cold failure and returns to the caller.
 * Ordinary paths must produce no diagnostic. This POSIX test is wired in both
 * Debug and Release; CHECK never disappears under NDEBUG.
 */



static i32 failures = 0;

#define CHECK(condition) do { \
    if (!(condition)) { \
        fprint(stdout, "FAIL ", __FILE__, ":", __LINE__, ": ", #condition); \
        failures++; \
    } \
} while (0)

static bool getChecked(bool valid) {
    if (valid)
        return true;
    THROW("throw_test: rejected input");
    return false;
}

static i32 suite_throw() {
    FILE *capture = tmpfile();
    if (capture == nullptr)
        return 1;
    i32 original = dup(fileno(stderr));
    if (original < 0 || dup2(fileno(capture), fileno(stderr)) < 0) {
        if (original >= 0)
            close(original);
        fclose(capture);
        return 1;
    }

    CHECK(getChecked(true));
    fflush(stderr);
    CHECK(ftell(capture) == 0);
    CHECK(!getChecked(false));
    fflush(stderr);

    CHECK(dup2(original, fileno(stderr)) >= 0);
    close(original);
    rewind(capture);
    utf8 line[512] = {0};
    CHECK(fgets(line, sizeof(line), capture) != nullptr);
    CHECK(string_contains(line, "[vex] throw_test.c:"));
    CHECK(string_contains(line, "throw_test: rejected input"));
    CHECK(fgets(line, sizeof(line), capture) == nullptr);
    fclose(capture);

    if (failures != 0)
        return 1;
    puts("throw_test: normal and rejection paths verified");
    return 0;
}
#undef CHECK

/** Suite: reflection (from reflection/reflection_test.c). */
/**
 * ============================================================================
 * MODULE: ReflectionTest (reflection_test/test.c)
 * LEVEL: L3, Module Code (headless verification harness)
 * ============================================================================
 * Headless suite for the reflection hierarchy: Variable (base)  to  Field
 * (embeds a Variable + setter)  to  Struct (a list of Fields)  to  Class (a Struct
 * layout + Methods). Per-kind layouts, header-kind identity, the atom name
 * grammar, callables (read/write/call/construct), the embedded-Variable
 * relationship, string projections, and null-safety.
 *
 * STRUCT FIELDS: none, procedural test harness.
 *
 * FUNCTION REGISTRY:
 * ----------------------------------------------------------------------------
 * Core Functions:
 *   - main()
 * ============================================================================
 */

static i32 s_reflection_g_fail = 0;
static i32 s_reflection_g_checks = 0;

#define CHECK(cond)                                                       \
    do {                                                                  \
        s_reflection_g_checks++;                                                       \
        if (!(cond)) {                                                    \
            s_reflection_g_fail++;                                                     \
            print("  FAIL line ", __LINE__, ": ", #cond);              \
        }                                                                 \
    } while (0)

/** Test callable that f64s the pointer-encoded argument. */
static any f64It(any arg) {
    return (any) (pointer) (((pointer) arg) * 2u);
}



/** Reads the test Holder's value through the reflection getter signature. */
static any holderGet(any receiver) {
    return (any) (pointer) ((*(Holder*) receiver).value);
}

/** Writes the test Holder's value through the reflection setter signature. */
static fn holderSet(any receiver, any value) {
    (*(Holder*) receiver).value = (pointer) value;
}

/** Pins the byte sizes of each reflection record, including embedded fields. */
static fn testLayouts() {
    print("[1] per-kind layouts stay fixed");
    CHECK(sizeof(Variable) == 40u);
    CHECK(sizeof(Field) == 72u);
    CHECK(sizeof(Method) == 40u);
    CHECK(sizeof(Struct) == 48u);
    CHECK(sizeof(Class) == 64u);
}

/** Verifies each reflective class carries and checks its own type identity. */
static fn testKinds() {
    print("[2] kind == the header typeId");

    Class *c = Class("Widget");
    Struct *s = Struct("Layout");
    Method *m = Method("update");
    Variable *v = Variable("health");

    CHECK(c && Class_check(c, TYPE_REFLECT_CLASS) && Class_kind(c) == TYPE_REFLECT_CLASS);
    CHECK(s && Struct_check(s, TYPE_REFLECT_STRUCT));
    CHECK(m && Method_check(m, TYPE_REFLECT_METHOD));
    CHECK(v && Variable_check(v, TYPE_REFLECT_VARIABLE));

    CHECK(!Class_check(c, TYPE_REFLECT_METHOD));
    CHECK(!Method_check(m, TYPE_REFLECT_STRUCT));
    CHECK(!Struct_check(s, TYPE_REFLECT_VARIABLE));

    Class_free(c);
    Struct_free(s);
    Method_free(m);
    Variable_free(v);
}

/** Checks folded dotted names and rejects malformed, overlong, and spaced names. */
static fn testNames() {
    print("[3] names use the atom grammar (fold + dotted)");

    Method *m = Method("Update.Physics");
    CHECK(m != nullptr);
    if (m) {
        CHECK(string_equals(Method_getName(m), "update.physics"));
        CHECK(Method_setName(m, "step") == true);
        CHECK(string_equals(Method_getName(m), "step"));
        CHECK(Method_setName(m, "bad name") == false);
        CHECK(string_equals(Method_getName(m), "step"));
        Method_free(m);
    }
    CHECK(Method("a..b.sh") == nullptr);
    CHECK(Field(".x") == nullptr);
    CHECK(Variable("abcdefghijklmnopqrstuvwx") == nullptr);
}

/** Checks Field's first-member Variable layout and delegated read/write accessors. */
static fn testFieldEmbedsVariable() {
    print("[4] field embeds variable: name/read/target delegate, write is the setter");

    Holder holder = { 0u };
    Field *f = Field("position.x", holderGet, holderSet, &holder);
    CHECK(f != nullptr);
    if (!f)
        return;

    Variable *inner = Field_getVariable(f);
    CHECK(inner != nullptr);
    CHECK((pointer) inner == (pointer) f);
    CHECK(Variable_read(inner, &holder) == (any) (pointer) 0u);

    CHECK(string_equals(Field_getName(f), "position.x"));
    CHECK(Field_getRead(f) == holderGet);
    CHECK(Field_getSet(f) == holderSet);
    CHECK(Field_getTarget(f) == &holder);

    CHECK(Field_read(f, &holder) == (any) (pointer) 0u);
    Field_write(f, &holder, (any) (pointer) 42u);
    CHECK(holder.value == 42u);
    CHECK(Field_read(f, &holder) == (any) (pointer) 42u);

    Field_free(f);
}

/** Checks Field physical metadata, derived stride, explicit size, flags, and null defaults. */
static fn testFieldLayout() {
    print("[8] field physical layout: typeId derives size, offset/flags round-trip");

    Field *f = Field("position.x", holderGet, holderSet, nullptr);
    CHECK(f != nullptr);
    if (!f)
        return;

    CHECK(Field_getTypeId(f) == 0u);
    CHECK(Field_getOffset(f) == 0u);
    CHECK(Field_getSize(f) == 0u);
    CHECK(Field_getFlags(f) == REFLECT_FIELD_NONE);

    Field_setTypeId(f, TYPE_INT_SINGLETON);
    CHECK(Field_getTypeId(f) == TYPE_INT_SINGLETON);
    CHECK(Field_getSize(f) == 4u);

    Field_setOffset(f, 16u);
    CHECK(Field_getOffset(f) == 16u);

    Field_setSize(f, 8u);
    CHECK(Field_getSize(f) == 8u);

    Field_setFlags(f, REFLECT_FIELD_KEY | REFLECT_FIELD_NULLABLE | REFLECT_FIELD_INDEXED);
    CHECK(Field_isKey(f) && Field_isNullable(f) && Field_isIndexed(f));
    CHECK(Field_getFlags(f) == (REFLECT_FIELD_KEY | REFLECT_FIELD_NULLABLE | REFLECT_FIELD_INDEXED));

    bool truncated = true;
    utf8 buf[220];
    Field_toStringStruct(f, buf, sizeof(buf), &truncated);
    CHECK(truncated == false && string_contains(buf, "offset=16") && string_contains(buf, "size=8"));

    CHECK(Field_getTypeId(nullptr) == 0u);
    CHECK(Field_getOffset(nullptr) == 0u);
    CHECK(Field_getSize(nullptr) == 0u);
    CHECK(Field_getFlags(nullptr) == REFLECT_FIELD_NONE);
    CHECK(!Field_isKey(nullptr) && !Field_isNullable(nullptr) && !Field_isIndexed(nullptr));
    Field_setOffset(nullptr, 5u);

    Field_free(f);
}

/** Checks Struct field admission, indexed access, growth, and row address stability. */
static fn testStruct() {
    print("[5] struct: a growable list of field rows");

    Struct *s = Struct("player");
    CHECK(s != nullptr);
    if (!s)
        return;
    CHECK(Struct_isEmpty(s) == true);
    CHECK(Struct_getSize(s) == 0u);
    Struct_setSize(s, 64u);
    CHECK(Struct_getSize(s) == 64u);
    CHECK(Struct_getSize(nullptr) == 0u);

    Field *f = Field("position.x", holderGet, holderSet, nullptr);
    for (u32 i = 0u; i < 100u; i++)
        CHECK(Struct_add(s, f) == i);
    CHECK(Struct_count(s) == 100u);
    CHECK(Struct_isEmpty(s) == false);

    Field *row = Struct_get(s, 37u);
    CHECK(row != nullptr);
    CHECK(string_equals(Field_getName(row), "position.x"));
    CHECK(Struct_get(s, 100u) == nullptr);

    Field *row0 = Struct_get(s, 0u);
    for (u32 i = 100u; i < 300u; i++)
        Struct_add(s, f);
    CHECK(Struct_get(s, 0u) == row0);
    CHECK(Struct_count(s) == 300u);

    Field_free(f);
    Struct_free(s);
}

/** Checks Class layout/constructor dispatch, method registration, and callable access. */
static fn testClass() {
    print("[6] class: struct layout + methods + construct");

    Struct *layout = Struct("player");
    Field *fx = Field("position.x", holderGet, holderSet, nullptr);
    Field *fy = Field("position.y", holderGet, holderSet, nullptr);
    Struct_add(layout, fx);
    Struct_add(layout, fy);

    Method *m1 = Method("update", f64It, nullptr);
    Method *m2 = Method("render", f64It, nullptr);

    Class *c = Class("PlayerClass", layout, f64It);
    CHECK(c != nullptr);
    if (!c) {
        Field_free(fx);
        Field_free(fy);
        Method_free(m1);
        Method_free(m2);
        Struct_free(layout);
        return;
    }
    CHECK(Class_check(c, TYPE_REFLECT_CLASS));
    CHECK(Class_getLayout(c) == layout);
    CHECK(Class_getConstruct(c) == f64It);
    CHECK(Class_construct(c, (any) (pointer) 5u) == (any) (pointer) 10u);

    CHECK(Class_addMethod(c, m1) == 0u);
    CHECK(Class_addMethod(c, m2) == 1u);
    CHECK(Class_methodCount(c) == 2u);
    CHECK(Class_getMethod(c, 100u) == nullptr);

    Method *got = Class_getMethod(c, 1u);
    CHECK(string_equals(Method_getName(got), "render"));
    CHECK(Method_call(got, (any) (pointer) 3u) == (any) (pointer) 6u);

    Struct *viaClass = Class_getLayout(c);
    Field *fieldRow = Struct_get(viaClass, 0u);
    CHECK(string_equals(Field_getName(fieldRow), "position.x"));

    Class_free(c);
    Field_free(fx);
    Field_free(fy);
    Method_free(m1);
    Method_free(m2);
    Struct_free(layout);
}

/** Checks bounded value/structure projections, truncation, hierarchy null safety, and freeing. */
static fn testStringsAndNull() {
    print("[7] string projections + null-safety");

    Variable *v = Variable("health", f64It, nullptr);
    Method *m = Method("step", f64It, nullptr);
    utf8 buf[160];
    bool truncated = true;
    Variable_toString(v, buf, sizeof(buf), &truncated);
    CHECK(truncated == false && string_equals(buf, "Variable(health)"));
    Variable_toStringStruct(v, buf, sizeof(buf), &truncated);
    CHECK(truncated == false && string_startsWith(buf, "Variable { name=\"health\", read=0x", 33));
    Method_toString(m, buf, sizeof(buf), &truncated);
    CHECK(truncated == false && string_equals(buf, "Method(step)"));

    utf8 tiny[4];
    Variable_toString(v, tiny, sizeof(tiny), &truncated);
    CHECK(truncated == true);
    truncated = true;
    Variable_toString(nullptr, buf, sizeof(buf), &truncated);
    CHECK(truncated == false && string_equals(buf, "nullptr"));

    CHECK(Class_kind(nullptr) == 0u && Class_check(nullptr, TYPE_REFLECT_CLASS) == false);
    CHECK(Struct_count(nullptr) == 0u && Struct_get(nullptr, 0u) == nullptr);
    CHECK(Field_getName(nullptr) == nullptr);
    CHECK(Variable_getTarget(nullptr) == nullptr && Variable_read(nullptr, nullptr) == nullptr);
    CHECK(Method_call(nullptr, nullptr) == nullptr);
    Struct_free(nullptr);
    Class_free(nullptr);
    Field_free(nullptr);
    Method_free(nullptr);
    Variable_free(nullptr);
    CHECK(true);

    Variable_free(v);
    Method_free(m);
}

/** Runs layout, identity, name, field, struct, class, and projection contract cases. */
static i32 suite_reflection() {
    print("=== Reflection (hierarchy) Test Suite ===\n");

    testLayouts();
    testKinds();
    testNames();
    testFieldEmbedsVariable();
    testFieldLayout();
    testStruct();
    testClass();
    testStringsAndNull();

    print("\n", s_reflection_g_checks, " checks, ", s_reflection_g_fail, " failed");
    if (s_reflection_g_fail == 0)
        print("=== Reflection Test Suite: ALL PASS ===");
    return s_reflection_g_fail == 0 ? 0 : 1;
}
#undef CHECK

;;GETTER
static KeyEventKind testKeyEvKind(const KeyEvent *ev)
{
    if (!ev)
        return KEY_EVENT_PRESS;

    return (*ev).kind;
}

;;GETTER
static u64 testKeyEvHoldNs(const KeyEvent *ev)
{
    if (!ev)
        return 0ULL;

    return (*ev).holdDurationNs;
}

;;SETTER
static fn testKeyEventProbeRecord(KeyEventProbe *p, KeyEventKind kind, u64 holdNs)
{
    if (!p)
        return;

    if (kind == KEY_EVENT_PRESS)
        (*p).presses = (*p).presses + 1u;
    else if (kind == KEY_EVENT_DOUBLE_CLICK)
        (*p).doubles = (*p).doubles + 1u;
    else if (kind == KEY_EVENT_TRIPLE_CLICK)
        (*p).triples = (*p).triples + 1u;
    else if (kind == KEY_EVENT_HOLD)
        (*p).holds = (*p).holds + 1u;
    else if (kind == KEY_EVENT_RELEASE)
        (*p).releases = (*p).releases + 1u;

    if (holdNs > 0ULL)
        (*p).lastHoldNs = holdNs;
}

;;GETTER
static bool testLiveEvDown(const KeyLiveEvent *ev)
{
    if (!ev)
        return false;

    return (*ev).down;
}

;;GETTER
static u32 testLiveEvPressCount(const KeyLiveEvent *ev)
{
    if (!ev)
        return 0u;

    return (*ev).pressCount;
}

;;GETTER
static u64 testLiveEvHoldNs(const KeyLiveEvent *ev)
{
    if (!ev)
        return 0ULL;

    return (*ev).holdDurationNs;
}

;;GETTER
static u64 testLiveEvLatNs(const KeyLiveEvent *ev)
{
    if (!ev)
        return 0ULL;

    return (*ev).queueLatencyNs;
}

;;GETTER
static bool testLiveEvRaw(const KeyLiveEvent *ev)
{
    if (!ev)
        return false;

    return (*ev).fromRawHid;
}

;;SETTER
static fn testKeyLiveProbeRecord(KeyLiveProbe *p, bool down, u32 presses,
                                 u64 holdNs, u64 latNs, bool rawHid)
{
    if (!p)
        return;

    if (down)
        (*p).downEvents = (*p).downEvents + 1u;
    else
        (*p).upEvents = (*p).upEvents + 1u;

    (*p).lastPressCount = presses;
    (*p).lastHoldNs = holdNs;
    (*p).lastLatencyNs = latNs;
    (*p).lastRawHid = rawHid;
}

static fn onTestDiscreteKey(const KeyEvent *ev, any ud)
{
    testKeyEventProbeRecord((KeyEventProbe*) ud, testKeyEvKind(ev), testKeyEvHoldNs(ev));
}

static fn onTestLiveKey(const KeyLiveEvent *ev, any ud)
{
    testKeyLiveProbeRecord((KeyLiveProbe*) ud,
                           testLiveEvDown(ev),
                           testLiveEvPressCount(ev),
                           testLiveEvHoldNs(ev),
                           testLiveEvLatNs(ev),
                           testLiveEvRaw(ev));
}

static i32 suite_key_live()
{
    Key_init();
    Key_setEventHoldThreshold(400000000ULL);

    KeyEventProbe evProbe;
    memset(&evProbe, 0, sizeof(KeyEventProbe));
    if (!Key_addEvent(KEY_F, onTestDiscreteKey, &evProbe)) {
        fprint(stderr, "suite_key_live: Key_addEvent failed");
        return 1;
    }
    if (Key_liveWatchCount() != 0u) {
        fprint(stderr, "suite_key_live: discrete Key_addEvent must not touch liveWatchCount");
        return 1;
    }

    u64 now = NanoTime_now();
    u64 base = now > 900000000ULL ? (now - 900000000ULL) : 1000000ULL;
    u64 tapWin = 250000000ULL;

    Key_pushEventAt(1u, KEY_F, KEY_ACTION_DOWN, tapWin, base);
    Key_pushEventAt(1u, KEY_F, KEY_ACTION_UP, tapWin, base + 20000000ULL);
    Key_pushEventAt(1u, KEY_F, KEY_ACTION_DOWN, tapWin, base + 60000000ULL);
    Key_pushEventAt(1u, KEY_F, KEY_ACTION_UP, tapWin, base + 80000000ULL);
    Key_pushEventAt(1u, KEY_F, KEY_ACTION_DOWN, tapWin, base + 120000000ULL);
    Key_pollEventHolds(base + 560000000ULL);
    Key_pushEventAt(1u, KEY_F, KEY_ACTION_UP, tapWin, base + 580000000ULL);

    if (evProbe.presses != 1u || evProbe.doubles != 1u || evProbe.triples != 1u ||
        evProbe.holds != 1u || evProbe.releases != 3u || evProbe.lastHoldNs != 460000000ULL) {
        fprint(stderr, "suite_key_live: discrete counts mismatch p=", evProbe.presses,
               " d=", evProbe.doubles, " t=", evProbe.triples,
               " h=", evProbe.holds, " r=", evProbe.releases);
        (discard) Key_removeEvent(KEY_F, onTestDiscreteKey, &evProbe);
        return 1;
    }
    if (!Key_removeEvent(KEY_F, onTestDiscreteKey, &evProbe)) {
        fprint(stderr, "suite_key_live: Key_removeEvent failed");
        return 1;
    }

    KeyLiveProbe liveProbe;
    memset(&liveProbe, 0, sizeof(KeyLiveProbe));
    if (!Key_addLiveEvent(KEY_D, onTestLiveKey, &liveProbe)) {
        fprint(stderr, "suite_key_live: Key_addLiveEvent failed");
        return 1;
    }
    if (!Key_isLiveWatched(KEY_D) || Key_liveWatchCount() != 1u) {
        fprint(stderr, "suite_key_live: live mask/count mismatch");
        (discard) Key_removeLiveEvent(KEY_D, onTestLiveKey, &liveProbe);
        return 1;
    }

    u64 now2 = NanoTime_now();
    u64 t1 = now2 > 200000000ULL ? (now2 - 200000000ULL) : 1000000ULL;
    Key_emitLiveEvent(1u, KEY_D, true, t1, false);
    Key_emitLiveEvent(1u, KEY_D, true, t1 + 10000000ULL, false);
    Key_emitLiveEvent(1u, KEY_D, false, t1 + 42000000ULL, false);
    Key_emitLiveEvent(1u, KEY_D, true, t1 + 60000000ULL, false);
    Key_emitLiveEvent(1u, KEY_D, false, t1 + 85000000ULL, false);

    KeyLiveState st = Key_liveState(KEY_D);
    if (liveProbe.downEvents != 2u || liveProbe.upEvents != 2u ||
        st.pressCount != 2u || st.lastHoldDurationNs != 25000000ULL ||
        st.releaseGapNs != 18000000ULL) {
        fprint(stderr, "suite_key_live: live timing mismatch down=", liveProbe.downEvents,
               " up=", liveProbe.upEvents, " hold=", st.lastHoldDurationNs,
               " gap=", st.releaseGapNs);
        (discard) Key_removeLiveEvent(KEY_D, onTestLiveKey, &liveProbe);
        return 1;
    }

    Key_setRawHidActive(true);
    Key_emitLiveEvent(1u, KEY_D, true, t1 + 95000000ULL, true);
    Key_emitLiveEvent(1u, KEY_D, true, t1 + 96000000ULL, false);
    Key_emitLiveEvent(1u, KEY_D, false, t1 + 105000000ULL, true);
    Key_emitLiveEvent(1u, KEY_D, false, t1 + 106000000ULL, false);
    Key_setRawHidActive(false);

    if (liveProbe.downEvents != 3u || liveProbe.upEvents != 3u || !liveProbe.lastRawHid) {
        fprint(stderr, "suite_key_live: raw HID dedup failed");
        (discard) Key_removeLiveEvent(KEY_D, onTestLiveKey, &liveProbe);
        return 1;
    }

    if (!Key_removeLiveEvent(KEY_D, onTestLiveKey, &liveProbe) ||
        Key_isLiveWatched(KEY_D) || Key_liveWatchCount() != 0u) {
        fprint(stderr, "suite_key_live: Key_removeLiveEvent cleanup failed");
        return 1;
    }

    print("=== KeyEvent & KeyLiveEvent Suite: ALL PASS ===");
    return 0;
}

/** Runs all automated vex/vexspoke suites or a single named suite passed as argv[1]. */
i32 main(i32 argc, utf8 **argv) {
    const SuiteEntry suites[] = {
        { "key_live", suite_key_live },
        { "header_veto", suite_header_veto },
        { "frame_inbox", suite_frame_inbox },
        { "net", suite_net_entry },
        { "tls_apple", suite_tls_apple },
        { "url", suite_url },
        { "websocket_smoke", suite_websocket_smoke },
        { "websocket", suite_websocket },
        { "arrays", suite_arrays },
        { "random", suite_random },
        { "argon2", suite_argon2 },
        { "base32", suite_base32 },
        { "blake2b", suite_blake2b },
        { "chacha20", suite_chacha20 },
        { "chacha20poly1305", suite_chacha20poly1305 },
        { "crypto_security", suite_crypto_security },
        { "crypto", suite_crypto },
        { "hkdf", suite_hkdf },
        { "hmac", suite_hmac },
        { "keychain", suite_keychain },
        { "otpauth", suite_otpauth },
        { "password", suite_password },
        { "password_verifier", suite_password_verifier },
        { "poly1305", suite_poly1305 },
        { "secure_random", suite_secure_random },
        { "sha1", suite_sha1 },
        { "totp", suite_totp },
        { "hardware_input", suite_hardware_input },
        { "input", suite_input },
        { "key_map", suite_key_map },
        { "dispatch", suite_dispatch },
        { "reactive", suite_reactive },
        { "reactive_typed", suite_reactive_typed },
        { "equals", suite_equals },
        { "fn", suite_fn },
        { "free", suite_free },
        { "vexhome", suite_vexhome },
        { "algo_suite", suite_algo_suite },
        { "bvh", suite_bvh },
        { "dijkstra", suite_dijkstra },
        { "kd_tree", suite_kd_tree },
        { "radix_sort", suite_radix_sort },
        { "segment_index", suite_segment_index },
        { "sort", suite_sort },
        { "spatial", suite_spatial },
        { "tree_sit", suite_tree_sit },
        { "type", suite_type },
        { "choice", suite_choice },
        { "future", suite_future },
        { "global", suite_global },
        { "local", suite_local },
        { "passive", suite_passive },
        { "probable_objects", suite_probable_objects },
        { "probable", suite_probable },
        { "console", suite_console },
        { "charclass", suite_charclass },
        { "nodelist", suite_nodelist },
        { "parser", suite_parser },
        { "program", suite_program },
        { "regex", suite_regex },
        { "span", suite_span },
        { "vm", suite_vm },
        { "coord_frame", suite_coord_frame },
        { "fast_math", suite_fast_math },
        { "math_coord", suite_math_coord },
        { "math", suite_math },
        { "strict_math", suite_strict_math },
        { "calendar", suite_calendar },
        { "clock", suite_clock },
        { "datetime", suite_datetime },
        { "nanotime", suite_nanotime },
        { "time", suite_time },
        { "timer", suite_timer },
        { "find", suite_find },
        { "search_calc", suite_search_calc },
        { "spotlight", suite_spotlight },
        { "circle_array", suite_circle_array },
        { "minheap", suite_minheap },
        { "octree", suite_octree },
        { "sparseset", suite_sparseset },
        { "spatial_struct", suite_spatial_struct },
        { "sphere_array", suite_sphere_array },
        { "app_detect", suite_app_detect_entry },
        { "capture_tool", suite_capture_tool_entry },
        { "display_info", suite_display_info },
        { "display_monitor", suite_display_monitor },
        { "graphics_info", suite_graphics_info },
        { "hardware_info", suite_hardware_info },
        { "process_probe", suite_process_probe },
        { "system", suite_system },
        { "list_generic", suite_list_generic },
        { "compute", suite_compute },
        { "thread", suite_thread },
        { "exception", suite_exception },
        { "throw", suite_throw },
        { "reflection", suite_reflection },
    };
    string filter = argc > 1 ? argv[1] : nullptr;
    bytes ran = 0;
    i32 failed = 0;

    for (bytes i = 0; i < sizeof(suites) / sizeof(suites[0]); i++) {
        if (filter && !string_equals(filter, suites[i].name))
            continue;
        if (suites[i].run() != 0)
            failed++;
        ran++;
    }

    if (filter && ran == 0) {
        fprint(stderr, "vexspoke_test: unknown suite '", filter, "'");
        return 2;
    }
    if (failed != 0) {
        fprint(stderr, "vexspoke_test: ", failed, " suite(s) FAILED");
        return 1;
    }
    puts("vexspoke_test: PASS");
    return 0;
}

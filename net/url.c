/**
 * net/url.c, URI synthesis & authentication headers (Legacy:
 * net/TransportProtocol.java port). Pure byte plumbing; every writer
 * reserves room for the NUL and fails clean instead of truncating.
 */

#include "vex.h"
#include "net/url.h"

#include <strings.h>

;;DEFINITION
/**
 * ============================================================================
 * DEFINITION: Url
 * ============================================================================
 * URI synthesis and authentication-header plumbing (Legacy:
 * net/TransportProtocol.java): default ports, URL building, base64 encoding,
 * and Basic/Bearer auth header construction. Exists because R3 api-haven
 * connectors need deterministic, truncation-safe URL and header writers.
 * memory: pure byte plumbing into caller buffers, every writer reserves room
 * for the NUL and fails clean (-1) instead of truncating (the
 * Truncation-Never-Silent clause). Lifetime: stateless; no allocation.
 * ============================================================================
 */

;;OVERVIEW
/**
 * ============================================================================
 * MODULE: Url (net/url.c)
 * ============================================================================
 * URI synthesis & authentication headers (Legacy:
 *
 * STRUCT FIELDS: none, procedural (operates on caller buffers (synthesis, no allocation))
 *
 * FUNCTION REGISTRY:
 * ----------------------------------------------------------------------------
 * Core Functions:
 *   - Url_defaultPort(scheme)
 *   - Url_build(scheme, host, port, path, out, cap)
 *   - Url_base64(in, len, out, cap)
 *   - Url_basicAuth(user, pass, out, cap)
 *   - Url_bearerAuth(token, out, cap)
 * ============================================================================
 */


i32 Url_defaultPort(const utf8 *scheme) {
    if (scheme && strcasecmp(scheme, "https") == 0)
        return 443;
    return 80;
}

static const utf8 HTTP[] = "http";

i64 Url_build(const utf8 *scheme, const utf8 *host, i32 port,
                     const utf8 *path, utf8 *out, bytes cap) {
    const utf8 *s = scheme ? scheme : HTTP;
    const utf8 *h = host ? host : "";
    const utf8 *pIn = path ? path : "/";
    utf8 joined[1024];
    const utf8 *p = pIn;
    if (*p != '/') {
        i32 j = snprintf(joined, sizeof(joined), "/%s", pIn);
        if (j < 0 || (bytes)j >= sizeof(joined))
            return -1;
        p = joined;
    }

    i32 defaultPort = Url_defaultPort(s);
    i32 n;
    if (port > 0 && port != defaultPort)
        n = snprintf(out, cap, "%s://%s:%d%s", s, h, port, p);
    else
        n = snprintf(out, cap, "%s://%s%s", s, h, p);
    if (n < 0)
        return -1;
    if (cap == 0 || (bytes) n >= cap)
        return -1;
    return (i64)n;
}

/** the characters of base64 */
static const utf8 B64[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

i64 Url_base64(const u8 *in, bytes len, utf8 *out, bytes cap) {
    bytes needed = 4 * ((len + 2) / 3);
    if (cap < needed + 1)
        return -1;

    bytes o = 0;
    bytes i = 0;
    while (i + 3 <= len) {
        u32 v = ((u32)in[i] << 16) | ((u32)in[i + 1] << 8) | in[i + 2];
        out[o++] = B64[(v >> 18) & 0x3F];
        out[o++] = B64[(v >> 12) & 0x3F];
        out[o++] = B64[(v >> 6) & 0x3F];
        out[o++] = B64[v & 0x3F];
        i += 3;
    }
    bytes rem = len - i;
    if (rem == 1) {
        u32 v = (u32)in[i] << 16;
        out[o++] = B64[(v >> 18) & 0x3F];
        out[o++] = B64[(v >> 12) & 0x3F];
        out[o++] = '=';
        out[o++] = '=';
    } else if (rem == 2) {
        u32 v = ((u32)in[i] << 16) | ((u32)in[i + 1] << 8);
        out[o++] = B64[(v >> 18) & 0x3F];
        out[o++] = B64[(v >> 12) & 0x3F];
        out[o++] = B64[(v >> 6) & 0x3F];
        out[o++] = '=';
    }
    out[o] = '\0';
    return (i64)o;
}

i64 Url_basicAuth(const utf8 *user, const utf8 *pass, utf8 *out, bytes cap) {
    utf8 creds[512];
    i32 c = snprintf(creds, sizeof(creds), "%s:%s", user ? user : "", pass ? pass : "");
    if (c < 0 || (bytes)c >= sizeof(creds))
        return -1;

    utf8 encoded[768];
    i64 e = Url_base64((const u8*) creds, (bytes)c, encoded, sizeof(encoded));
    if (e < 0)
        return -1;

    i32 n = snprintf(out, cap, "Basic %s", encoded);
    if (n < 0)
        return -1;
    if (cap == 0 || (bytes)n >= cap)
        return -1;
    return (i64)n;
}

i64 Url_bearerAuth(const utf8 *token, utf8 *out, bytes cap) {
    i32 n = snprintf(out, cap, "Bearer %s", token ? token : "");
    if (n < 0)
        return -1;
    if (cap == 0 || (bytes)n >= cap)
        return -1;
    return (i64)n;
}

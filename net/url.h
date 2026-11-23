#ifndef NET_URL_H
#define NET_URL_H

#include "vex.h"

/**
 * net/url.h, URI synthesis & authentication headers (Legacy:
 * net/TransportProtocol.java). Everything writes into caller buffers and
 * reports what fit; nothing allocates.
 */

/** Default ports per scheme ("https" => 443, else 80). */
i32 Url_defaultPort(const utf8 *scheme);

/**
 * Build "scheme://host[:port]/path" into _out. nullptr scheme/host/path fall
 * back to "http", "", "/". Returns length written or -1 when _out is small.
 */
i64 Url_build(const utf8 *scheme, const utf8 *host, i32 port,
                     const utf8 *path, utf8 *out, bytes cap);

/** RFC 4648 base64. _out needs 4*ceil(len/3)+1 Bytes. Returns length or -1. */
i64 Url_base64(const u8 *in, bytes len, utf8 *out, bytes cap);

/** "Basic base64(user:pass)" into _out. Returns length or -1. */
i64 Url_basicAuth(const utf8 *user, const utf8 *pass, utf8 *out, bytes cap);

/** "Bearer token" into _out. Returns length or -1. */
i64 Url_bearerAuth(const utf8 *token, utf8 *out, bytes cap);

/** Compatibility aliases, legacy tests used NetUrl_* prefix; keep both. */
#define NetUrl_defaultPort Url_defaultPort
#define NetUrl_build Url_build
#define NetUrl_base64 Url_base64
#define NetUrl_basicAuth Url_basicAuth
#define NetUrl_bearerAuth Url_bearerAuth

#endif

#ifndef NET_NET_H
#define NET_NET_H

/**
 * net/net.h, THE networking surface (Legacy: net/ * as one).
 *
 * Everything network lives behind this single include under the Net_
 * namespace: JSON documents, URL/auth synthesis, the HTTP client, the WebSocket
 * client, and the micro server. Sub-modules stay includable individually; this
 * header is the door engine code uses.
 */

#include "vex.h"
#include "net/frame_inbox.h"
#include "net/http.h"
#include "net/json.h"
#include "net/url.h"
#include "net/vex_ws_source.h"
#include "net/websocket.h"

/** --- Combined conveniences: HTTP + JSON in one call each --- */

/**
 * GET text into bodyOut (NUL-terminated). Returns HTTP status or -1 on
 * transport failure.
 */
i64 Net_get(const utf8 *host, i32 port, const utf8 *path,
                utf8 *bodyOut, bytes cap);

/** GET and parse a JSON document in one shot using caller storage. */
bool Net_getJson(const utf8 *host, i32 port, const utf8 *path,
                 JsonDoc *doc, JsonNode *nodes, u32 nodeCap,
                 utf8 *scratch, u32 scratchCap);

/**
 * POST a pre-rendered JSON body; response lands in respBody. Returns HTTP
 * status or -1 on transport failure.
 */
i64 Net_postJson(const utf8 *host, i32 port, const utf8 *path,
                     const utf8 *jsonBody, utf8 *respBody, bytes cap);

#endif

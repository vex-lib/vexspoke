/**
 * src/net/netfacade.c, the combined conveniences promised by net/net.h.
 *
 * Thin glue: each call is one HttpRequest + one Json_parse. All storage is
 * the caller's; nothing here allocates.
 */

#include "vex.h"
#include "net/net.h"


;;DEFINITION
/**
 * ============================================================================
 * DEFINITION: Netfacade
 * ============================================================================
 * Thin glue layer delivering the combined conveniences promised by net/net.h:
 * each call is one HttpRequest plus (for the JSON variants) one Json_parse.
 * All storage is the caller's, nothing here allocates; the JSON GET path
 * uses a fixed 16 KiB thread-local body buffer. Lives at R2 as a leaf network
 * behavior consumed by api-haven connectors and R5 applications.
 * ============================================================================
 */

;;OVERVIEW
/**
 * ============================================================================
 * MODULE: Netfacade (net/netfacade.c)
 * ============================================================================
 * the combined conveniences promised by net/net.h.
 *
 * STRUCT FIELDS: none, procedural (operates on Http/URL/transport backends (facade))
 *
 * FUNCTION REGISTRY:
 * ----------------------------------------------------------------------------
 * Core Functions:
 *   - Json_parse(doc, nodes, nodeCap, scratch, scratchCap, body)
 *   - Net_postJson(host, port, path, jsonBody, respBody, cap)
 *
 * Getters:
 *   - Net_get(host, port, path, bodyOut, cap)
 *   - Net_getJson(host, port, path, doc, nodes, nodeCap, scratch, scratchCap)
 * ============================================================================
 */


i64 Net_get(const utf8 *host, i32 port, const utf8 *path,
                utf8 *bodyOut, bytes cap) {
    HttpRequest req = {
        .method = "GET",
        .host = host,
        .port = port,
        .path = path,
    };
    HttpResponse resp;
    memset(&resp, 0, sizeof resp);
    resp.body = bodyOut;
    resp.bodyCap = cap;
    if (!Http_perform(&req, &resp))
        return -1;
    return resp.status;
}

bool Net_getJson(const utf8 *host, i32 port, const utf8 *path,
                 JsonDoc *doc, JsonNode *nodes, u32 nodeCap,
                 utf8 *scratch, u32 scratchCap) {
    static _Thread_local utf8 body[16384];
    HttpRequest req;
    memset(&req, 0, sizeof req);
    req.method = "GET";
    req.host = host;
    req.port = port;
    req.path = path;
    HttpResponse resp;
    memset(&resp, 0, sizeof resp);
    resp.body = body;
    resp.bodyCap = sizeof(body);
    if (!Http_perform(&req, &resp))
        return false;
    if (resp.status != 200)
        return false;
    return Json_parse(doc, nodes, nodeCap, scratch, scratchCap, body);
}

i64 Net_postJson(const utf8 *host, i32 port, const utf8 *path,
                     const utf8 *jsonBody, utf8 *respBody, bytes cap) {
    HttpHeader headers[1] = {
        { .name = "Content-Type", .value = "application/json" },
    };
    HttpRequest req = {
        .method = "POST",
        .host = host,
        .port = port,
        .path = path,
        .headers = headers,
        .headerCount = 1,
        .body = jsonBody,
        .bodyLen = strlen(jsonBody),
    };
    HttpResponse resp;
    memset(&resp, 0, sizeof resp);
    resp.body = respBody;
    resp.bodyCap = cap;
    if (!Http_perform(&req, &resp))
        return -1;
    return resp.status;
}

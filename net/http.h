#ifndef NET_HTTP_H
#define NET_HTTP_H

#include "vex.h"
#include <pthread.h>

/**
 * net/http.h, HTTP/1.1 client & micro server over BSD sockets
 * (Legacy: net/HTTPClient.java, net/HTTPServer.java, net/PollRequest.java).
 *
 * One transport, two directions. The client performs one request per call
 * (Connection: close semantics) into caller-owned buffers, nothing inside
 * this module allocates. TLS is not wired yet: http:// only until a curl
 * backend lands behind the same surface (the legacy used libcurl for https).
 */

#define HTTP_MAX_HEADERS 16

typedef struct HttpHeader {
    const utf8 *name;
    const utf8 *value;
} HttpHeader;

typedef struct HttpRequest {
    const utf8 *scheme; /** "http" default, "https" requires TLS backend */
    const utf8 *method; /** "GET", "POST", ... default "GET" */
    const utf8 *host; /** required */
    i32 port; /** 0 => 80 */
    const utf8 *path; /** default "/" */
    const HttpHeader *headers;
    u32 headerCount;
    const utf8 *body; /** nullptr = no body */
    bytes bodyLen;
    u32 timeoutMs; /** connect+read budget, default 5000 */
} HttpRequest;

static inline HttpRequest HttpRequest_3(const utf8 *host, i32 port, const utf8 *path) {
    return (HttpRequest) { .scheme = "http", .method = "GET", .host = host,
        .port = port, .path = path, .timeoutMs = 5000u };
}
#define HttpRequest(...) CONSTRUCTOR_DISPATCH(HttpRequest, __VA_ARGS__)
;;SETTER
static inline fn HttpRequest_setScheme(HttpRequest *request, const utf8 *scheme) {
    if (request)
        (*request).scheme = scheme;
}
;;SETTER
static inline fn HttpRequest_setMethod(HttpRequest *request, const utf8 *method) {
    if (request)
        (*request).method = method;
}
;;SETTER
static inline fn HttpRequest_setHeaders(HttpRequest *request,
                                          const HttpHeader *headers, u32 count) {
    if (request) { (*request).headers = headers; (*request).headerCount = count; }
}
;;SETTER
static inline fn HttpRequest_setBody(HttpRequest *request, const utf8 *body, bytes length) {
    if (request) { (*request).body = body; (*request).bodyLen = length; }
}
;;SETTER
static inline fn HttpRequest_setTimeout(HttpRequest *request, u32 timeoutMilliseconds) {
    if (request)
        (*request).timeoutMs = timeoutMilliseconds;
}

typedef struct HttpResponse {
    bool ok; /** transport-level success; status may still be 4xx */
    i32 status;
    utf8 contentType[128];
    utf8 *body; /** caller-owned receive buffer */
    bytes bodyCap;
    bytes bodyLen;
} HttpResponse;

static inline HttpResponse HttpResponse_2(utf8 *body, bytes capacity) {
    return (HttpResponse) { .status = -1, .body = body, .bodyCap = capacity };
}
#define HttpResponse(...) CONSTRUCTOR_DISPATCH(HttpResponse, __VA_ARGS__)

/**
 * Execute one request. Fills resp; body is written into (*resp).body up to
 * bodyCap and NUL-terminated when it fits.
 */
bool Http_perform(const HttpRequest *req, HttpResponse *resp);

/** --- Micro server --- */

/**
 * What the handler sees of one exchange. body points into an internal
 * buffer valid only during the callback.
 */
typedef struct HttpExchange {
    utf8 method[16];
    utf8 path[1024];
    const utf8 *body;
    bytes bodyLen;
} HttpExchange;

typedef fn (*HttpHandler)(const HttpExchange *exchange, i32 clientFd, any userdata);

typedef struct HttpServer {
    i32 listenFd;
    thread worker;
    volatile bool running;
    HttpHandler handler;
    any userdata;
} HttpServer;

/**
 * Bind + listen + spawn the accept loop on its own thread. Returns false on
 * socket failure; portOut receives the bound port (use 0 to pick ephemeral).
 */
bool HttpServer_start(HttpServer *server, i32 port, HttpHandler handler,
                      any userdata, i32 *portOut);

/** Stop accepting and close the listener. In-flight handler finishes. */
fn HttpServer_stop(HttpServer *server);

/** Handler-side responder: writes a full response on the open connection. */
fn Http_respond(i32 clientFd, i32 status, const utf8 *contentType,
                  const utf8 *body, bytes bodyLen);

#endif

#ifndef NET_WEBSOCKET_INTERNAL_H
#define NET_WEBSOCKET_INTERNAL_H

#include "vex.h"
#include "net/websocket.h"

/** Parsed WebSocket endpoint authority, path, port, and TLS flag. */
typedef struct WsTarget {
    utf8 host[WS_HOST_BYTES];
    utf8 path[WS_PATH_BYTES];
    i32 port;
    bool secure;
} WsTarget;

#endif

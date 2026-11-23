#ifndef VEXSPOKE_TEST_TYPES_H
#define VEXSPOKE_TEST_TYPES_H

#include "vex.h"
#include <stdatomic.h>
#include <sys/types.h>
#include "deferred/dispatch.h"
#include "reactive/reactive.h"

/** Stability-test key/sequence pair for sort_test.c. */
typedef struct StableItem {
    u32 key;
    u32 sequence;
} StableItem;

/** Traversal trace buffer for tree_sit_test.c. */
typedef struct Trace {
    i32 ids[64];
    i32 depths[64];
    bytes count;
    i32 stop_after;
} Trace;

/** Deferred dispatch test job payload for dispatch_test.c. */
typedef struct Job {
    Dispatch *queue;
    i32 id;
    i32 *next;
    i32 deliveries;
    atomic_bool done;
    thread consumer;
} Job;

/** Child peer process handle for websocket_test.c. */
typedef struct PeerContext {
    pid_t pid;
    i32 readFd;
} PeerContext;

/** Worker thread argument for reactive_test.c. */
typedef struct SetterArg {
    Reactive *r;
    u64 n;
} SetterArg;

/** Reflection getter test holder for reflection_test.c. */
typedef struct Holder {
    pointer value;
} Holder;

/** CircleArray walk verification counters for circle_array_test.c. */
typedef struct WalkStats {
    bytes count;
    bytes badDistance;
    bytes nullElement;
    bytes mismatchedOffset;
    i64 checksum;
} WalkStats;

/** Spatial structure cell payload for spatial_struct_test.c. */
typedef struct CellPayload {
    i32 val;
    f32 weight;
} CellPayload;

#endif

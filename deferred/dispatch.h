#ifndef DISPATCH_DISPATCH_H
#define DISPATCH_DISPATCH_H

#include "vex.h"
#include "nio/mem.h"
#include "re/atomic/atomic.h"

/**
 * MPSC mailbox: producers post; one designated consumer drains on its own
 * thread (the UI host chooses Thread 0). No worker, wakeup or scheduler here.
 * Context is borrowed, opaque and never inspected. Keep context AND callback
 * code alive until delivery or externally coordinated shutdown.
 *
 * One drain snapshots a FIFO batch. Callback posts wait for a later pass.
 * Nested/concurrent drains return false. Callbacks run outside the post lock
 * and must return normally and promptly; a whole batch has no time budget.
 * Reusable d64 buffers avoid allocation during drain. Post may grow its
 * pending buffer at a new high-water mark: not a hard realtime operation.
 * Reserve/growth budgeting and typed Signal coalescing are separate concerns.
 */
typedef fn (*DispatchFn)(any context);

/** Behaviorless slot record, storage owned exclusively by Dispatch. */
typedef struct DispatchItem {
    DispatchFn fn;
    any context;
} DispatchItem;

/**
 * SpinLock lock              - one-shot post/snapshot admission
 * DispatchItem *items        - producer buffer, guarded by lock
 * DispatchItem *batch        - consumer buffer, guarded by draining
 * atomic_size_t pendingCount - pending only, excludes active batch
 */
;;CLASSNAME("Dispatch")
CLASS(Dispatch) {
    SpinLock lock;
    DispatchItem *items;
    bytes count;
    bytes cap;
    DispatchItem *batch;
    bytes batchCap;
    atomic_bool draining;
    atomic_size_t pendingCount;
    _Atomic u64 drainedCount;
};

static inline Dispatch Dispatch_zero()
{
    Dispatch out;
    out.id = 0;
    out.pointer = nullptr;
    return out;
}

Dispatch Dispatch_0();
#define Dispatch() Dispatch_0()

/**
 * Stop producers and exclude other callers BEFORE free; also never free from
 * a handler. Returns false on null or active drain. Dropped jobs are not invoked
 * or disposed: the owner must arrange cleanup of borrowed contexts itself.
 */
bool Dispatch_releaseBackingRaw(Dispatch self);
#define Dispatch_free(obj) ({ \
    bool _vex_df_ok = Dispatch_releaseBackingRaw(obj); \
    if (_vex_df_ok) { \
        (discard) Object_free(obj); \
    } \
    _vex_df_ok; \
})

/**
 * True transfers responsibility for delivery to the queue, not payload ownership.
 * False = invalid, contention, capacity overflow or OOM; nothing was enqueued.
 * Caller retains responsibility and may retry LATER, never spin on Thread 0.
 */
bool Dispatch_post(Dispatch self, DispatchFn fn, any context);

/**
 * True = captured batch processed (including empty); false = null or busy.
 * No allocation, no waiting for the post lock, no callback under that lock.
 */
bool Dispatch_drain(Dispatch self);

/** Atomic telemetry snapshots; not lifetime or shutdown synchronization. */
bytes Dispatch_pending(Dispatch self);
u64 Dispatch_getDrainedCount(Dispatch self);

#endif

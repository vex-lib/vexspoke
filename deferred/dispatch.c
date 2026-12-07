#include "vex.h"
#include "deferred/dispatch.h"
#include "nio/vexspoke_memory.h"
#include "re/type/re_type.h"

;;DEFINITION
/** The deferred-behavior mailbox. It exists so a caller can hand work to another
 * thread without owning that thread: post appends one (fn, context) slot under a
 * single-try lock, and drain swaps the pending buffer for a reusable one under
 * the lock before invoking its snapshot outside it. Admission never spins and
 * storage grows by checked doubling. Posts made during delivery stay pending for
 * the next pass, the atomic draining flag rejects nested or concurrent drains,
 * and payloads are borrowed and opaque, the mailbox schedules nothing and owns
 * nothing it delivers. */

;;OVERVIEW
/**
 * CLASS: Dispatch, L2 Behavior, MPSC mailbox with one consumer.
 * FIELDS: SpinLock lock; DispatchItem *items; bytes count, cap;
 * DispatchItem *batch; bytes batchCap; atomic_bool draining;
 * atomic_size_t pendingCount; atomic u64 drainedCount.
 * SLOT: DispatchItem { DispatchFn fn; any context; } (behaviorless).
 * CONSTRUCTOR: Dispatch() / Dispatch_0().
 * CORE: Dispatch_drain, Dispatch_free. SETTER: Dispatch_post.
 * GETTERS: Dispatch_pending, Dispatch_getDrainedCount. HELPERS: none.
 *
 * Single-try admission never spins. Pending storage grows with checked
 * doubling. Drain swaps reusable buffers under the lock, then invokes its
 * snapshot outside it. Posts made during delivery remain pending next pass.
 * Atomic draining rejects nested/concurrent drains; telemetry is read-only.
 * Payloads are borrowed and opaque. No scheduling, coalescing or ownership
 * transfer of context. Free requires external exclusion of all API callers.
 */

;;GETTER
static inline any DispatchItem_context(readonly DispatchItem *s)
{
    return (*s).context;
}
;;SETTER
static inline fn DispatchItem_setContext(DispatchItem *s, any v)
{
    (*s).context = v;
}
;;GETTER
static inline DispatchFn DispatchItem_fn(readonly DispatchItem *s)
{
    return (*s).fn;
}
;;SETTER
static inline fn DispatchItem_setFn(DispatchItem *s, DispatchFn v)
{
    (*s).fn = v;
}

;;GETTER
static inline DispatchItem * Dispatch_batch(Dispatch s)
{
    DispatchData *x = s.pointer;
    if(!x || x == FREED)
        return nullptr;

    return (*x).batch;
}
;;SETTER
static inline fn Dispatch_setBatch(Dispatch s, DispatchItem * v)
{
    DispatchData *x = s.pointer;
    if(!x || x == FREED)
        return;

    (*x).batch = v;
}
;;GETTER
static inline bytes Dispatch_batchCap(Dispatch s)
{
    DispatchData *x = s.pointer;
    if(!x || x == FREED)
        return 0;

    return (*x).batchCap;
}
;;SETTER
static inline fn Dispatch_setBatchCap(Dispatch s, bytes v)
{
    DispatchData *x = s.pointer;
    if(!x || x == FREED)
        return;

    (*x).batchCap = v;
}
;;GETTER
static inline bytes Dispatch_cap(Dispatch s)
{
    DispatchData *x = s.pointer;
    if(!x || x == FREED)
        return 0;

    return (*x).cap;
}
;;SETTER
static inline fn Dispatch_setCap(Dispatch s, bytes v)
{
    DispatchData *x = s.pointer;
    if(!x || x == FREED)
        return;

    (*x).cap = v;
}
;;GETTER
static inline bytes Dispatch_count(Dispatch s)
{
    DispatchData *x = s.pointer;
    if(!x || x == FREED)
        return 0;

    return (*x).count;
}
;;SETTER
static inline fn Dispatch_setCount(Dispatch s, bytes v)
{
    DispatchData *x = s.pointer;
    if(!x || x == FREED)
        return;

    (*x).count = v;
}
;;GETTER
static inline readonly au64 *Dispatch_drainedCountPtr(Dispatch s)
{
    DispatchData *x = s.pointer;
    if(!x || x == FREED)
        return nullptr;

    return &(*x).drainedCount;
}
;;GETTER
static inline au64 *Dispatch_drainedCountMut(Dispatch s)
{
    DispatchData *x = s.pointer;
    if(!x || x == FREED)
        return nullptr;

    return &(*x).drainedCount;
}
;;GETTER
static inline atomic_bool *Dispatch_drainingMut(Dispatch s)
{
    DispatchData *x = s.pointer;
    if(!x || x == FREED)
        return nullptr;

    return &(*x).draining;
}
;;GETTER
static inline DispatchItem * Dispatch_items(Dispatch s)
{
    DispatchData *x = s.pointer;
    if(!x || x == FREED)
        return nullptr;

    return (*x).items;
}
;;SETTER
static inline fn Dispatch_setItems(Dispatch s, DispatchItem * v)
{
    DispatchData *x = s.pointer;
    if(!x || x == FREED)
        return;

    (*x).items = v;
}
;;GETTER
static inline SpinLock *Dispatch_lockMut(Dispatch s)
{
    DispatchData *x = s.pointer;
    if(!x || x == FREED)
        return nullptr;

    return &(*x).lock;
}
;;GETTER
static inline readonly atomic_size_t *Dispatch_pendingCountPtr(Dispatch s)
{
    DispatchData *x = s.pointer;
    if(!x || x == FREED)
        return nullptr;

    return &(*x).pendingCount;
}
;;GETTER
static inline atomic_size_t *Dispatch_pendingCountMut(Dispatch s)
{
    DispatchData *x = s.pointer;
    if(!x || x == FREED)
        return nullptr;

    return &(*x).pendingCount;
}

static any dispatchRealloc(any ptr, bytes numBytes)
{
    if (!ptr)
        return MemoryArena_alloc(Vexspoke_arena(), TYPE_BYTE_ARRAY, numBytes);

    return MemoryArena_realloc(Vexspoke_arena(), ptr, numBytes);
}

Dispatch Dispatch_0() {
    DispatchData *dataPtr = (DispatchData*) Memory_alloc(TYPE_BYTE_ARRAY, Vexspoke_arena(), sizeof(DispatchData));
    if (!dataPtr)
        return Dispatch_zero();
    memset(dataPtr, 0, sizeof(DispatchData));
    Dispatch self;
    self.id = TYPE_BYTE_ARRAY;
    self.pointer = dataPtr;
    *Dispatch_lockMut(self) = (SpinLock) {0};
    atomic_init(Dispatch_drainingMut(self), false);
    atomic_init(Dispatch_pendingCountMut(self), 0);
    atomic_init(Dispatch_drainedCountMut(self), 0);
    return self;
}

bool Dispatch_post(Dispatch self, DispatchFn fn, any context) {
    if (!self.pointer || self.pointer == FREED || !fn)
        return false;
    if (!SpinLock_tryLock(Dispatch_lockMut(self)))
        return false;
    if (Dispatch_count(self) == Dispatch_cap(self)) {
        if (Dispatch_cap(self) > SIZE_MAX / sizeof(DispatchItem) / 2) {
            SpinLock_unlock(Dispatch_lockMut(self));
            return false;
        }
        bytes cap = Dispatch_cap(self) ? Dispatch_cap(self) * 2 : 8;
        DispatchItem *items = (DispatchItem*) dispatchRealloc(Dispatch_items(self), cap * sizeof(DispatchItem));
        if (!items) {
            SpinLock_unlock(Dispatch_lockMut(self));
            return false;
        }
        Dispatch_setItems(self, items);
        Dispatch_setCap(self, cap);
    }
    DispatchItem *item = &Dispatch_items(self)[Dispatch_count(self)];
    DispatchItem_setFn(item, fn);
    DispatchItem_setContext(item, context);
    Dispatch_setCount(self, Dispatch_count(self) + 1u);
    atomic_store_explicit(Dispatch_pendingCountMut(self), Dispatch_count(self), memory_order_relaxed);
    SpinLock_unlock(Dispatch_lockMut(self));
    return true;
}

bool Dispatch_drain(Dispatch self) {
    if (!self.pointer || self.pointer == FREED)
        return false;
    bool expected = false;
    if (!atomic_compare_exchange_strong_explicit(Dispatch_drainingMut(self), &expected, true,
                                                 memory_order_acquire, memory_order_relaxed))
        return false;
    if (!SpinLock_tryLock(Dispatch_lockMut(self))) {
        atomic_store_explicit(Dispatch_drainingMut(self), false, memory_order_release);
        return false;
    }
    bytes n = Dispatch_count(self);
    if (n != 0) {
        DispatchItem *batch = Dispatch_items(self);
        bytes cap = Dispatch_cap(self);
        Dispatch_setItems(self, Dispatch_batch(self));
        Dispatch_setCap(self, Dispatch_batchCap(self));
        Dispatch_setBatch(self, batch);
        Dispatch_setBatchCap(self, cap);
        Dispatch_setCount(self, 0);
        atomic_store_explicit(Dispatch_pendingCountMut(self), 0, memory_order_relaxed);
    }
    SpinLock_unlock(Dispatch_lockMut(self));
    for (bytes i = 0; i < n; i++) {
        DispatchItem *item = &Dispatch_batch(self)[i];
        DispatchItem_fn(item)(DispatchItem_context(item));
        atomic_fetch_add_explicit(Dispatch_drainedCountMut(self), 1, memory_order_relaxed);
    }
    atomic_store_explicit(Dispatch_drainingMut(self), false, memory_order_release);
    return true;
}

bool Dispatch_releaseBackingRaw(Dispatch self) {
    DispatchData *x = self.pointer;
    if (!x || x == FREED)
        return false;
    if (atomic_load_explicit(Dispatch_drainingMut(self), memory_order_acquire))
        return false;
    if (Dispatch_count(self) > 0)
        fprint(stderr, "dispatch: dropping ", Dispatch_count(self), " undelivered item(s) at free");
    MemoryArena_free(Vexspoke_arena(), Dispatch_items(self));
    MemoryArena_free(Vexspoke_arena(), Dispatch_batch(self));
    Dispatch_setItems(self, nullptr);
    Dispatch_setBatch(self, nullptr);
    return true;
}

bytes Dispatch_pending(Dispatch self) {
    return (self.pointer && self.pointer != FREED) ? atomic_load_explicit(Dispatch_pendingCountPtr(self), memory_order_relaxed) : 0;
}

u64 Dispatch_getDrainedCount(Dispatch self) {
    return (self.pointer && self.pointer != FREED) ? atomic_load_explicit(Dispatch_drainedCountPtr(self), memory_order_relaxed) : 0;
}

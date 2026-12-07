#include "vex.h"
#include "thread/reactive.h"

#include "re/atomic/atomic.h"
#include "nio/mem.h"
#include "nio/vexspoke_memory.h"
#include "oop/vexspoke_type.h"
#include "struct/hash_map.h"

;;DEFINITION
/**
 * ============================================================================
 * DEFINITION: ReactiveThread
 * ============================================================================
 * The reactive delivery worker: one supervised Thread whose only job is to drain
 * queued reactive boxes on its own platform thread. A producer on any thread
 * stores a value and calls ReactiveThread_wake(box); the queued set (one entry
 * per box, under a spinlock) guarantees the box is enqueued once, so many stores
 * collapse into one drain. The job pops a box, clears its queued entry, and calls
 * Reactive_drain, so the box's onSet/onChanged/onNullptr observers run on this
 * thread, coalesced, in FIFO order.
 * ============================================================================
 */

;;OVERVIEW
/**
 * ============================================================================
 * MODULE: ReactiveThread (thread/reactive.c)
 * ============================================================================
 * the reactive delivery worker (the generic R2 owner).
 *
 * --FIELDS-------------------------------
 *   Thread   *s_core         shared default worker (lazy singleton)
 *   SpinLock  s_lock         guards s_queued
 *   Map      *s_queued       box pointer => 1 (queued, not yet drained)
 *
 * FUNCTION REGISTRY:
 * ----------------------------------------------------------------------------
 * Core Functions:
 *   - ReactiveThread_invoke()
 *   - ReactiveThread_core() / ReactiveThread_start() / ReactiveThread_shutdown()
 *   - ReactiveThread_wake(box) / ReactiveThread_wakeOn(worker, box)
 *   - ReactiveThread_adopt(box) / ReactiveThread_release(box)
 *   - ReactiveThread_isQueued(box) / ReactiveThread_pending()
 *   - ReactiveThread_stop(worker) / ReactiveThread_free(worker)
 * ============================================================================
 */

/** thread/reactive.c, reactive delivery worker. */

static Thread s_core = {0};
static SpinLock s_lock = SPIN_LOCK_INIT;
static Map s_queued;

static fn deliverToReactiveThread(Reactive *box); /** the default delivery hook */

static Map queued()
{
    if(!s_queued.pointer)
        s_queued = HashMap(u64, u8, 64, Vexspoke_arena());

    return s_queued;
}

/**
 * One pass: pop a box, forget it is queued, drain it. Dropping the queued entry
 * BEFORE the drain lets a callback that re-wakes the same box queue it for the
 * NEXT pass (coalesced, and never a same-stack re-entry).
 */
static fn reactive_job(Thread self, any task) {
    (discard) self;
    if (task == nullptr)
        return;
    Reactive *box = (Reactive*) task;
    SpinLock_lock(&s_lock);
    Map q = queued();
    if (q.pointer != nullptr)
        Map_remove(q, (u64)(pointer) box);
    SpinLock_unlock(&s_lock);
    Reactive_drain(box);
}

Thread ReactiveThread_invoke() {
    return Thread(TYPE_THREAD_REACTIVE_SINGLETON, reactive_job, 2048, false, false);
}

Thread ReactiveThread_core() {
    if (s_core.pointer == nullptr) {
        s_core = Thread(TYPE_THREAD_REACTIVE_SINGLETON, reactive_job, 2048, false, false);
        if (s_core.pointer != nullptr)
            Thread_run(s_core);
    }
    return s_core;
}

/**
 * Adopt the shared worker as the process default delivery: from here, a plain
 * set on any box that has not opted out schedules this worker's drain.
 */
bool ReactiveThread_start() {
    Thread core = ReactiveThread_core();
    if (core.pointer == nullptr)
        return false;
    Reactive_setDefaultDelivery(deliverToReactiveThread);
    return true;
}

fn ReactiveThread_shutdown() {
    if (Reactive_getDefaultDelivery() == deliverToReactiveThread)
        Reactive_setDefaultDelivery(nullptr);
    if (s_core.pointer != nullptr) {
        Thread core = s_core;
        s_core = Thread_zero();
        Thread_stop(core);
        Thread_free(core);
    }
}

/**
 * Queue-once: the win is deciding "is it already queued?" under the lock, so N
 * concurrent wakes still submit at most one box.
 */
static bool queueBox(Thread worker, Reactive *box) {
    if (worker.pointer == nullptr || box == nullptr)
        return false;
    u64 key = (u64)(pointer) box;
    SpinLock_lock(&s_lock);
    Map q = queued();
    bool already = (q.pointer != nullptr) && Map_containsKey(q, key);
    if(!already && q.pointer)
        Map_put(q, key, (u8) 1u);
    SpinLock_unlock(&s_lock);
    if (already)
        return true;
    if (!Thread_submit(worker, box)) {
        SpinLock_lock(&s_lock);
        Map_remove(queued(), key);
        SpinLock_unlock(&s_lock);
        return false;
    }
    return true;
}

bool ReactiveThread_wakeOn(Thread worker, Reactive *box) {
    return queueBox(worker, box);
}

bool ReactiveThread_wake(Reactive *box) {
    return queueBox(ReactiveThread_core(), box);
}

/**
 * The delivery hook: bound to a box so a plain set schedules this worker. It
 * runs on the WRITER's thread and only queues, never fires observers.
 */
static fn deliverToReactiveThread(Reactive *box) {
    ReactiveThread_wake(box);
}

bool ReactiveThread_adopt(Reactive *box) {
    if (box == nullptr)
        return false;
    Reactive_setDelivery(box, deliverToReactiveThread);
    return true;
}

fn ReactiveThread_release(Reactive *box) {
    if (box == nullptr)
        return;
    Reactive_setDelivery(box, nullptr);
    SpinLock_lock(&s_lock);
    if (s_queued.pointer != nullptr)
        Map_remove(s_queued, (u64)(pointer) box);
    SpinLock_unlock(&s_lock);
}

bool ReactiveThread_isQueued(readonly Reactive *box) {
    if (box == nullptr)
        return false;
    SpinLock_lock(&s_lock);
    bool q = (s_queued.pointer != nullptr) && Map_containsKey(s_queued, (u64)(pointer) box);
    SpinLock_unlock(&s_lock);
    return q;
}

bytes ReactiveThread_pending() {
    SpinLock_lock(&s_lock);
    bytes n = (s_queued.pointer != nullptr) ? Map_size(s_queued) : 0;
    SpinLock_unlock(&s_lock);
    return n;
}

fn ReactiveThread_stop(Thread worker) {
    Thread_stop(worker);
}

fn ReactiveThread_free(Thread worker) {
    if (worker.pointer == s_core.pointer)
        return;
    Thread_free(worker);
}

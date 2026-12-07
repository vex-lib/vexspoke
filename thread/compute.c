#include "vex.h"
#include "thread/compute.h"

#include "oop/vexspoke_type.h"

;;DEFINITION
/**
 * ============================================================================
 * DEFINITION: ComputeThread
 * ============================================================================
 * The heavy-work job system: a small fixed pool of supervised Thread workers that
 * run ComputeJob handles. Every role thread shares ONE job shape (a tagged
 * ComputeJob), so a generic job can be submitted to the pool or to any specific
 * established worker (event/draw/ui/scripting/networking) through
 * ComputeThread_submitTo. Dispatch is round-robin: each worker owns its own
 * queue, so the pool balances without a shared ring. Fire-and-forget: a job that
 * needs to publish a result sets a reactive, waking back onto the reactive
 * thread; the reactive thread never blocks here.
 * ============================================================================
 */

;;OVERVIEW
/**
 * ============================================================================
 * MODULE: ComputeThread (thread/compute.c)
 * ============================================================================
 * the heavy-work job pool (the parking lot).
 *
 * STRUCT FIELDS (local to this file):
 * ----------------------------------------------------------------------------
 *   Thread s_pool[COMPUTE_POOL_MAX];  // lazily started workers
 *   bytes s_poolCount;                // live pool size
 *   atomic bytes s_rr;               // round-robin cursor
 *
 * FUNCTION REGISTRY:
 * ----------------------------------------------------------------------------
 * Core Functions:
 *   - ComputeJob_isJob(task) / ComputeJob_run(task)
 *   - ComputeThread_invoke()
 *   - ComputeThread_start(count)
 *   - ComputeThread_submit(job) / ComputeThread_submitTo(worker, job)
 *   - ComputeThread_stop() / ComputeThread_free() / ComputeThread_count()
 * ============================================================================
 */


;;GETTER
static inline any ComputeJob_ctx(readonly ComputeJob *s)
{
    return (*s).ctx;
}
;;GETTER
static inline ComputeJobFn ComputeJob_onDone(readonly ComputeJob *s)
{
    return (*s).onDone;
}
;;GETTER
static inline ComputeJobFn ComputeJob_runRaw(readonly ComputeJob *s)
{
    return (*s).run;
}
;;GETTER
static inline u64 ComputeJob_tag(readonly ComputeJob *s)
{
    return (*s).tag;
}

/** thread/compute.c, heavy-work job pool. */

#define COMPUTE_POOL_MAX 8

static Thread s_pool[COMPUTE_POOL_MAX];
static bytes s_poolCount = 0;
static atomic bytes s_rr = 0;

/** The one body every compute worker runs: a popped task is a ComputeJob. */
static fn compute_job(Thread self, any task) {
    (discard) self;
    ComputeJob_run(task);
}

bool ComputeJob_isJob(immutable task) {
    readonly ComputeJob *job = (readonly ComputeJob*) task;
    return job != nullptr && ComputeJob_tag(job) == COMPUTE_JOB_TAG;
}

bool ComputeJob_run(any task) {
    ComputeJob *job = (ComputeJob*) task;
    if (!ComputeJob_isJob(job))
        return false;
    if (ComputeJob_runRaw(job) != nullptr)
        ComputeJob_runRaw(job)(ComputeJob_ctx(job));
    if (ComputeJob_onDone(job) != nullptr)
        ComputeJob_onDone(job)(ComputeJob_ctx(job));
    return true;
}

Thread ComputeThread_invoke() {
    Thread worker = Thread(TYPE_THREAD_COMPUTE_SINGLETON, compute_job, 4096, false, false);
    if (worker.pointer != nullptr)
        Thread_run(worker);
    return worker;
}

bool ComputeThread_start(bytes count) {
    if (count == 0)
        count = 1;
    if (count > COMPUTE_POOL_MAX)
        count = COMPUTE_POOL_MAX;
    for (bytes i = 0; i < count; i++) {
        if (s_pool[i].pointer != nullptr)
            continue;
        Thread worker = ComputeThread_invoke();
        if (worker.pointer == nullptr)
            return false;
        s_pool[i] = worker;
        if (s_poolCount < i + 1)
            s_poolCount = i + 1;
    }
    return true;
}

bool ComputeThread_submit(ComputeJob *job) {
    if (job == nullptr || s_poolCount == 0)
        return false;
    bytes start = atomic_fetch_add_explicit(&s_rr, 1, memory_order_relaxed);
    for (bytes i = 0; i < s_poolCount; i++) {
        Thread worker = s_pool[(start + i) % s_poolCount];
        if (worker.pointer != nullptr && Thread_submit(worker, job))
            return true;
    }
    return false;
}

bool ComputeThread_submitTo(Thread worker, ComputeJob *job) {
    return worker.pointer != nullptr && job != nullptr && Thread_submit(worker, job);
}

fn ComputeThread_stop() {
    for (bytes i = 0; i < COMPUTE_POOL_MAX; i++)
        Thread_stop(s_pool[i]);
}

fn ComputeThread_free() {
    for (bytes i = 0; i < COMPUTE_POOL_MAX; i++) {
        Thread_free(s_pool[i]);
        s_pool[i] = Thread_zero();
    }
    s_poolCount = 0;
}

bytes ComputeThread_count() {
    return s_poolCount;
}

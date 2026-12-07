#include "vex.h"
#include "thread/vexspoke_thread.h"

#include <pthread.h>
#include <time.h>

#include "nio/mem.h"
#include "oop/vexspoke_type.h"
#include "struct/hash_map.h"
#include "struct/list.h"
#include "nio/vexspoke_memory.h"
#include "thread/thread_internal.h"

;;DEFINITION
/**
 * ============================================================================
 * DEFINITION: Thread
 * ============================================================================
 * The worker-thread engine (Legacy: the six *Thread.java classes): a
 * supervised pthread wrapper with an atomic state flag, a RingBuffer task
 * queue, and an optional idle-tick job. Thread(...) allocates from the memory
 * arena and registers the handle in a central Map; Thread_run spawns the
 * platform thread, Thread_stop flips state and joins, Thread_free tears down
 * queue, registry entry, and block. Core handles are immune to stop/free
 * unless the system-shutdown path forces them. Lives at R2 as a leaf
 * threading behavior.
 * ============================================================================
 */

;;OVERVIEW
/**
 * ============================================================================
 * CLASS: Thread (thread/thread.c)
 * ============================================================================
 * the worker-thread engine (Legacy: the six *Thread.java
 *
 * --FIELDS-------------------------------
 *   atomic i32 state        0 = STOPPED, 1 = RUNNING
 *   u64 typeId               block-header type (TYPE_THREAD_*)
 *   thread platform          native platform thread handle
 *   bool platformStarted     platform thread spawned flag
 *   RingBuffer queue         any task slot ring
 *   Thread_Job job           per-pass task body callback
 *   bool tickWhenIdle        run job with nullptr task when idle
 *   bool core                core handle: immune to stop/free
 *
 * FUNCTION REGISTRY:
 * ----------------------------------------------------------------------------
 * Constructors:
 *   - Thread(typeId, job, queueCapacity, tickWhenIdle, core)
 *
 * Core Functions:
 *   - Thread_run(self)
 *   - Thread_submit(self, task)
 *   - Thread_stop(self)
 *   - Thread_free(self)
 *   - Thread_queue(self)
 *   - Thread_purpose(self)
 *   - Thread_runAll()
 *   - Thread_stopAll()
 *   - Thread_freeAll()
 *   - Thread_freeAllSystem()
 *   - Thread_count()
 *
 * Getters:
 *   - Thread_isRunning(self)
 * ============================================================================
 */


/** thread/thread.c, the worker engine (Legacy: thread/ *Thread.java). */



;;GETTER
static inline bool Thread_core(Thread s)
{
    ThreadData *x = s.pointer;
    if(!x || x == FREED)
        return false;

    return (*x).core;
}
;;SETTER
static inline fn Thread_setCore(Thread s, bool v)
{
    ThreadData *x = s.pointer;
    if(!x || x == FREED)
        return;

    (*x).core = v;
}
;;GETTER
static inline Thread_Job Thread_job(Thread s)
{
    ThreadData *x = s.pointer;
    if(!x || x == FREED)
        return nullptr;

    return (*x).job;
}
;;SETTER
static inline fn Thread_setJob(Thread s, Thread_Job v)
{
    ThreadData *x = s.pointer;
    if(!x || x == FREED)
        return;

    (*x).job = v;
}
;;GETTER
static inline thread Thread_platform(Thread s)
{
    ThreadData *x = s.pointer;
    if(!x || x == FREED)
        return (thread) 0;

    return (*x).platform;
}
;;GETTER
static inline thread *Thread_platformMut(Thread s)
{
    ThreadData *x = s.pointer;
    if(!x || x == FREED)
        return nullptr;

    return &(*x).platform;
}
;;GETTER
static inline bool Thread_platformStarted(Thread s)
{
    ThreadData *x = s.pointer;
    if(!x || x == FREED)
        return false;

    return (*x).platformStarted;
}
;;SETTER
static inline fn Thread_setPlatformStarted(Thread s, bool v)
{
    ThreadData *x = s.pointer;
    if(!x || x == FREED)
        return;

    (*x).platformStarted = v;
}
;;GETTER
static inline RingBuffer *Thread_queueMut(Thread s)
{
    ThreadData *x = s.pointer;
    if(!x || x == FREED)
        return nullptr;

    return &(*x).queue;
}
;;SETTER
static inline fn Thread_setQueue(Thread s, RingBuffer v)
{
    ThreadData *x = s.pointer;
    if(!x || x == FREED)
        return;

    (*x).queue = v;
}
;;GETTER
static inline atomic_int *Thread_stateMut(Thread s)
{
    ThreadData *x = s.pointer;
    if(!x || x == FREED)
        return nullptr;

    return &(*x).state;
}
;;GETTER
static inline bool Thread_tickWhenIdle(Thread s)
{
    ThreadData *x = s.pointer;
    if(!x || x == FREED)
        return false;

    return (*x).tickWhenIdle;
}
;;SETTER
static inline fn Thread_setTickWhenIdle(Thread s, bool v)
{
    ThreadData *x = s.pointer;
    if(!x || x == FREED)
        return;

    (*x).tickWhenIdle = v;
}
;;GETTER
static inline u64 Thread_typeId(Thread s)
{
    ThreadData *x = s.pointer;
    if(!x || x == FREED)
        return 0;

    return (*x).typeId;
}
;;SETTER
static inline fn Thread_setTypeId(Thread s, u64 v)
{
    ThreadData *x = s.pointer;
    if(!x || x == FREED)
        return;

    (*x).typeId = v;
}


#define THREAD_TASK_SIZE sizeof(any)

/** Central registry: handle address => 1. Legacy used Map.put(workerPtr, 1L). */
static Map s_workers;

static any platform_main(any arg);

;;GETTER
static u8 *RingBuffer_slots(readonly RingBuffer *ring) {
    return (*ring).slots;
}

static Map workers()
{
    if(!s_workers.pointer)
        s_workers = HashMap(u64, u8, 16, Vexspoke_arena());

    return s_workers;
}

Thread Thread_5(u64 typeId, Thread_Job job, bytes queueCapacity,
                 bool tickWhenIdle, bool core) {
    if (!job || queueCapacity == 0)
        return Thread_zero();
    ThreadData *dataPtr = Memory_alloc(typeId, Vexspoke_arena(), sizeof(ThreadData));
    if (!dataPtr)
        return Thread_zero();
    Thread t;
    t.id = typeId;
    t.pointer = dataPtr;
    atomic_init(Thread_stateMut(t), 0);
    Thread_setTypeId(t, typeId);
    Thread_setPlatformStarted(t, false);
    Thread_setJob(t, job);
    Thread_setTickWhenIdle(t, tickWhenIdle);
    Thread_setCore(t, core);
    Thread_setQueue(t, RingBuffer(THREAD_TASK_SIZE, queueCapacity));
    if (RingBuffer_slots(Thread_queueMut(t)) == nullptr) {
        MemoryArena_free(Vexspoke_arena(), dataPtr);
        return Thread_zero();
    }
    Map_put(workers(), (u64) (pointer) dataPtr, (u8) 1u);
    return t;
}

bool Thread_run(Thread self) {
    if (!self.pointer || self.pointer == FREED)
        return false;
    i32 expected = 0;
    if (!atomic_compare_exchange_strong(Thread_stateMut(self), &expected, 1))
        return true;
    if (Thread_platformStarted(self))
        Thread_setPlatformStarted(self, false);
    if (pthread_create(Thread_platformMut(self), nullptr, platform_main, self.pointer) != 0) {
        atomic_store(Thread_stateMut(self), 0);
        return false;
    }
    Thread_setPlatformStarted(self, true);
    return true;
}

bool Thread_submit(Thread self, any task) {
    if (!self.pointer || self.pointer == FREED || !task)
        return false;
    if (atomic_load(Thread_stateMut(self)) != 1)
        return false;
    return RingBuffer_push(Thread_queueMut(self), &task);
}

static fn joinPlatform(Thread self) {
    if (Thread_platformStarted(self)) {
        pthread_join(Thread_platform(self), nullptr);
        Thread_setPlatformStarted(self, false);
    }
}

fn Thread_stop(Thread self) {
    if (!self.pointer || self.pointer == FREED || Thread_core(self))
        return;
    atomic_store(Thread_stateMut(self), 0);
    joinPlatform(self);
}

/** force=true is the system-shutdown path: cores die too (legacy freeAllSystem). */
static fn freeInternal(Thread self, bool force) {
    if (!self.pointer || self.pointer == FREED)
        return;
    if (Thread_core(self) && !force)
        return;
    atomic_store(Thread_stateMut(self), 0);
    joinPlatform(self);
    RingBuffer_shutdown(Thread_queueMut(self));
    Map_remove(workers(), (u64) (pointer) self.pointer);
    MemoryArena_free(Vexspoke_arena(), self.pointer);
}

fn Thread_free(Thread self) {
    freeInternal(self, false);
}

bool Thread_isRunning(Thread self) {
    return self.pointer && self.pointer != FREED && atomic_load(Thread_stateMut(self)) == 1;
}

RingBuffer *Thread_queue(Thread self) {
    return (self.pointer && self.pointer != FREED) ? Thread_queueMut(self) : nullptr;
}

u64 Thread_purpose(Thread self) {
    return (self.pointer && self.pointer != FREED) ? Thread_typeId(self) : 0;
}

static any platform_main(any arg) {
    ThreadData *x = (ThreadData*) arg;
    Thread self;
    self.id = 0;
    self.pointer = x;
    self.id = Thread_typeId(self);
    while (atomic_load(Thread_stateMut(self)) == 1) {
        any task = nullptr;
        if (RingBuffer_pop(Thread_queueMut(self), &task)) {
            (*Thread_job(self))(self, task);
        } else if (Thread_tickWhenIdle(self)) {
            (*Thread_job(self))(self, nullptr);
        } else {
            struct timespec idle = { 0, 1000 * 1000 };
            nanosleep(&idle, nullptr);
        }
    }
    return nullptr;
}

static fn walkPool(fn (*visit)(Thread self, bool system), bool system)
{
    Map pool = workers();

    if(!pool.pointer)
        return;

    List keys = Map_keys(pool);

    if(!keys.pointer)
        return;

    bytes count = List_count(keys);

    for(bytes i = 0; i < count; i++) {
        ThreadData *td = (ThreadData*) (pointer) List_getAs(keys, i, u64);
        Thread t;
        t.id = 0;
        t.pointer = td;
        t.id = td ? Thread_typeId(t) : 0;
        visit(t, system);
    }

    List_free(keys);
}

static fn visitRun(Thread self, bool system) {
    (discard)system;
    Thread_run(self);
}

static fn visitStop(Thread self, bool system) {
    (discard)system;
    Thread_stop(self);
}

static fn visitFree(Thread self, bool system) {
    freeInternal(self, system);
}

fn Thread_runAll() {
    walkPool(visitRun, false);
}

fn Thread_stopAll() {
    walkPool(visitStop, false);
}

fn Thread_freeAll() {
    walkPool(visitFree, false);
}

fn Thread_freeAllSystem() {
    walkPool(visitFree, true);
}

bytes Thread_count() {
    return s_workers.pointer ? Map_size(s_workers) : 0;
}

string ThreadRole_name(ThreadRole role) {
    switch (role) {
        case THREAD_ROLE_MAIN:       return "_main";
        case THREAD_ROLE_ENGINE:     return "engine";
        case THREAD_ROLE_DRAW:       return "draw";
        case THREAD_ROLE_PRESENT:    return "present";
        case THREAD_ROLE_NETWORKING: return "networking";
        case THREAD_ROLE_SCRIPTING:  return "scripting";
        case THREAD_ROLE_CONSOLE:    return "console";
        case THREAD_ROLE_UI:         return "ui";
        case THREAD_ROLE_USER:       return "user";
        default:                     return "none";
    }
}

#include "vex.h"
#include "time/clock.h"

#include <math.h>
#include <sched.h>
#include <string.h>
#include <time.h>

;;DEFINITION
/**
 * ============================================================================
 * DEFINITION: Clock
 * ============================================================================
 * Nanosecond virtual clock for vexspoke and every upper tier (datamosh, meld,
 * ramon, graphvex/window, darling). Accrues monotonic hardware nanoseconds
 * scaled by timeScale into a virtual timeline, with pause freezing accrual
 * while advancing the real anchor so resuming never jumps. Uses a seqlock
 * sequence counter so concurrent readers on any thread observe a consistent
 * snapshot with zero mutex contention.
 * ============================================================================
 */

;;OVERVIEW
/**
 * ============================================================================
 * CLASS: Clock (time/clock.c)
 * ============================================================================
 * Value-type virtual timeline guarded by an atomic seqlock.
 *
 * --FIELDS-------------------------------
 * private  au64        seq                seqlock sequence counter
 * private  d64         timeScale          elapsed real-time multiplier (>= 0.0)
 * private  u64         baseRealMillis     Unix wall anchor at create/reset
 * private  u64         lastTickRealNanos  last monotonic nanosecond reading
 * private  u64         virtualTimeNanos   accumulated scaled virtual nanos
 * private  bool        paused             freezes accrual when true
 *
 * --CONSTRUCTORS-------------------------
 * public   Clock_0()                      anchored at now, scale 1.0, unpaused
 *
 * --FUNCTIONS----------------------------
 * public   Clock_tick(...)                accrues scaled elapsed nanos
 * public   Clock_stepNanos(...)           accrues and returns delta nanos
 * public   Clock_stepSeconds(...)         accrues and returns delta seconds
 * public   Clock_reset(...)               zeroes virtual time and re-anchors
 *
 * --GETTERS------------------------------
 * public   Clock_timeScale(...)           current timeScale multiplier
 * public   Clock_isPaused(...)            current pause flag
 * public   Clock_virtualTimeMillis(...)   ticked virtual milliseconds
 * public   Clock_virtualNanos(...)        lock-free continuous virtual nanos
 * public   Clock_virtualSeconds(...)      lock-free continuous virtual seconds
 * public   Clock_baseRealMillis(...)      Unix wall anchor milliseconds
 *
 * --SETTERS------------------------------
 * public   Clock_setTimeScale(...)        flushes then updates timeScale
 * public   Clock_setPaused(...)           flushes then updates paused flag
 * ============================================================================
 */

;;GETTER
static au64 *Clock_seqPtr(Clock *s)
{
    if (!s)
        return nullptr;

    return &(*s).seq;
}

;;GETTER
static readonly au64 *Clock_seqConstPtr(readonly Clock *s)
{
    if (!s)
        return nullptr;

    return &(*s).seq;
}

;;GETTER
static u64 Clock_baseRealMillisRaw(readonly Clock *s)
{
    if (!s)
        return 0ULL;

    return (*s).baseRealMillis;
}

;;SETTER
static fn Clock_setBaseRealMillis(Clock *s, u64 v)
{
    if (!s)
        return;

    (*s).baseRealMillis = v;
}

;;GETTER
static u64 Clock_lastTickRealNanosRaw(readonly Clock *s)
{
    if (!s)
        return 0ULL;

    return (*s).lastTickRealNanos;
}

;;SETTER
static fn Clock_setLastTickRealNanos(Clock *s, u64 v)
{
    if (!s)
        return;

    (*s).lastTickRealNanos = v;
}

;;GETTER
static u64 Clock_virtualTimeNanosRaw(readonly Clock *s)
{
    if (!s)
        return 0ULL;

    return (*s).virtualTimeNanos;
}

;;SETTER
static fn Clock_setVirtualTimeNanos(Clock *s, u64 v)
{
    if (!s)
        return;

    (*s).virtualTimeNanos = v;
}

;;GETTER
static bool Clock_pausedRaw(readonly Clock *s)
{
    if (!s)
        return false;

    return (*s).paused;
}

;;SETTER
static fn Clock_setPausedRaw(Clock *s, bool v)
{
    if (!s)
        return;

    (*s).paused = v;
}

;;GETTER
static d64 Clock_timeScaleRaw(readonly Clock *s)
{
    if (!s)
        return 0.0;

    return (*s).timeScale;
}

;;SETTER
static fn Clock_setTimeScaleRaw(Clock *s, d64 v)
{
    if (!s)
        return;

    (*s).timeScale = v;
}

static u64 clockWallMillis()
{
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    return (u64) ts.tv_sec * 1000ULL + (u64) ts.tv_nsec / 1000000ULL;
}

static u64 clockMonoNanos()
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC_RAW, &ts);
    return (u64) ts.tv_sec * 1000000000ULL + (u64) ts.tv_nsec;
}

static u64 clockWriteBegin(Clock *clock)
{
    au64 *seq = Clock_seqPtr(clock);
    u64 cur = atomic_load_explicit(seq, memory_order_relaxed);
    while ((cur & 1ULL) != 0ULL ||
           !atomic_compare_exchange_weak_explicit(
               seq, &cur, cur + 1ULL, memory_order_acquire, memory_order_relaxed)) {
        sched_yield();
        cur = atomic_load_explicit(seq, memory_order_relaxed);
    }
    atomic_thread_fence(memory_order_release);
    return cur + 1ULL;
}

static fn clockWriteEnd(Clock *clock, u64 oddSeq)
{
    atomic_store_explicit(Clock_seqPtr(clock), oddSeq + 1ULL, memory_order_release);
}

static u64 clockScaleDelta(u64 elapsedRealNanos, d64 scale)
{
    if (elapsedRealNanos == 0ULL || !isfinite(scale) || scale <= 0.0)
        return 0ULL;

    d64 scaled = (d64) elapsedRealNanos * scale;
    if (!isfinite(scaled) || scaled <= 0.0)
        return 0ULL;

    if (scaled >= (d64) UINT64_MAX)
        return UINT64_MAX;

    return (u64) scaled;
}

static u64 clockAccrueLocked(Clock *clock, u64 now)
{
    u64 lastReal = Clock_lastTickRealNanosRaw(clock);
    u64 elapsedReal = now > lastReal ? (now - lastReal) : 0ULL;
    Clock_setLastTickRealNanos(clock, now);

    if (Clock_pausedRaw(clock))
        return 0ULL;

    u64 delta = clockScaleDelta(elapsedReal, Clock_timeScaleRaw(clock));
    if (delta > 0ULL) {
        u64 cur = Clock_virtualTimeNanosRaw(clock);
        if (UINT64_MAX - cur < delta)
            Clock_setVirtualTimeNanos(clock, UINT64_MAX);
        else
            Clock_setVirtualTimeNanos(clock, cur + delta);
    }
    return delta;
}

static fn clockSnapshot(readonly Clock *clock,
                        u64 *outVirtualNanos,
                        u64 *outLastRealNanos,
                        d64 *outScale,
                        bool *outPaused,
                        u64 *outBaseMillis)
{
    readonly au64 *seq = Clock_seqConstPtr(clock);
    for (;;) {
        u64 s1 = atomic_load_explicit(seq, memory_order_acquire);
        if ((s1 & 1ULL) != 0ULL) {
            sched_yield();
            continue;
        }

        u64 vn = Clock_virtualTimeNanosRaw(clock);
        u64 lr = Clock_lastTickRealNanosRaw(clock);
        d64 sc = Clock_timeScaleRaw(clock);
        bool pa = Clock_pausedRaw(clock);
        u64 bm = Clock_baseRealMillisRaw(clock);

        atomic_thread_fence(memory_order_acquire);
        u64 s2 = atomic_load_explicit(seq, memory_order_acquire);
        if (s1 == s2) {
            if (outVirtualNanos)
                *outVirtualNanos = vn;

            if (outLastRealNanos)
                *outLastRealNanos = lr;

            if (outScale)
                *outScale = sc;

            if (outPaused)
                *outPaused = pa;

            if (outBaseMillis)
                *outBaseMillis = bm;

            return;
        }
    }
}

;;CONSTRUCTOR
Clock Clock_0()
{
    Clock c;
    memset(&c, 0, sizeof(Clock));
    atomic_init(Clock_seqPtr(&c), 0ULL);
    Clock_setTimeScaleRaw(&c, 1.0);
    Clock_setBaseRealMillis(&c, clockWallMillis());
    Clock_setLastTickRealNanos(&c, clockMonoNanos());
    Clock_setVirtualTimeNanos(&c, 0ULL);
    Clock_setPausedRaw(&c, false);
    return c;
}

fn Clock_tick(Clock *clock)
{
    if (!clock)
        return;

    (discard) Clock_stepNanos(clock);
}

u64 Clock_stepNanos(Clock *clock)
{
    if (!clock)
        return 0ULL;

    u64 now = clockMonoNanos();
    u64 odd = clockWriteBegin(clock);
    u64 delta = clockAccrueLocked(clock, now);
    clockWriteEnd(clock, odd);
    return delta;
}

d64 Clock_stepSeconds(Clock *clock)
{
    return (d64) Clock_stepNanos(clock) / 1000000000.0;
}

fn Clock_setTimeScale(Clock *clock, d64 scale)
{
    if (!clock || !isfinite(scale) || scale < 0.0)
        return;

    u64 now = clockMonoNanos();
    u64 odd = clockWriteBegin(clock);
    (discard) clockAccrueLocked(clock, now);
    Clock_setTimeScaleRaw(clock, scale);
    clockWriteEnd(clock, odd);
}

d64 Clock_timeScale(readonly Clock *clock)
{
    if (!clock)
        return 0.0;

    d64 scale = 0.0;
    clockSnapshot(clock, nullptr, nullptr, &scale, nullptr, nullptr);
    return scale;
}

fn Clock_setPaused(Clock *clock, bool paused)
{
    if (!clock)
        return;

    u64 now = clockMonoNanos();
    u64 odd = clockWriteBegin(clock);
    (discard) clockAccrueLocked(clock, now);
    Clock_setPausedRaw(clock, paused);
    clockWriteEnd(clock, odd);
}

bool Clock_isPaused(readonly Clock *clock)
{
    if (!clock)
        return false;

    bool paused = false;
    clockSnapshot(clock, nullptr, nullptr, nullptr, &paused, nullptr);
    return paused;
}

u64 Clock_virtualTimeMillis(readonly Clock *clock)
{
    if (!clock)
        return 0ULL;

    u64 vn = 0ULL;
    clockSnapshot(clock, &vn, nullptr, nullptr, nullptr, nullptr);
    return vn / 1000000ULL;
}

u64 Clock_virtualNanos(readonly Clock *clock)
{
    if (!clock)
        return 0ULL;

    u64 vn = 0ULL;
    u64 lr = 0ULL;
    d64 sc = 1.0;
    bool paused = false;
    clockSnapshot(clock, &vn, &lr, &sc, &paused, nullptr);
    if (paused)
        return vn;

    u64 now = clockMonoNanos();
    if (now <= lr)
        return vn;

    u64 delta = clockScaleDelta(now - lr, sc);
    if (UINT64_MAX - vn < delta)
        return UINT64_MAX;

    return vn + delta;
}

d64 Clock_virtualSeconds(readonly Clock *clock)
{
    return (d64) Clock_virtualNanos(clock) / 1000000000.0;
}

u64 Clock_baseRealMillis(readonly Clock *clock)
{
    if (!clock)
        return 0ULL;

    u64 bm = 0ULL;
    clockSnapshot(clock, nullptr, nullptr, nullptr, nullptr, &bm);
    return bm;
}

fn Clock_reset(Clock *clock)
{
    if (!clock)
        return;

    u64 wall = clockWallMillis();
    u64 mono = clockMonoNanos();
    u64 odd = clockWriteBegin(clock);
    Clock_setBaseRealMillis(clock, wall);
    Clock_setLastTickRealNanos(clock, mono);
    Clock_setVirtualTimeNanos(clock, 0ULL);
    clockWriteEnd(clock, odd);
}

#include "vex.h"
#include "time/nanotime.h"

#include <time.h>

;;DEFINITION
/**
 * ============================================================================
 * DEFINITION: NanoTime
 * ============================================================================
 * Monotonic hardware time, Unix wall-clock milliseconds, and process-wide
 * atomic application-start epoch for vexspoke. CLOCK_MONOTONIC_RAW backs all
 * delta and elapsed measurements so NTP slew never moves time backwards.
 * NanoTimer is a caller-owned synchronous tickable accumulator that can apply
 * a Clock's pause and timeScale state.
 * ============================================================================
 */

;;OVERVIEW
/**
 * ============================================================================
 * CLASS: NanoTime (time/nanotime.c)
 * ============================================================================
 * Monotonic and wall-clock time readers plus synchronous NanoTimer.
 *
 * --FIELDS-------------------------------
 * private  atomic u64 s_startNanos       process-wide monotonic start epoch
 * private  atomic u32 s_started          0 = uninitialized, 1 = initializing, 2 = ready
 *
 * --FUNCTIONS----------------------------
 * public   NanoTime_init()                captures engine epoch atomically
 * public   NanoTime_now()                 raw monotonic nanoseconds
 * public   NanoTime_unixMillis()          Unix wall-clock milliseconds
 * public   NanoTime_startNanos()          captured monotonic start epoch
 * public   NanoTime_elapsedNanos()        nanos since NanoTime_init
 * public   NanoTime_elapsedMillis()       millis since NanoTime_init
 * public   NanoTime_elapsedSeconds()      seconds since NanoTime_init
 * public   NanoTimer_reset(...)           anchors NanoTimer at now
 * public   NanoTimer_tick(...)            rolls unscaled delta
 * public   NanoTimer_tickWithClock(...)   rolls Clock-scaled delta
 *
 * --GETTERS------------------------------
 * public   NanoTimer_deltaTime(...)       last scaled delta seconds
 * public   NanoTimer_totalTime(...)       cumulative scaled seconds
 * public   NanoTimer_deltaNanos(...)      last raw monotonic delta nanos
 * public   NanoTimer_elapsedNanosOf(...)  raw monotonic nanos since reset
 * ============================================================================
 */

;;GETTER
static u64 NanoTimer_currentNanos(readonly NanoTimer *s)
{
    if (!s)
        return 0ULL;

    return (*s).currentNanos;
}

;;SETTER
static fn NanoTimer_setCurrentNanos(NanoTimer *s, u64 v)
{
    if (!s)
        return;

    (*s).currentNanos = v;
}

;;GETTER
static d64 NanoTimer_deltaTimeRaw(readonly NanoTimer *s)
{
    if (!s)
        return 0.0;

    return (*s).deltaTime;
}

;;SETTER
static fn NanoTimer_setDeltaTime(NanoTimer *s, d64 v)
{
    if (!s)
        return;

    (*s).deltaTime = v;
}

;;GETTER
static u64 NanoTimer_lastNanos(readonly NanoTimer *s)
{
    if (!s)
        return 0ULL;

    return (*s).lastNanos;
}

;;SETTER
static fn NanoTimer_setLastNanos(NanoTimer *s, u64 v)
{
    if (!s)
        return;

    (*s).lastNanos = v;
}

;;GETTER
static u64 NanoTimer_startNanos(readonly NanoTimer *s)
{
    if (!s)
        return 0ULL;

    return (*s).startNanos;
}

;;SETTER
static fn NanoTimer_setStartNanos(NanoTimer *s, u64 v)
{
    if (!s)
        return;

    (*s).startNanos = v;
}

;;GETTER
static d64 NanoTimer_totalTimeRaw(readonly NanoTimer *s)
{
    if (!s)
        return 0.0;

    return (*s).totalTime;
}

;;SETTER
static fn NanoTimer_setTotalTime(NanoTimer *s, d64 v)
{
    if (!s)
        return;

    (*s).totalTime = v;
}

static atomic u64 s_startNanos = 0ULL;
static atomic u32 s_started = 0u;

static u64 nanoTimeRead()
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC_RAW, &ts);
    return (u64) ts.tv_sec * 1000000000ULL + (u64) ts.tv_nsec;
}

fn NanoTime_init()
{
    u32 state = atomic_load_explicit(&s_started, memory_order_acquire);
    if (state == 2u)
        return;

    u32 expected = 0u;
    if (atomic_compare_exchange_strong_explicit(
            &s_started, &expected, 1u, memory_order_acq_rel, memory_order_acquire)) {
        atomic_store_explicit(&s_startNanos, nanoTimeRead(), memory_order_release);
        atomic_store_explicit(&s_started, 2u, memory_order_release);
        return;
    }

    while (atomic_load_explicit(&s_started, memory_order_acquire) != 2u) {
    }
}

u64 NanoTime_startNanos()
{
    if (atomic_load_explicit(&s_started, memory_order_acquire) != 2u)
        return 0ULL;

    return atomic_load_explicit(&s_startNanos, memory_order_acquire);
}

u64 NanoTime_now()
{
    return nanoTimeRead();
}

u64 NanoTime_unixMillis()
{
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    return (u64) ts.tv_sec * 1000ULL + (u64) ts.tv_nsec / 1000000ULL;
}

u64 NanoTime_elapsedNanos()
{
    if (atomic_load_explicit(&s_started, memory_order_acquire) != 2u)
        return 0ULL;

    u64 now = nanoTimeRead();
    u64 start = atomic_load_explicit(&s_startNanos, memory_order_acquire);
    if (now <= start)
        return 0ULL;

    return now - start;
}

u64 NanoTime_elapsedMillis()
{
    return NanoTime_elapsedNanos() / 1000000ULL;
}

d64 NanoTime_elapsedSeconds()
{
    return (d64) NanoTime_elapsedNanos() / 1000000000.0;
}

fn NanoTimer_reset(NanoTimer *timer)
{
    if (!timer)
        return;

    u64 now = nanoTimeRead();
    NanoTimer_setStartNanos(timer, now);
    NanoTimer_setLastNanos(timer, now);
    NanoTimer_setCurrentNanos(timer, now);
    NanoTimer_setDeltaTime(timer, 0.0);
    NanoTimer_setTotalTime(timer, 0.0);
}

fn NanoTimer_tickWithClock(NanoTimer *timer, readonly Clock *clock)
{
    if (!timer)
        return;

    u64 now = nanoTimeRead();
    u64 current = NanoTimer_currentNanos(timer);

    NanoTimer_setLastNanos(timer, current);
    NanoTimer_setCurrentNanos(timer, now);

    u64 rawDelta = now > current ? (now - current) : 0ULL;
    d64 realDeltaSec = (d64) rawDelta / 1000000000.0;

    d64 scale = 1.0;
    if (clock) {
        if (Clock_isPaused(clock))
            scale = 0.0;
        else
            scale = Clock_timeScale(clock);
    }

    d64 scaledDeltaSec = realDeltaSec * scale;
    NanoTimer_setDeltaTime(timer, scaledDeltaSec);
    NanoTimer_setTotalTime(timer, NanoTimer_totalTimeRaw(timer) + scaledDeltaSec);
}

fn NanoTimer_tick(NanoTimer *timer)
{
    NanoTimer_tickWithClock(timer, nullptr);
}

d64 NanoTimer_deltaTime(readonly NanoTimer *timer)
{
    return NanoTimer_deltaTimeRaw(timer);
}

d64 NanoTimer_totalTime(readonly NanoTimer *timer)
{
    return NanoTimer_totalTimeRaw(timer);
}

u64 NanoTimer_deltaNanos(readonly NanoTimer *timer)
{
    if (!timer)
        return 0ULL;

    u64 cur = NanoTimer_currentNanos(timer);
    u64 last = NanoTimer_lastNanos(timer);
    return cur > last ? (cur - last) : 0ULL;
}

u64 NanoTimer_elapsedNanosOf(readonly NanoTimer *timer)
{
    if (!timer)
        return 0ULL;

    u64 cur = NanoTimer_currentNanos(timer);
    u64 start = NanoTimer_startNanos(timer);
    return cur > start ? (cur - start) : 0ULL;
}

#ifndef TIME_NANOTIME_H
#define TIME_NANOTIME_H

#include "vex.h"
#include "clock.h"

/**
 * time/nanotime.h -- monotonic clock, Unix wall millis, app-start epoch, and
 * synchronous NanoTimer.
 *
 * One process-wide atomic engine epoch plus raw monotonic and wall-clock
 * readers. Everything that timestamps (input events, loops, telemetry) goes
 * through here so all readings across threads stay comparable.
 */

/** Capture the process-wide engine epoch atomically. Idempotent. */
fn NanoTime_init();

/** Raw monotonic nanoseconds (CLOCK_MONOTONIC_RAW, never goes backwards). */
u64 NanoTime_now();

/** Current Unix wall-clock milliseconds since 1970-01-01T00:00:00Z. */
u64 NanoTime_unixMillis();

/** Engine start epoch in monotonic nanoseconds (0 before NanoTime_init). */
u64 NanoTime_startNanos();

/** Monotonic nanoseconds elapsed since NanoTime_init (0 before init). */
u64 NanoTime_elapsedNanos();

/** Monotonic milliseconds elapsed since NanoTime_init (0 before init). */
u64 NanoTime_elapsedMillis();

/** Monotonic seconds elapsed since NanoTime_init (0.0 before init). */
d64 NanoTime_elapsedSeconds();

;;CLASSNAME("NanoTimer")
/**
 * Synchronous frame-timer accumulator.
 *
 * u64 startNanos   - monotonic nanosecond anchor at reset
 * u64 lastNanos    - previous tick's monotonic nanoseconds
 * u64 currentNanos - latest tick's monotonic nanoseconds
 * d64 deltaTime    - latest scaled delta in seconds
 * d64 totalTime    - cumulative scaled elapsed seconds
 */
typedef struct NanoTimer {
    u64 startNanos;
    u64 lastNanos;
    u64 currentNanos;
    d64 deltaTime;
    d64 totalTime;
} NanoTimer;

/** Anchors all fields at now with zero deltas. */
fn NanoTimer_reset(NanoTimer *timer);

/** Advances one step using raw monotonic time. */
fn NanoTimer_tick(NanoTimer *timer);

/** Advances one step scaled by clock (or unscaled if clock is nullptr). */
fn NanoTimer_tickWithClock(NanoTimer *timer, readonly Clock *clock);

d64 NanoTimer_deltaTime(readonly NanoTimer *timer);
d64 NanoTimer_totalTime(readonly NanoTimer *timer);
u64 NanoTimer_deltaNanos(readonly NanoTimer *timer);
u64 NanoTimer_elapsedNanosOf(readonly NanoTimer *timer);

#endif

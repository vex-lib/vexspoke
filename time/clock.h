#ifndef TIME_CLOCK_H
#define TIME_CLOCK_H

#include "vex.h"

/**
 * time/clock.h -- nanosecond virtual clock with lock-free cross-thread reads.
 *
 * Tracks simulation, media, animation, or window time separately from raw
 * hardware time: monotonic nanosecond deltas accrue into a virtual timeline
 * scaled by timeScale, and pause freezes accrual while still advancing the
 * real anchor so resuming never dumps a backlog.
 *
 * Reads use a seqlock so any thread (Thread 0, background renderers, media,
 * physics, animation) observes a consistent snapshot without mutex stalls.
 */

;;CLASSNAME("Clock")
/**
 * Value-type virtual timeline guarded by a seqlock.
 *
 * au64 seq                 - seqlock sequence (even = stable, odd = writer active)
 * d64 timeScale            - multiplier on elapsed real time (default 1.0, >= 0.0)
 * u64 baseRealMillis       - Unix wall-clock anchor at create/reset
 * u64 lastTickRealNanos    - previous tick's monotonic nanosecond reading
 * u64 virtualTimeNanos     - accumulated scaled virtual nanoseconds
 * bool paused              - freezes accrual when true
 */
typedef struct Clock {
    au64 seq;
    d64 timeScale;
    u64 baseRealMillis;
    u64 lastTickRealNanos;
    u64 virtualTimeNanos;
    bool paused;
} Clock;

/**
 * Constructs a virtual clock anchored at now with timeScale 1.0 and unpaused.
 * @return initialized Clock value
 */
Clock Clock_0();
#define Clock(...) CONSTRUCTOR_DISPATCH(Clock, __VA_ARGS__)

/**
 * Advances the virtual timeline by elapsed monotonic nanoseconds scaled by
 * timeScale unless paused.
 * @param clock target Clock
 */
fn Clock_tick(Clock *clock);

/**
 * Advances the virtual timeline and returns the scaled delta accrued in
 * nanoseconds.
 * @param clock target Clock
 * @return scaled delta in nanoseconds (0 when paused or null)
 */
u64 Clock_stepNanos(Clock *clock);

/**
 * Advances the virtual timeline and returns the scaled delta accrued in
 * seconds.
 * @param clock target Clock
 * @return scaled delta in seconds (0.0 when paused or null)
 */
d64 Clock_stepSeconds(Clock *clock);

/**
 * Sets the multiplier applied to elapsed real time. Non-finite or negative
 * values are rejected without mutating the clock.
 * @param clock target Clock
 * @param scale finite multiplier >= 0.0
 */
fn Clock_setTimeScale(Clock *clock, d64 scale);

/**
 * Returns the configured timeScale multiplier.
 * @param clock target Clock
 * @return current timeScale (0.0 on null)
 */
d64 Clock_timeScale(readonly Clock *clock);

/**
 * Enables or disables virtual-time accrual while keeping the real anchor
 * advancing so resuming never produces a jump.
 * @param clock  target Clock
 * @param paused true to freeze accrual
 */
fn Clock_setPaused(Clock *clock, bool paused);

/**
 * Reports whether virtual-time accrual is paused.
 * @param clock target Clock
 * @return true if paused
 */
bool Clock_isPaused(readonly Clock *clock);

/**
 * Returns ticked virtual milliseconds accrued since create/reset.
 * @param clock target Clock
 * @return accumulated virtual milliseconds
 */
u64 Clock_virtualTimeMillis(readonly Clock *clock);

/**
 * Lock-free continuous virtual time in nanoseconds on any thread.
 * @param clock target Clock
 * @return continuous virtual nanoseconds
 */
u64 Clock_virtualNanos(readonly Clock *clock);

/**
 * Lock-free continuous virtual time in seconds on any thread.
 * @param clock target Clock
 * @return continuous virtual seconds
 */
d64 Clock_virtualSeconds(readonly Clock *clock);

/**
 * Returns the Unix wall-clock millisecond anchor captured at create/reset.
 * @param clock target Clock
 * @return Unix wall milliseconds at anchor
 */
u64 Clock_baseRealMillis(readonly Clock *clock);

/**
 * Zeroes the virtual timeline and re-anchors both monotonic and wall clocks.
 * @param clock target Clock
 */
fn Clock_reset(Clock *clock);

#endif

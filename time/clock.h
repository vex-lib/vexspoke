#ifndef TIME_CLOCK_H
#define TIME_CLOCK_H

#include "vex.h"

/**
 * time/clock.h, the virtual clock (Legacy: time/Clock.java).
 *
 * Tracks game/simulation time separately from real time: real deltas are
 * accumulated into a virtual timeline through a dynamic timeScale, and can
 * be frozen entirely by pausing. The Loop keeps running while the world's
 * clock stands still.
 *
 * Divergence from legacy, flagged for audit: the real side reads the
 * MONOTONIC clock instead of wall-clock millis, so NTP adjustments can never
 * make virtual time jump backwards mid-session.
 */

/**
 * d64 timeScale          - default 1.0
 * u64 baseRealMillis     - wall anchor at create/reset (informational)
 * u64 lastTickRealMillis - previous tick's real reading
 * u64 virtualTimeMillis  - accumulated scaled time
 * bool paused            - frozen when true
 */
typedef struct Clock {
    d64 timeScale;
    u64 baseRealMillis;
    u64 lastTickRealMillis;
    u64 virtualTimeMillis;
    bool paused;
} Clock;

/** New clock: scale 1.0, unpaused, virtual time zeroed at now. */
Clock Clock_0();
#define Clock(...) CONSTRUCTOR_DISPATCH(Clock, __VA_ARGS__)

/**
 * Advance: reads real elapsed since last tick and adds it scaled to the
 * virtual timeline. While paused, the real reading still advances (so no
 * giant jump lands on resume) but nothing accrues.
 */
fn Clock_tick(Clock *clock);

fn Clock_setTimeScale(Clock *clock, d64 scale);
d64 Clock_timeScale(const Clock *clock);

fn Clock_setPaused(Clock *clock, bool paused);
bool Clock_isPaused(const Clock *clock);

/** Virtual milliseconds accrued since create/reset. */
u64 Clock_virtualTimeMillis(const Clock *clock);

/** Zero the virtual timeline and re-anchor the real side at now. */
fn Clock_reset(Clock *clock);

#endif

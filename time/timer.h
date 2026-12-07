#ifndef TIME_TIMER_H
#define TIME_TIMER_H

#include "vex.h"
#include "clock.h"

/**
 * time/timer.h -- threaded tick timer owning a virtual Clock.
 *
 * Timer = worker thread + owned Clock + target tick rate (Hz). Each tick
 * advances the owned Clock in nanoseconds and delivers the scaled delta
 * (dtSeconds) and monotonic tick index to the registered callback. Returning
 * false from the callback parks the thread at 0% CPU until Timer_wake is
 * called. Teardown enforces a bounded wait.
 */

;;CLASSNAME("Timer")
CLASS(Timer);

static inline Timer Timer_zero()
{
    Timer out;
    out.id = 0;
    out.pointer = nullptr;
    return out;
}

/**
 * Per-tick callback invoked on the Timer's worker thread.
 * @param timer     owning Timer
 * @param dtSeconds scaled delta time in seconds from the owned Clock
 * @param tickIndex 1-based monotonic tick counter
 * @param userdata  caller context
 * @return true to keep ticking at rateHz, false to park until Timer_wake
 */
typedef bool (*TimerTickFn)(Timer timer, d64 dtSeconds, u64 tickIndex, any userdata);

/**
 * Allocates a stopped Timer at default 60.0 Hz with no callback yet.
 * @return owned Timer or nullptr on allocation failure
 */
Timer Timer_0();

/**
 * Allocates a stopped Timer at rateHz with no callback yet.
 * @param rateHz target ticks per second (finite, > 0.0; defaults to 60.0)
 * @return owned Timer or nullptr on allocation failure
 */
Timer Timer_1(d64 rateHz);

/**
 * Allocates a stopped Timer configured with rateHz and tick callback.
 * @param rateHz   target ticks per second (finite, > 0.0; defaults to 60.0)
 * @param onTick   per-tick callback
 * @param userdata caller context forwarded to onTick
 * @return owned Timer or nullptr on allocation failure
 */
Timer Timer_3(d64 rateHz, TimerTickFn onTick, any userdata);

#define Timer(...) CONSTRUCTOR_DISPATCH(Timer, __VA_ARGS__)

/**
 * Stops the worker thread (bounded wait) and frees the Timer from Vexspoke_arena.
 * @param timer target Timer (nullptr is a no-op)
 */
fn Timer_releaseBackingRaw(Timer timer);
#define Timer_destroy(obj) ({ \
    Timer_releaseBackingRaw(obj); \
    Object_free(obj); \
})

/**
 * Starts the background tick thread if not already running.
 * @param timer target Timer
 * @return true if running after the call
 */
bool Timer_start(Timer timer);

/**
 * Signals the background tick thread to stop and waits up to the bounded
 * teardown timeout before joining or detaching.
 * @param timer target Timer
 */
fn Timer_stop(Timer timer);

/**
 * Wakes a parked Timer thread so it resumes ticking immediately.
 * @param timer target Timer
 */
fn Timer_wake(Timer timer);

/**
 * Updates the tick callback and caller context.
 * @param timer    target Timer
 * @param onTick   callback invoked each tick (nullptr parks)
 * @param userdata caller context
 */
fn Timer_setCallback(Timer timer, TimerTickFn onTick, any userdata);

/**
 * Updates the target tick rate in Hz (clamped to [0.1, 1000.0]).
 * @param timer  target Timer
 * @param rateHz finite positive rate in Hz
 */
fn Timer_setRateHz(Timer timer, d64 rateHz);

/**
 * Enables or disables uncapped back-to-back ticking (zero inter-tick sleep
 * while active; still parks at 0% CPU when paused or when callback returns false).
 * @param timer    target Timer
 * @param uncapped true for uncapped execution, false to restore rateHz pacing
 */
fn Timer_setUncapped(Timer timer, bool uncapped);

/** Reports whether the Timer is running in uncapped mode. */
bool Timer_isUncapped(Timer timer);

/**
 * Pauses or resumes the Timer's owned Clock and parks/wakes the worker thread.
 * @param timer  target Timer
 * @param paused true to pause
 */
fn Timer_setPaused(Timer timer, bool paused);

/**
 * Sets the timeScale multiplier on the Timer's owned Clock.
 * @param timer target Timer
 * @param scale finite multiplier >= 0.0
 */
fn Timer_setTimeScale(Timer timer, d64 scale);

/**
 * Resets the Timer's owned Clock and zeroes the tick counter.
 * @param timer target Timer
 */
fn Timer_reset(Timer timer);

/**
 * Returns a borrowed pointer to the Timer's owned virtual Clock.
 * @param timer target Timer
 * @return borrowed Clock pointer or nullptr
 */
Clock *Timer_clock(Timer timer);

/**
 * Returns a read-only borrowed pointer to the Timer's owned virtual Clock.
 * @param timer target Timer
 * @return readonly Clock pointer or nullptr
 */
readonly Clock *Timer_clockConst(Timer timer);

/** Reports whether the Timer's background thread is running. */
bool Timer_isRunning(Timer timer);

/** Reports whether the Timer's owned Clock is paused. */
bool Timer_isPaused(Timer timer);

/** Returns the configured tick rate in Hz. */
d64 Timer_rateHz(Timer timer);

/** Returns the owned Clock's timeScale multiplier. */
d64 Timer_timeScale(Timer timer);

/** Returns the total number of ticks executed since create/reset. */
u64 Timer_tickCount(Timer timer);

/** Returns the scaled delta seconds from the most recent tick. */
d64 Timer_lastDeltaSeconds(Timer timer);

#endif

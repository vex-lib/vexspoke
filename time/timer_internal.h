#ifndef TIME_TIMER_INTERNAL_H
#define TIME_TIMER_INTERNAL_H

#include "vex.h"
#include "time/timer.h"

#include <pthread.h>

#define TIMER_DEFAULT_RATE_HZ   60.0
#define TIMER_MIN_RATE_HZ       0.1
#define TIMER_MAX_RATE_HZ       1000.0
#define TIMER_TEARDOWN_MS       250ULL

/**
 * Private state for Timer.
 *
 * Clock clock              - owned virtual timeline
 * TimerTickFn onTick       - per-tick callback
 * any userdata             - borrowed caller context
 * d64 rateHz               - target tick frequency in Hz
 * u64 periodNanos          - target interval in nanoseconds
 * au64 tickCount           - completed tick count
 * d64 lastDeltaSeconds     - scaled delta seconds from last tick
 * atomic_bool running      - true while worker thread is live
 * atomic_bool stopFlag     - signals worker thread to exit
 * atomic_bool wakePending  - coalesced wakeup latch
 * atomic_bool active       - false when callback asked to park
 * atomic_bool exited       - set by worker right before return
 * bool syncReady           - true while mutex and condvar are initialized
 * pthread_mutex_t lock     - guards callback, rate, and condvar waits
 * pthread_cond_t cond      - parks/wakes worker thread
 * thread worker            - native worker thread handle
 */
struct TimerData {
    Clock clock;
    TimerTickFn onTick;
    any userdata;
    d64 rateHz;
    u64 periodNanos;
    au64 tickCount;
    d64 lastDeltaSeconds;
    atomic_bool running;
    atomic_bool stopFlag;
    atomic_bool wakePending;
    atomic_bool active;
    atomic_bool exited;
    bool syncReady;
    pthread_mutex_t lock;
    pthread_cond_t cond;
    thread worker;
};

#endif

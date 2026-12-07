#include "vex.h"
#include "time/timer_internal.h"
#include "time/nanotime.h"
#include "nio/vexspoke_memory.h"
#include "oop/vexspoke_type.h"

#include <math.h>
#include <string.h>
#include <time.h>

;;DEFINITION
/**
 * ============================================================================
 * DEFINITION: Timer
 * ============================================================================
 * Threaded tick timer for vexspoke (thread + owned Clock + fixed/refresh-rate
 * cadence). Any autonomous subsystem (datamosh, meld, ramon) can own a Timer
 * instead of hand-rolling pthread loops and manual delta-time math. Ticks
 * advance the owned nanosecond Clock and deliver scaled dtSeconds to the
 * callback. When paused or when the callback returns false, the worker thread
 * parks at 0% CPU until Timer_wake. Teardown enforces a bounded 250 ms wait.
 * ============================================================================
 */

;;OVERVIEW
/**
 * ============================================================================
 * CLASS: Timer (time/timer.c)
 * ============================================================================
 * Threaded tick driver owning a nanosecond virtual Clock.
 *
 * --CONSTANTS----------------------------
 * private  TIMER_DEFAULT_RATE_HZ          60.0 Hz default cadence
 * private  TIMER_MIN_RATE_HZ              0.1 Hz lower clamp
 * private  TIMER_MAX_RATE_HZ              1000.0 Hz upper clamp
 * private  TIMER_TEARDOWN_MS              250 ms bounded worker teardown wait
 *
 * --FIELDS-------------------------------
 * private  Clock           clock          owns Clock, 1:1
 * private  TimerTickFn     onTick         per-tick callback
 * private  any             userdata       borrows caller context, 0:1
 * private  d64             rateHz         target frequency in Hz
 * private  u64             periodNanos    derived tick period in nanos
 * private  au64            tickCount      monotonic tick counter
 * private  d64             lastDeltaSeconds last scaled delta seconds
 * private  atomic_bool     running/stopFlag/wakePending/active/exited
 * private  pthread_mutex_t lock           guards condvar and config
 * private  pthread_cond_t  cond           parks/wakes worker thread
 * private  thread          worker         platform thread handle
 *
 * --CONSTRUCTORS-------------------------
 * public   Timer_0()                      default 60 Hz timer
 * public   Timer_1(rateHz)                custom rate timer
 * public   Timer_3(rateHz, onTick, ud)    configured timer
 *
 * --FUNCTIONS----------------------------
 * public   Timer_destroy(...)             stops worker and frees Timer
 * public   Timer_start(...)               spawns worker thread
 * public   Timer_stop(...)                bounded stop and join/detach
 * public   Timer_wake(...)                wakes parked worker
 * public   Timer_reset(...)               resets owned Clock and tick count
 * private  timerWorkerMain(...)           paced tick loop
 *
 * --GETTERS------------------------------
 * public   Timer_clock(...)               borrowed Clock pointer
 * public   Timer_clockConst(...)          readonly borrowed Clock pointer
 * public   Timer_isRunning(...)           true while worker is live
 * public   Timer_isPaused(...)            forwards to owned Clock
 * public   Timer_rateHz(...)              configured Hz
 * public   Timer_timeScale(...)           forwards to owned Clock
 * public   Timer_tickCount(...)           completed tick count
 * public   Timer_lastDeltaSeconds(...)    most recent scaled delta
 *
 * --SETTERS------------------------------
 * public   Timer_setCallback(...)         updates callback and userdata
 * public   Timer_setRateHz(...)           updates Hz and period
 * public   Timer_setPaused(...)           pauses/resumes Clock and worker
 * public   Timer_setTimeScale(...)        updates owned Clock timeScale
 * ============================================================================
 */

;;GETTER
static Clock *Timer_clockMut(Timer t)
{
    TimerData *x = t.pointer;
    if (!x || x == FREED)
        return nullptr;

    return &(*x).clock;
}

;;GETTER
static readonly Clock *Timer_clockConstRaw(Timer t)
{
    TimerData *x = t.pointer;
    if (!x || x == FREED)
        return nullptr;

    return &(*x).clock;
}

;;SETTER
static fn Timer_setClockRaw(Timer t, Clock c)
{
    TimerData *x = t.pointer;
    if (!x || x == FREED)
        return;

    (*x).clock = c;
}

;;GETTER
static TimerTickFn Timer_onTickRaw(Timer t)
{
    TimerData *x = t.pointer;
    if (!x || x == FREED)
        return nullptr;

    return (*x).onTick;
}

;;GETTER
static any Timer_userdataRaw(Timer t)
{
    TimerData *x = t.pointer;
    if (!x || x == FREED)
        return nullptr;

    return (*x).userdata;
}

;;SETTER
static fn Timer_setCallbackRaw(Timer t, TimerTickFn cb, any ud)
{
    TimerData *x = t.pointer;
    if (!x || x == FREED)
        return;

    (*x).onTick = cb;
    (*x).userdata = ud;
}

;;GETTER
static d64 Timer_rateHzRaw(Timer t)
{
    TimerData *x = t.pointer;
    if (!x || x == FREED)
        return 0.0;

    return (*x).rateHz;
}

;;GETTER
static u64 Timer_periodNanosRaw(Timer t)
{
    TimerData *x = t.pointer;
    if (!x || x == FREED)
        return 16666667ULL;

    return (*x).periodNanos;
}

;;SETTER
static fn Timer_setRateRaw(Timer t, d64 hz, u64 periodNs)
{
    TimerData *x = t.pointer;
    if (!x || x == FREED)
        return;

    (*x).rateHz = hz;
    (*x).periodNanos = periodNs;
}

;;GETTER
static au64 *Timer_tickCountPtr(Timer t)
{
    TimerData *x = t.pointer;
    if (!x || x == FREED)
        return nullptr;

    return &(*x).tickCount;
}

;;GETTER
static readonly au64 *Timer_tickCountConstPtr(Timer t)
{
    TimerData *x = t.pointer;
    if (!x || x == FREED)
        return nullptr;

    return &(*x).tickCount;
}

;;GETTER
static d64 Timer_lastDeltaRaw(Timer t)
{
    TimerData *x = t.pointer;
    if (!x || x == FREED)
        return 0.0;

    return (*x).lastDeltaSeconds;
}

;;SETTER
static fn Timer_setLastDeltaRaw(Timer t, d64 dt)
{
    TimerData *x = t.pointer;
    if (!x || x == FREED)
        return;

    (*x).lastDeltaSeconds = dt;
}

;;GETTER
static atomic_bool *Timer_runningPtr(Timer t)
{
    TimerData *x = t.pointer;
    if (!x || x == FREED)
        return nullptr;

    return &(*x).running;
}

;;GETTER
static readonly atomic_bool *Timer_runningConstPtr(Timer t)
{
    TimerData *x = t.pointer;
    if (!x || x == FREED)
        return nullptr;

    return &(*x).running;
}

;;GETTER
static atomic_bool *Timer_stopFlagPtr(Timer t)
{
    TimerData *x = t.pointer;
    if (!x || x == FREED)
        return nullptr;

    return &(*x).stopFlag;
}

;;GETTER
static atomic_bool *Timer_wakePendingPtr(Timer t)
{
    TimerData *x = t.pointer;
    if (!x || x == FREED)
        return nullptr;

    return &(*x).wakePending;
}

;;GETTER
static atomic_bool *Timer_activePtr(Timer t)
{
    TimerData *x = t.pointer;
    if (!x || x == FREED)
        return nullptr;

    return &(*x).active;
}

;;GETTER
static atomic_bool *Timer_exitedPtr(Timer t)
{
    TimerData *x = t.pointer;
    if (!x || x == FREED)
        return nullptr;

    return &(*x).exited;
}

;;GETTER
static bool Timer_syncReadyRaw(Timer t)
{
    TimerData *x = t.pointer;
    if (!x || x == FREED)
        return false;

    return (*x).syncReady;
}

;;SETTER
static fn Timer_setSyncReadyRaw(Timer t, bool v)
{
    TimerData *x = t.pointer;
    if (!x || x == FREED)
        return;

    (*x).syncReady = v;
}

;;GETTER
static pthread_mutex_t *Timer_lockPtr(Timer t)
{
    TimerData *x = t.pointer;
    if (!x || x == FREED)
        return nullptr;

    return &(*x).lock;
}

;;GETTER
static pthread_cond_t *Timer_condPtr(Timer t)
{
    TimerData *x = t.pointer;
    if (!x || x == FREED)
        return nullptr;

    return &(*x).cond;
}

;;GETTER
static thread *Timer_workerPtr(Timer t)
{
    TimerData *x = t.pointer;
    if (!x || x == FREED)
        return nullptr;

    return &(*x).worker;
}

static d64 timerClampRate(d64 rateHz)
{
    if (!isfinite(rateHz) || rateHz <= 0.0)
        return TIMER_DEFAULT_RATE_HZ;

    if (rateHz < TIMER_MIN_RATE_HZ)
        return TIMER_MIN_RATE_HZ;

    if (rateHz > TIMER_MAX_RATE_HZ)
        return TIMER_MAX_RATE_HZ;

    return rateHz;
}

static u64 timerPeriodForRate(d64 rateHz)
{
    d64 clamped = timerClampRate(rateHz);
    u64 ns = (u64) (1000000000.0 / clamped);
    if (ns < 100000ULL)
        ns = 100000ULL;

    return ns;
}

static fn timerMakeDeadline(struct timespec *outTs, u64 deltaNs)
{
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    u64 totalNs = (u64) ts.tv_nsec + deltaNs;
    ts.tv_sec += (typeof(ts.tv_sec)) (totalNs / 1000000000ULL);
    ts.tv_nsec = (typeof(ts.tv_nsec)) (totalNs % 1000000000ULL);
    *outTs = ts;
}

static any timerWorkerMain(any userdata)
{
    TimerData *x = (TimerData*) userdata;
    if (!x || x == FREED)
        return nullptr;

    Timer t;
    t.id = 0u;
    t.pointer = x;

    pthread_mutex_t *lock = Timer_lockPtr(t);
    pthread_cond_t *cond = Timer_condPtr(t);
    u64 lastTickMono = NanoTime_now();

    while (!atomic_load_explicit(Timer_stopFlagPtr(t), memory_order_acquire)) {
        pthread_mutex_lock(lock);
        while (!atomic_load_explicit(Timer_stopFlagPtr(t), memory_order_acquire)) {
            bool paused = Clock_isPaused(Timer_clockConstRaw(t));
            bool active = atomic_load_explicit(Timer_activePtr(t), memory_order_acquire);
            bool woke = atomic_exchange_explicit(Timer_wakePendingPtr(t), false, memory_order_acq_rel);
            TimerTickFn cb = Timer_onTickRaw(t);

            if (paused || !cb) {
                pthread_cond_wait(cond, lock);
                lastTickMono = NanoTime_now();
                continue;
            }

            if (!active && !woke) {
                pthread_cond_wait(cond, lock);
                lastTickMono = NanoTime_now();
                continue;
            }

            u64 periodNs = Timer_periodNanosRaw(t);
            if (periodNs == 0ULL)
                break;

            u64 now = NanoTime_now();
            u64 elapsed = now > lastTickMono ? (now - lastTickMono) : 0ULL;
            if (woke || elapsed >= periodNs)
                break;

            struct timespec ts;
            timerMakeDeadline(&ts, periodNs - elapsed);
            pthread_cond_timedwait(cond, lock, &ts);
            break;
        }

        if (atomic_load_explicit(Timer_stopFlagPtr(t), memory_order_acquire)) {
            pthread_mutex_unlock(lock);
            break;
        }

        TimerTickFn cb = Timer_onTickRaw(t);
        any ud = Timer_userdataRaw(t);
        pthread_mutex_unlock(lock);

        if (!cb || Clock_isPaused(Timer_clockConstRaw(t)))
            continue;

        lastTickMono = NanoTime_now();
        d64 dt = Clock_stepSeconds(Timer_clockMut(t));
        u64 idx = atomic_fetch_add_explicit(Timer_tickCountPtr(t), 1ULL, memory_order_acq_rel) + 1ULL;

        pthread_mutex_lock(lock);
        Timer_setLastDeltaRaw(t, dt);
        pthread_mutex_unlock(lock);

        bool keepGoing = cb(t, dt, idx, ud);
        atomic_store_explicit(Timer_activePtr(t), keepGoing, memory_order_release);
    }

    pthread_mutex_lock(lock);
    atomic_store_explicit(Timer_exitedPtr(t), true, memory_order_release);
    pthread_cond_broadcast(cond);
    pthread_mutex_unlock(lock);
    return nullptr;
}

;;CONSTRUCTOR
Timer Timer_3(d64 rateHz, TimerTickFn onTick, any userdata)
{
    TimerData *dataPtr = (TimerData*) Memory_alloc(0u, Vexspoke_arena(), sizeof(TimerData));
    if (!dataPtr)
        return Timer_zero();

    memset(dataPtr, 0, sizeof(TimerData));
    Timer t;
    t.id = 0u;
    t.pointer = dataPtr;

    Timer_setClockRaw(t, Clock());
    Timer_setCallbackRaw(t, onTick, userdata);
    d64 clamped = timerClampRate(rateHz);
    Timer_setRateRaw(t, clamped, timerPeriodForRate(clamped));
    atomic_init(Timer_tickCountPtr(t), 0ULL);
    Timer_setLastDeltaRaw(t, 0.0);
    atomic_init(Timer_runningPtr(t), false);
    atomic_init(Timer_stopFlagPtr(t), false);
    atomic_init(Timer_wakePendingPtr(t), false);
    atomic_init(Timer_activePtr(t), true);
    atomic_init(Timer_exitedPtr(t), false);

    pthread_mutex_init(Timer_lockPtr(t), nullptr);
    pthread_cond_init(Timer_condPtr(t), nullptr);
    Timer_setSyncReadyRaw(t, true);
    return t;
}

;;CONSTRUCTOR
Timer Timer_0()
{
    return Timer_3(TIMER_DEFAULT_RATE_HZ, nullptr, nullptr);
}

;;CONSTRUCTOR
Timer Timer_1(d64 rateHz)
{
    return Timer_3(rateHz, nullptr, nullptr);
}

;;DECONSTRUCT
fn Timer_releaseBackingRaw(Timer timer)
{
    TimerData *x = timer.pointer;
    if (!x || x == FREED)
        return;

    Timer_stop(timer);
    if (Timer_syncReadyRaw(timer)) {
        pthread_cond_destroy(Timer_condPtr(timer));
        pthread_mutex_destroy(Timer_lockPtr(timer));
        Timer_setSyncReadyRaw(timer, false);
    }
}

bool Timer_start(Timer timer)
{
    if (!timer.pointer || timer.pointer == FREED || !Timer_syncReadyRaw(timer))
        return false;

    bool expected = false;
    if (!atomic_compare_exchange_strong_explicit(
            Timer_runningPtr(timer), &expected, true, memory_order_acq_rel, memory_order_acquire))
        return true;

    atomic_store_explicit(Timer_stopFlagPtr(timer), false, memory_order_release);
    atomic_store_explicit(Timer_exitedPtr(timer), false, memory_order_release);
    atomic_store_explicit(Timer_activePtr(timer), true, memory_order_release);
    atomic_store_explicit(Timer_wakePendingPtr(timer), true, memory_order_release);
    Clock_tick(Timer_clockMut(timer));

    if (pthread_create(Timer_workerPtr(timer), nullptr, timerWorkerMain, timer.pointer) != 0) {
        atomic_store_explicit(Timer_runningPtr(timer), false, memory_order_release);
        return false;
    }
    return true;
}

fn Timer_stop(Timer timer)
{
    if (!timer.pointer || timer.pointer == FREED || !Timer_syncReadyRaw(timer))
        return;

    if (!atomic_load_explicit(Timer_runningConstPtr(timer), memory_order_acquire))
        return;

    pthread_mutex_t *lock = Timer_lockPtr(timer);
    pthread_cond_t *cond = Timer_condPtr(timer);
    pthread_mutex_lock(lock);
    atomic_store_explicit(Timer_stopFlagPtr(timer), true, memory_order_release);
    atomic_store_explicit(Timer_wakePendingPtr(timer), true, memory_order_release);
    pthread_cond_broadcast(cond);

    struct timespec deadline;
    timerMakeDeadline(&deadline, TIMER_TEARDOWN_MS * 1000000ULL);
    while (!atomic_load_explicit(Timer_exitedPtr(timer), memory_order_acquire)) {
        if (pthread_cond_timedwait(cond, lock, &deadline) != 0)
            break;
    }
    bool exited = atomic_load_explicit(Timer_exitedPtr(timer), memory_order_acquire);
    pthread_mutex_unlock(lock);

    if (exited)
        pthread_join(*Timer_workerPtr(timer), nullptr);
    else
        pthread_detach(*Timer_workerPtr(timer));

    atomic_store_explicit(Timer_runningPtr(timer), false, memory_order_release);
}

fn Timer_wake(Timer timer)
{
    if (!timer.pointer || timer.pointer == FREED || !Timer_syncReadyRaw(timer))
        return;

    pthread_mutex_t *lock = Timer_lockPtr(timer);
    pthread_mutex_lock(lock);
    atomic_store_explicit(Timer_activePtr(timer), true, memory_order_release);
    atomic_store_explicit(Timer_wakePendingPtr(timer), true, memory_order_release);
    pthread_cond_signal(Timer_condPtr(timer));
    pthread_mutex_unlock(lock);
}

fn Timer_setCallback(Timer timer, TimerTickFn onTick, any userdata)
{
    if (!timer.pointer || timer.pointer == FREED || !Timer_syncReadyRaw(timer))
        return;

    pthread_mutex_t *lock = Timer_lockPtr(timer);
    pthread_mutex_lock(lock);
    Timer_setCallbackRaw(timer, onTick, userdata);
    if (onTick) {
        atomic_store_explicit(Timer_activePtr(timer), true, memory_order_release);
        atomic_store_explicit(Timer_wakePendingPtr(timer), true, memory_order_release);
    }
    pthread_cond_signal(Timer_condPtr(timer));
    pthread_mutex_unlock(lock);
}

fn Timer_setRateHz(Timer timer, d64 rateHz)
{
    if (!timer.pointer || timer.pointer == FREED || !Timer_syncReadyRaw(timer))
        return;

    d64 clamped = timerClampRate(rateHz);
    u64 periodNs = timerPeriodForRate(clamped);
    pthread_mutex_t *lock = Timer_lockPtr(timer);
    pthread_mutex_lock(lock);
    Timer_setRateRaw(timer, clamped, periodNs);
    pthread_cond_signal(Timer_condPtr(timer));
    pthread_mutex_unlock(lock);
}

fn Timer_setUncapped(Timer timer, bool uncapped)
{
    if (!timer.pointer || timer.pointer == FREED || !Timer_syncReadyRaw(timer))
        return;

    pthread_mutex_t *lock = Timer_lockPtr(timer);
    pthread_mutex_lock(lock);
    d64 hz = Timer_rateHzRaw(timer);
    u64 periodNs = uncapped ? 0ULL : timerPeriodForRate(hz);
    Timer_setRateRaw(timer, hz, periodNs);
    pthread_cond_signal(Timer_condPtr(timer));
    pthread_mutex_unlock(lock);
}

bool Timer_isUncapped(Timer timer)
{
    if (!timer.pointer || timer.pointer == FREED)
        return false;

    return Timer_periodNanosRaw(timer) == 0ULL;
}

fn Timer_setPaused(Timer timer, bool paused)
{
    if (!timer.pointer || timer.pointer == FREED || !Timer_syncReadyRaw(timer))
        return;

    Clock_setPaused(Timer_clockMut(timer), paused);
    if (!paused)
        Timer_wake(timer);
}

fn Timer_setTimeScale(Timer timer, d64 scale)
{
    if (!timer.pointer || timer.pointer == FREED)
        return;

    Clock_setTimeScale(Timer_clockMut(timer), scale);
}

fn Timer_reset(Timer timer)
{
    if (!timer.pointer || timer.pointer == FREED || !Timer_syncReadyRaw(timer))
        return;

    pthread_mutex_t *lock = Timer_lockPtr(timer);
    pthread_mutex_lock(lock);
    Clock_reset(Timer_clockMut(timer));
    atomic_store_explicit(Timer_tickCountPtr(timer), 0ULL, memory_order_release);
    Timer_setLastDeltaRaw(timer, 0.0);
    pthread_mutex_unlock(lock);
}

Clock *Timer_clock(Timer timer)
{
    return Timer_clockMut(timer);
}

readonly Clock *Timer_clockConst(Timer timer)
{
    return Timer_clockConstRaw(timer);
}

bool Timer_isRunning(Timer timer)
{
    if (!timer.pointer || timer.pointer == FREED)
        return false;

    return atomic_load_explicit(Timer_runningConstPtr(timer), memory_order_acquire);
}

bool Timer_isPaused(Timer timer)
{
    if (!timer.pointer || timer.pointer == FREED)
        return false;

    return Clock_isPaused(Timer_clockConstRaw(timer));
}

d64 Timer_rateHz(Timer timer)
{
    if (!timer.pointer || timer.pointer == FREED)
        return 0.0;

    return Timer_rateHzRaw(timer);
}

d64 Timer_timeScale(Timer timer)
{
    if (!timer.pointer || timer.pointer == FREED)
        return 0.0;

    return Clock_timeScale(Timer_clockConstRaw(timer));
}

u64 Timer_tickCount(Timer timer)
{
    if (!timer.pointer || timer.pointer == FREED)
        return 0ULL;

    return atomic_load_explicit(Timer_tickCountConstPtr(timer), memory_order_acquire);
}

d64 Timer_lastDeltaSeconds(Timer timer)
{
    if (!timer.pointer || timer.pointer == FREED)
        return 0.0;

    return Timer_lastDeltaRaw(timer);
}

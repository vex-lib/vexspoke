#include "vex.h"
#include "test/edge_exhaust.h"
#include "test/edge_matrix_vectors.h"
#include "nio/vexspoke_memory.h"
#include "re/nio/mem.h"
#include "re/primitive/vex-string.h"
#include "re/struct/ring.h"
#include "input/focus.h"
#include "input/key.h"
#include "input/mouse.h"
#include "input/touch.h"
#include "time/nanotime.h"
#include "deferred/dispatch.h"

#include <math.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>

#if !defined(VEX_PLATFORM_WINDOWS_X86_64) && !defined(VEX_PLATFORM_WINDOWS_ARM64)
#include <signal.h>
#include <sys/wait.h>
#include <unistd.h>
#endif

;;DEFINITION
/**
 * ============================================================================
 * DEFINITION: VexspokeEdgeExhaust
 * ============================================================================
 * 4-tier (2 + e)^k combinatorial exhaustion, poison-value, seeded chaos, and
 * CVE memory-fault verification harness for vex/vexspoke (RingBuffer, Key,
 * Mouse, Touch, NanoTime, Dispatch/vthread concurrency, and Vexspoke_arena).
 * ============================================================================
 */

;;OVERVIEW
/**
 * ============================================================================
 * MODULE: VexspokeEdgeExhaust (vex/vexspoke/test/edge_exhaust.c)
 * ============================================================================
 * --FUNCTIONS----------------------------
 * public   VexspokeEdgeExhaust_runAll(...) executes all 4 exhaustion tiers
 * private  vsEdgeRandU32(...)              deterministic xorshift64 PRNG
 * private  vsEdgeDispatchJob(...)          dispatch worker probe callback
 * private  vsEdgeRunVector(...)            verifies one 6-axis feature vector
 * private  vsEdgeTestPoisonSweeps()        runs Tier 2 domain poison sweeps
 * private  vsEdgeAssertAbortWithTip(...)   fork() SIGABRT + tip: CVE death test
 * private  vsEdgeTestCveProbes()           runs Tier 4 CVE memory-fault probes
 * private  vsEdgeParseSeed(...)            parses --edge-seed CLI override
 * ============================================================================
 */

/**
 * Deterministic xorshift64* PRNG for reproducible Tier 3 chaos sampling.
 * @param state pointer to 64-bit PRNG state
 * @return next 32-bit pseudorandom value
 */
static u32 vsEdgeRandU32(u64 *state)
{
    u64 x = *state;

    if(x == 0u)
        x = 0x9E3779B97F4A7C15ull;

    x ^= x >> 12;
    x ^= x << 25;
    x ^= x >> 27;
    *state = x;

    return (u32) ((x * 0x2545F4914F6CDD1Dull) >> 32);
}

/**
 * Dispatch callback incrementing a counter on drain.
 * @param ctx pointer to u32 counter
 */
static fn vsEdgeDispatchJob(any ctx)
{
    u32 *counter = (u32*) ctx;

    if(counter)
        *counter = *counter + 1u;
}

/**
 * Executes one 6-axis combinatorial vector across RingBuffer, Key, Mouse,
 * Touch, NanoTime, and Dispatch.
 * @param ringM   ring_mode state index (0..4)
 * @param keyM    key_state state index (0..3)
 * @param mouseM  mouse_state state index (0..4)
 * @param touchM  touch_state state index (0..3)
 * @param timeM   time_scale state index (0..4)
 * @param vthrM   vthread_op state index (0..3)
 * @return true when all invariants hold
 */
static bool vsEdgeRunVector(u8 ringM, u8 keyM, u8 mouseM, u8 touchM, u8 timeM, u8 vthrM)
{
    if(ringM == 0u)
    {
        RingBuffer r = RingBuffer(sizeof(u32), 4u);
        u32 out = 0u;
        if(RingBuffer_pop(&r, &out))
        {
            RingBuffer_shutdown(&r);
            return false;
        }
        RingBuffer_shutdown(&r);
    }
    else if(ringM == 1u)
    {
        RingBuffer r = RingBuffer(sizeof(u32), 4u);
        for(u32 i = 0u; i < 12u; i++)
        {
            u32 v = i + 10u;
            u32 out = 0u;
            if(!RingBuffer_push(&r, &v) || !RingBuffer_pop(&r, &out) || out != v)
            {
                RingBuffer_shutdown(&r);
                return false;
            }
        }
        RingBuffer_shutdown(&r);
    }
    else if(ringM == 2u)
    {
        RingBuffer r = RingBuffer(sizeof(u32), 0u);
        u32 v = 7u;
        u32 out = 0u;
        bool ok = RingBuffer_push(&r, &v) && !RingBuffer_push(&r, &v)
            && RingBuffer_pop(&r, &out) && out == 7u;
        RingBuffer_shutdown(&r);
        if(!ok)
            return false;
    }
    else
    {
        RingBuffer r = RingBuffer(sizeof(u32), 4u);
        for(u32 i = 0u; i < 4u; i++)
            (discard) RingBuffer_push(&r, &i);
        u32 extra = 99u;
        bool overflowRefused = !RingBuffer_push(&r, &extra);
        RingBuffer_shutdown(&r);
        if(!overflowRefused)
            return false;
    }

    if(keyM == 1u)
    {
        Key_pushEvent(FOCUS_BROADCAST, KEY_A, KEY_ACTION_DOWN, 250000000ull);
        Key_pushEvent(FOCUS_BROADCAST, KEY_A, KEY_ACTION_UP, 0u);
        Key_dispatchEvents();
    }
    else if(keyM == 2u)
    {
        Key_pushEvent(FOCUS_BROADCAST, -99, KEY_ACTION_DOWN, 0u);
        Key_pushEvent(FOCUS_BROADCAST, 999999, KEY_ACTION_UP, 0u);
        Key_dispatchEvents();
    }
    else if(keyM == 3u)
    {
        for(u32 i = 0u; i < 8u; i++)
            Key_pushEvent(FOCUS_BROADCAST, KEY_B, KEY_ACTION_DOWN, 250000000ull);
        Key_pushEvent(FOCUS_BROADCAST, KEY_B, KEY_ACTION_UP, 0u);
        Key_dispatchEvents();
    }

    if(mouseM == 1u)
    {
        Mouse_pushMoveEvent(FOCUS_BROADCAST, 64.0, 48.0);
        Mouse_pushButtonEvent(FOCUS_BROADCAST, MOUSE_LEFT, KEY_ACTION_DOWN, 250000000ull);
        Mouse_pushButtonEvent(FOCUS_BROADCAST, MOUSE_LEFT, KEY_ACTION_UP, 0u);
        Mouse_dispatchEvents();
    }
    else if(mouseM == 2u)
    {
        Mouse_pushMoveEvent(FOCUS_BROADCAST, (d64) NAN, (d64) -INFINITY);
        Mouse_dispatchEvents();
    }
    else if(mouseM == 3u)
    {
        Mouse_pushScrollEvent(FOCUS_BROADCAST, (d64) INFINITY, (d64) NAN);
        Mouse_dispatchEvents();
    }
    else if(mouseM == 4u)
    {
        Mouse_pushButtonEvent(FOCUS_BROADCAST, 999, KEY_ACTION_DOWN, 0u);
        Mouse_dispatchEvents();
    }

    if(touchM == 1u)
    {
        Touch_pushTouchEvent(FOCUS_BROADCAST, 1, TOUCH_DOWN, 12.0, 24.0, 0.5, 250000000ull);
        Touch_pushTouchEvent(FOCUS_BROADCAST, 1, TOUCH_UP, 12.0, 24.0, 0.0, 0u);
        Touch_dispatchEvents();
    }
    else if(touchM == 2u)
    {
        for(i32 id = 0; id < 20; id++)
            Touch_pushTouchEvent(FOCUS_BROADCAST, id, TOUCH_DOWN, (d64) id, (d64) id, 1.0, 0u);
        Touch_dispatchEvents();
    }
    else if(touchM == 3u)
    {
        Touch_pushTouchEvent(FOCUS_BROADCAST, -5, TOUCH_DOWN, (d64) NAN, (d64) INFINITY, -1.0, 0u);
        Touch_dispatchEvents();
    }

    if(timeM > 0u)
    {
        u64 t0 = NanoTime_now();
        u64 t1 = NanoTime_now();
        if(t1 < t0)
            return false;
    }

    if(vthrM > 0u)
    {
        Dispatch dq = Dispatch();
        if(!dq.pointer)
            return false;
        u32 hits = 0u;
        bool ok = true;
        if(vthrM == 1u)
        {
            if(!Dispatch_post(dq, vsEdgeDispatchJob, &hits) || !Dispatch_drain(dq) || hits != 1u)
                ok = false;
        }
        else if(vthrM == 2u)
        {
            if(!Dispatch_drain(dq))
                ok = false;
        }
        else
        {
            if(Dispatch_post(dq, nullptr, nullptr) || Dispatch_post(Dispatch_zero(), vsEdgeDispatchJob, &hits))
                ok = false;
        }
        if(!Dispatch_free(dq) || !ok)
            return false;
    }

    return true;
}

/**
 * Executes Tier 2 poison-value sweeps across RingBuffer and Dispatch.
 * @return true when all poison checks pass
 */
static bool vsEdgeTestPoisonSweeps()
{
    RingBuffer bad = RingBuffer(0u, 8u);
    if(bad.slots != nullptr)
        return false;

    if(RingBuffer_push(nullptr, nullptr) || RingBuffer_pop(nullptr, nullptr))
        return false;

    Dispatch emptyDq = Dispatch_zero();
    if(Dispatch_post(Dispatch_zero(), nullptr, nullptr) || Dispatch_drain(Dispatch_zero()) || Dispatch_free(emptyDq))
        return false;

    if(Key_isDown(-1) || Key_isDown(999999))
        return false;

    if(Mouse_isDown(-1) || Mouse_isDown(999999))
        return false;

    if(Touch_isDown(-1) || Touch_isDown(999999))
        return false;

    return true;
}

/**
 * Forks a child under default MEMORY_FAULT_ABORT to verify double-free or
 * FREED sentinel misuse on Vexspoke_arena emits FATAL MEMORY FAULT + tip:
 * and dies with SIGABRT.
 * @param useFreedSentinel true to free FREED sentinel, false to double-free block
 * @return true when child terminates with SIGABRT and expected diagnostics
 */
static bool vsEdgeAssertAbortWithTip(bool useFreedSentinel)
{
#if defined(VEX_PLATFORM_WINDOWS_X86_64) || defined(VEX_PLATFORM_WINDOWS_ARM64)
    (discard) useFreedSentinel;
    return true;
#else
    i32 pipeFd[2] = { -1, -1 };
    if(pipe(pipeFd) != 0)
        return false;

    pid_t pid = fork();
    if(pid < 0)
    {
        close(pipeFd[0]);
        close(pipeFd[1]);
        return false;
    }

    if(pid == 0)
    {
        close(pipeFd[0]);
        (discard) dup2(pipeFd[1], STDERR_FILENO);
        close(pipeFd[1]);
        Memory_setFaultPolicy(MEMORY_FAULT_ABORT);

        if(useFreedSentinel)
        {
            (discard) MemoryArena_free(Vexspoke_arena(), FREED);
            _exit(0);
        }

        any blk = MemoryArena_alloc(Vexspoke_arena(), 0x301u, 64u);
        any keep = MemoryArena_alloc(Vexspoke_arena(), 0x301u, 64u);
        (discard) keep;
        (discard) MemoryArena_free(Vexspoke_arena(), blk);
        (discard) MemoryArena_free(Vexspoke_arena(), blk);
        _exit(0);
    }

    close(pipeFd[1]);

    utf8 dump[4096];
    memset(dump, 0, sizeof(dump));
    bytes total = 0u;

    while(total + 1u < sizeof(dump))
    {
        i64 n = (i64) read(pipeFd[0], dump + total, sizeof(dump) - 1u - total);
        if(n <= 0)
            break;
        total += (bytes) n;
    }

    close(pipeFd[0]);

    i32 status = 0;
    if(waitpid(pid, &status, 0) != pid)
        return false;

    if(!WIFSIGNALED(status) || WTERMSIG(status) != SIGABRT)
        return false;

    return string_contains(dump, "FATAL MEMORY FAULT")
        && string_contains(dump, "double-free")
        && string_contains(dump, "tip:");
#endif
}

/**
 * Executes Tier 4 CVE memory-fault probes on Vexspoke_arena.
 * @return true when death tests, UAF checks, and scoped fault policy pass
 */
static bool vsEdgeTestCveProbes()
{
    if(Memory_faultPolicy() != MEMORY_FAULT_ABORT)
        return false;

    if(!vsEdgeAssertAbortWithTip(false) || !vsEdgeAssertAbortWithTip(true))
        return false;

    any blk = MemoryArena_alloc(Vexspoke_arena(), 0x302u, 64u);
    any anchor = MemoryArena_alloc(Vexspoke_arena(), 0x302u, 64u);
    if(!blk || !anchor)
    {
        (discard) MemoryArena_free(Vexspoke_arena(), blk);
        (discard) MemoryArena_free(Vexspoke_arena(), anchor);
        return false;
    }

    if(!MemoryArena_free(Vexspoke_arena(), blk))
        return false;

    if(!Memory_isFreed(blk))
        return false;

    if(Memory_safeHeader(blk) != nullptr || Memory_type(blk) != 0u || Memory_length(blk) != 0u)
        return false;

    if(Memory_realloc(blk, 128u) != nullptr)
        return false;

    Memory_setFaultPolicy(MEMORY_FAULT_RETURN_FALSE);
    bool dfBlk = MemoryArena_free(Vexspoke_arena(), blk);
    bool dfSent = MemoryArena_free(Vexspoke_arena(), FREED);
    Memory_setFaultPolicy(MEMORY_FAULT_ABORT);

    if(dfBlk || dfSent || Memory_faultPolicy() != MEMORY_FAULT_ABORT)
        return false;

    if(!MemoryArena_free(Vexspoke_arena(), anchor))
        return false;

    return true;
}

/**
 * Runs all 4 exhaustion tiers for vex/vexspoke.
 * @param seed deterministic PRNG seed for Tier 3 chaos sampling
 * @return true on pass
 */
bool VexspokeEdgeExhaust_runAll(u64 seed)
{
    if(!Memory_init(0u))
        return false;

    Key_init();
    Mouse_init();
    Touch_init();

    bool ok = true;

    for(u32 mask = 0u; mask < 64u && ok; mask++)
    {
        u8 a0 = (u8) ((mask >> 0u) & 1u);
        u8 a1 = (u8) ((mask >> 1u) & 1u);
        u8 a2 = (u8) ((mask >> 2u) & 1u);
        u8 a3 = (u8) ((mask >> 3u) & 1u);
        u8 a4 = (u8) ((mask >> 4u) & 1u);
        u8 a5 = (u8) ((mask >> 5u) & 1u);
        if(!vsEdgeRunVector(a0, a1, a2, a3, a4, a5))
        {
            fprint(stderr, "VexspokeEdgeExhaust: FAIL 2^6 mask=", mask);
            ok = false;
        }
    }

    for(u32 i = 0u; i < EDGE_VEXSPOKE_PAIRWISE_COUNT && ok; i++)
    {
        VexspokeEdgeVector v = g_vexspokeEdgePairwise[i];
        if(!vsEdgeRunVector(v.ringModeMode, v.keyStateMode, v.mouseStateMode,
                            v.touchStateMode, v.timeScaleMode, v.vthreadOpMode))
        {
            fprint(stderr, "VexspokeEdgeExhaust: FAIL pairwise idx=", i);
            ok = false;
        }
    }

    if(ok && !vsEdgeTestPoisonSweeps())
    {
        fprint(stderr, "VexspokeEdgeExhaust: FAIL poison sweeps");
        ok = false;
    }

    u64 prng = seed;
    for(u32 i = 0u; i < 64u && ok; i++)
    {
        u8 a0 = (u8) (vsEdgeRandU32(&prng) % 5u);
        u8 a1 = (u8) (vsEdgeRandU32(&prng) % 4u);
        u8 a2 = (u8) (vsEdgeRandU32(&prng) % 5u);
        u8 a3 = (u8) (vsEdgeRandU32(&prng) % 4u);
        u8 a4 = (u8) (vsEdgeRandU32(&prng) % 5u);
        u8 a5 = (u8) (vsEdgeRandU32(&prng) % 4u);
        if(!vsEdgeRunVector(a0, a1, a2, a3, a4, a5))
        {
            fprint(stderr, "VexspokeEdgeExhaust: FAIL chaos seed=", seed, " iter=", i);
            ok = false;
        }
    }

    Key_shutdown();
    Mouse_shutdown();
    Touch_shutdown();

    if(ok && !vsEdgeTestCveProbes())
    {
        fprint(stderr, "VexspokeEdgeExhaust: FAIL CVE probes");
        ok = false;
    }

    return ok;
}

#if defined(EDGE_EXHAUST_STANDALONE)
/**
 * Parses --edge-seed <u64> from command line arguments.
 * @param argc argument count
 * @param argv argument vector
 * @return parsed seed or default seed
 */
static u64 vsEdgeParseSeed(i32 argc, utf8 **argv)
{
    u64 seed = 20261126ull;

    for(i32 i = 1; i + 1 < argc; i++)
    {
        if(string_equals(argv[i], "--edge-seed"))
            seed = (u64) strtoull(argv[i + 1], nullptr, 10);
    }

    return seed;
}

/**
 * Standalone entry point for vex/vexspoke edge exhaustion harness.
 * @param argc argument count
 * @param argv argument vector
 * @return 0 on pass, 1 on failure
 */
i32 main(i32 argc, utf8 **argv)
{
    u64 seed = vsEdgeParseSeed(argc, argv);

    if(!VexspokeEdgeExhaust_runAll(seed))
        return 1;

    print("vexspoke edge_exhaust: PASS (seed=", seed, ")");
    return 0;
}
#endif

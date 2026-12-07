#ifndef UTIL_RANDOM_H
#define UTIL_RANDOM_H

#include "vex.h"
#include "objects/probable.h"
#include "objects/probable_objects.h"

/**
 * util/random.h, the Random class, ported from util/Random.java.
 *
 * Deterministic pseudo-random stream. The stream's algorithm (engine) is
 * chosen DETERMINISTICALLY from the seed, so a seed fully determines the whole
 * sequence; the caller never has to know which engine ran. Use this for
 * gameplay, simulation, and anything that must be reproducible. For secrets,
 * tokens, keys, or salts use security/SecureRandom, never this.
 *
 * One Random block per stream; the system RNG is a lazily-initialized shared
 * stream for parameterless draws.
 */

/**
 * RANDOM_ENGINE_MURMUR   - counter + Murmur3 finalizer (splitmix-family)
 * RANDOM_ENGINE_XORSHIFT - xorshift64* (13,7,17, then a multiply)
 * RANDOM_ENGINE_PCG      - PCG64 (XSH-RR over a 128-bit LCG state)
 */
typedef enum RandomEngine {
    RANDOM_ENGINE_MURMUR = 0,
    RANDOM_ENGINE_XORSHIFT,
    RANDOM_ENGINE_PCG,
    RANDOM_ENGINE_COUNT
} RandomEngine;

/**
 * u64 seed            - primary state (engine-dependent)
 * u64 inc             - secondary state (PCG low word; 0 otherwise)
 * u32 counter         - sequence index (murmur engine)
 * RandomEngine engine - which algorithm this stream runs
 */
typedef struct Random {
    u64 seed;
    u64 inc;
    u32 counter;
    RandomEngine engine;
} Random;

/** New stream; the engine is chosen deterministically from the seed. */
Random *Random_1(u64 seed);

/**
 * New stream seeded from the monotonic clock for casual, non-reproducible draws.
 * This is not a cryptographic source; use SecureRandom for secrets.
 */
Random *Random_0();

/** New stream forced onto a specific engine (tests, deterministic reproduction). */
Random *Random_2(u64 seed, RandomEngine engine);

/** Which engine this stream runs (telemetry / tests; gameplay never needs it). */
RandomEngine Random_engine(readonly Random *r);

fn Random_free(Random *r);

/** Shared system stream, seeded from the monotonic clock on first use. */
Random *Random_system();

u64 Random_nextLong(Random *r);
i32 Random_nextInt(Random *r);
f32 Random_nextFloat(Random *r);
d64 Random_nextf64(Random *r);
f32 Random_nextNDCFloat(Random *r);
utf8 Random_nextChar(Random *r);

/** True with probability weight/total (legacy getWeight). */
bool Random_getWeight(Random *r, u32 weight, u32 total);

/** Roll a Probable: object on a hit, 0 on a miss. */
pointer Random_sample(Random *r, readonly Probable *probable);

/** Draw one object from a weighted ProbableObjects pool. */
pointer Random_probablePool(Random *r, readonly ProbableObjects *pool);


#define Random(...) CONSTRUCTOR_DISPATCH(Random, __VA_ARGS__)
#endif

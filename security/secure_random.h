#ifndef SECURITY_SECURE_RANDOM_H
#define SECURITY_SECURE_RANDOM_H

#include "vex.h"
#include "nio/mem.h"

/**
 * security/secure_random.h, OS-backed cryptographically secure randomness.
 *
 * SecureRandom sources entropy from the operating system's CSPRNG and NEVER
 * from a caller-supplied seed (there is deliberately no SecureRandom_1). It is
 * the non-reproducible counterpart to util/random.h's Random, which is seedable
 * and deterministic ON PURPOSE. Use it for tokens, keys, nonces, salts, session
 * ids, and anything else an attacker must not predict.
 *
 * Backends by host:
 * Apple / BSD : arc4random_buf (the OS CSPRNG)
 * Linux       : getrandom(2), falling back to /dev/urandom
 * Windows     : BCryptGenRandom(BCRYPT_USE_SYSTEM_PREFERRED_RNG)
 * other UNIX  : /dev/urandom
 *
 * THREAD CONTRACT: each handle is independent; a single handle is not
 * synchronized. One handle per thread, or one per call site.
 */

;;CLASSNAME("SecureRandom")
CLASS(SecureRandom);

static inline SecureRandom SecureRandom_zero()
{
    SecureRandom out;
    out.id = 0;
    out.pointer = nullptr;
    return out;
}

/** New generator handle (no seed argument, entropy comes from the OS). */
SecureRandom SecureRandom_0();
#define SecureRandom(...) CONSTRUCTOR_DISPATCH(SecureRandom, __VA_ARGS__)
#define SecureRandom_free(obj) Object_free(obj)

/**
 * Fill dest[0..len) with cryptographically secure Bytes. Returns false when the
 * OS source is unavailable (dest untouched). len 0 is a successful no-op.
 */
bool SecureRandom_bytes(SecureRandom self, any dest, bytes len);

/**
 * Convenience scalar draws; 0 on OS failure (prefer SecureRandom_bytes when the
 * caller must distinguish failure from a legitimate zero).
 */
u64 SecureRandom_u64(SecureRandom self);
u32 SecureRandom_u32(SecureRandom self);

/** Telemetry: number of draws issued through this handle. */
u64 SecureRandom_draws(SecureRandom self);

#endif

#ifndef SECURITY_SHA1_H
#define SECURITY_SHA1_H

#include "vex.h"

/**
 * security/sha1.h, SHA-1 (FIPS 180-4), the same `Crypto` module family as
 * crypto.h, split out per the Single Class Per File Law.
 *
 * It exists for ONE reason: HMAC-SHA1 is the interoperable default for TOTP
 * (RFC 6238), and authenticator apps expect it. SHA-1's collision weakness does
 * NOT apply to HMAC, the construction needs a compression function with the
 * pseudo-randomness properties of a PRF, not collision resistance, so this is
 * not a "broken hash in a security path". Do not silently upgrade it to SHA-256:
 * that breaks interoperability with apps that only offer SHA-1.
 *
 * Streaming, zero-allocation, deterministic. No heap, no logging.
 */

#define CRYPTO_SHA1_DIGEST_SIZE 20u
#define CRYPTO_SHA1_BLOCK_SIZE  64u

/**
 * u64 total  - message length in bytes
 * bytes used - bytes buffered in block
 */
typedef struct CryptoSha1 {
    u32 state[5];
    u8  block[CRYPTO_SHA1_BLOCK_SIZE];
    u64 total;
    bytes   used;
} CryptoSha1;

static inline CryptoSha1 CryptoSha1_0()
{
    return (CryptoSha1) {0};
}
#define CryptoSha1(...) CONSTRUCTOR_DISPATCH(CryptoSha1, __VA_ARGS__)

fn Crypto_sha1Init(CryptoSha1 *ctx);
fn Crypto_sha1Update(CryptoSha1 *ctx, const_any data, bytes len);
fn Crypto_sha1Final(CryptoSha1 *ctx, u8 outDigest[CRYPTO_SHA1_DIGEST_SIZE]);
fn Crypto_sha1(const_any data, bytes len, u8 outDigest[CRYPTO_SHA1_DIGEST_SIZE]);

#endif

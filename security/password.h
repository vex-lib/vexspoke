#ifndef SECURITY_PASSWORD_H
#define SECURITY_PASSWORD_H

#include "vex.h"

/**
 * security/password.h, versioned slow password verifiers (PBKDF2 or Argon2id).
 *
 * A password is NEVER stored. What is stored is a salted, deliberately slow
 * derivation, so that a stolen file costs an attacker real time per guess.
 *
 * This is a COLD path and only ever a cold path: deriving a hash burns
 * iterations on purpose. It must never be reachable from a hot path, and it must
 * never be called per request, per-request verification checks a session token
 * (the Session Token Law in darkbase-headless), never a password.
 *
 * The raw PBKDF2 path is zero-allocation: the salt is bound to a fixed maximum, and a
 * longer salt rejects loudly rather than being silently truncated. PASSWORD_SALT_MIN is
 * a POLICY bound enforced by Password_generateSalt, not by the derivation: the algorithm
 * accepts any salt (that is what lets it be checked against its published RFC vectors).
 */

#define PASSWORD_SALT_MIN         16u
#define PASSWORD_SALT_MAX         64u
#define PASSWORD_KEY_DEFAULT       32u
#define PASSWORD_ITERATIONS_MIN    1000u
/** A named default, not a ceiling: callers raise it as hardware allows. */
#define PASSWORD_ITERATIONS_DEFAULT 210000u

typedef enum PasswordKdf {
    PASSWORD_KDF_PBKDF2_SHA256 = 1u,
    PASSWORD_KDF_ARGON2ID = 2u
} PasswordKdf;

typedef enum PasswordCode {
    PASSWORD_CODE_OK = 0,
    PASSWORD_CODE_INVALID = 1,
    PASSWORD_CODE_UNSUPPORTED_KDF = 2,
    PASSWORD_CODE_DERIVATION_FAILED = 3
} PasswordCode;

typedef struct PasswordVerifier {
    u32 code;
    u32 kdf;
    u32 iterations;
    u32 memoryKiB;
    u32 lanes;
    u8 salt[PASSWORD_SALT_MAX];
    u32 saltLength;
    u8 hash[32];
    u32 hashLength;
} PasswordVerifier;

/** Raw derivation. `prfDigest` selects the MAC width (20 for SHA-1, 32 for SHA-256). */
bool Password_deriveSha1(string password, const u8 *salt, bytes saltLen,
                         u32 iterations, u8 *outKey, bytes keyLen);
bool Password_deriveSha256(string password, const u8 *salt, bytes saltLen,
                           u32 iterations, u8 *outKey, bytes keyLen);
/** Constant-time comparison against a stored key. */
bool Password_verifySha256(string password, const u8 *salt, bytes saltLen,
                           u32 iterations, const u8 *expected, bytes expectedLen);
/** A fresh salt from the OS CSPRNG (never from the deterministic Crypto_prng*). */
bool Password_generateSalt(u8 *dest, bytes len);

/**
 * Versioned verifier record. Creation generates a fresh OS-backed salt and
 * dispatches to the selected KDF; verification dispatches only on the stored
 * version and rejects malformed parameters without changing the record.
 */
PasswordVerifier PasswordVerifier_2(PasswordKdf kdf, string password);
#define PasswordVerifier(...) CONSTRUCTOR_DISPATCH(PasswordVerifier, __VA_ARGS__)
bool PasswordVerifier_isValid(const PasswordVerifier *self);
bool PasswordVerifier_verify(const PasswordVerifier *self, string password);

#endif

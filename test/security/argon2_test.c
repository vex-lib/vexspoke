/**
 * Owner: security/argon2.c, Argon2id (RFC 9106).
 *
 * Proves the RFC 9106 Section 5.3 Argon2id vector exactly, plus determinism,
 * salt sensitivity and parameter refusal. A wrong Argon2 still returns a
 * plausible 32-byte tag, so the published vector is the only evidence that
 * counts.
 */

#include "vex.h"
#include <assert.h>

#include "security/argon2.h"

static fn toHex(const u8 *data, bytes len, utf8 *out) {
    for (bytes i = 0; i < len; ++i)
        snprintf(out + i * 2u, 3u, "%02x", data[i]);
    out[len * 2u] = '\0';
}

i32 main() {
    u8 password[32], salt[16], secret[8], associated[12];
    memset(password, 0x01, sizeof password);
    memset(salt, 0x02, sizeof salt);
    memset(secret, 0x03, sizeof secret);
    memset(associated, 0x04, sizeof associated);

    Argon2Params params = {
        .memoryKiB = 32u,
        .passes = 3u,
        .lanes = 4u,
        .tagBytes = 32u,
    };

    u8 tag[ARGON2_TAG_MAX];
    assert(Argon2id_derive(&params, password, sizeof password, salt, sizeof salt,
                           secret, sizeof secret, associated, sizeof associated,
                           tag, sizeof tag));
    static const utf8 *expected =
        "0d640df58d78766c08c037a34a8b53c9d01ef0452d75b65eb52520e96b01e659";
    utf8 hex[129];
    toHex(tag, 32u, hex);
    assert(strcmp(hex, expected) == 0);

    u8 again[ARGON2_TAG_MAX];
    assert(Argon2id_derive(&params, password, sizeof password, salt, sizeof salt,
                           secret, sizeof secret, associated, sizeof associated,
                           again, sizeof again));
    assert(memcmp(tag, again, 32u) == 0);

    u8 otherSalt[16];
    memset(otherSalt, 0x2a, sizeof otherSalt);
    assert(Argon2id_derive(&params, password, sizeof password, otherSalt, sizeof otherSalt,
                           secret, sizeof secret, associated, sizeof associated,
                           again, sizeof again));
    assert(memcmp(tag, again, 32u) != 0);

    assert(Argon2id_derive(&params, password, sizeof password, salt, sizeof salt,
                           nullptr, 0u, nullptr, 0u, again, sizeof again));

    Argon2Params bad = params;
    bad.tagBytes = 3u;
    assert(!Argon2id_derive(&bad, password, sizeof password, salt, sizeof salt,
                            nullptr, 0u, nullptr, 0u, tag, sizeof tag));
    bad = params;
    bad.memoryKiB = 8u;
    assert(!Argon2id_derive(&bad, password, sizeof password, salt, sizeof salt,
                            nullptr, 0u, nullptr, 0u, tag, sizeof tag));
    assert(!Argon2id_derive(&params, password, sizeof password, salt, 4u,
                            nullptr, 0u, nullptr, 0u, tag, sizeof tag));
    assert(!Argon2id_derive(&params, nullptr, 0u, salt, sizeof salt,
                            nullptr, 0u, nullptr, 0u, tag, sizeof tag));

    printf("argon2_test: OK\n");
    return 0;
}

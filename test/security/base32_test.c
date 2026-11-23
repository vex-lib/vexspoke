/** Owner: security/base32.c, RFC 4648 base32 (the TOTP setup-secret transport form). */

#include "vex.h"
#include <assert.h>

#include "security/base32.h"

static fn roundTrip(const utf8 *text) {
    u8 raw[64];
    bytes len = 0;
    assert(Base32_decode(text, strlen(text), raw, sizeof raw, &len));
    utf8 back[128];
    bool cut = true;
    assert(Base32_encode(raw, len, back, sizeof back, &cut));
    assert(!cut);
    assert(strcmp(back, text) == 0);
}

i32 main() {
    static const struct { const utf8 *plain, *encoded; } cases[] = {
        { "f",      "MY======" },
        { "fo",     "MZXQ====" },
        { "foo",    "MZXW6===" },
        { "foob",   "MZXW6YQ=" },
        { "fooba",  "MZXW6YTB" },
        { "foobar", "MZXW6YTBOI======" },
    };
    for (bytes i = 0; i < sizeof cases / sizeof cases[0]; ++i) {
        utf8 out[64];
        bool cut = true;
        assert(Base32_encode((const u8*) cases[i].plain, strlen(cases[i].plain),
                             out, sizeof out, &cut));
        assert(!cut);
        assert(strcmp(out, cases[i].encoded) == 0);
        roundTrip(cases[i].encoded);
    }

    utf8 empty[8];
    bool cut = false;
    assert(Base32_encode((const u8*) "", 0, empty, sizeof empty, &cut));
    assert(empty[0] == '\0' && !cut);

    assert(Base32_encodedLength(0) == 0 && Base32_encodedLength(1) == 8);
    assert(Base32_encodedLength(5) == 8 && Base32_encodedLength(6) == 16);
    assert(Base32_decodedLength(8) == 5 && Base32_decodedLength(16) == 10);

    u8 secret[20];
    for (bytes i = 0; i < sizeof secret; ++i)
        secret[i] = (u8) (i * 7u + 1u);
    utf8 encoded[64];
    assert(Base32_encode(secret, sizeof secret, encoded, sizeof encoded, &cut));
    assert(strlen(encoded) == 32);
    u8 decoded[32];
    bytes n = 0;
    assert(Base32_decode(encoded, strlen(encoded), decoded, sizeof decoded, &n));
    assert(n == sizeof secret && memcmp(decoded, secret, sizeof secret) == 0);

    u8 lower[32];
    bytes ln = 0;
    utf8 lowered[64];
    for (bytes i = 0; i < strlen(encoded); ++i)
        lowered[i] = (utf8) (encoded[i] >= 'A' && encoded[i] <= 'Z' ? encoded[i] + 32 : encoded[i]);
    lowered[strlen(encoded)] = '\0';
    assert(Base32_decode(lowered, strlen(lowered), lower, sizeof lower, &ln));
    assert(ln == n && memcmp(lower, decoded, n) == 0);
    assert(Base32_decode("MZXW 6YTB", 9, lower, sizeof lower, &ln));
    assert(ln == 5);

    assert(!Base32_decode("MZXW1YTB", 8, lower, sizeof lower, &ln));
    assert(!Base32_decode(encoded, strlen(encoded), decoded, 3, &n));
    bool truncated = false;
    assert(!Base32_encode(secret, sizeof secret, encoded, 4, &truncated));
    assert(truncated);
    assert(!Base32_encode(nullptr, 4, encoded, sizeof encoded, nullptr));
    assert(!Base32_decode(nullptr, 4, decoded, sizeof decoded, &n));
    printf("base32_test: PASS\n");
    return 0;
}

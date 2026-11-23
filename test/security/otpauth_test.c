/** Owner: security/otpauth.c, the otpauth:// setup URI every authenticator reads. */

#include "vex.h"
#include <assert.h>

#include "security/otpauth.h"

i32 main() {
    utf8 uri[512];
    bool cut = true;
    const u8 secret[] = { 'f', 'o', 'o', 'b', 'a' };
    assert(OtpAuth_buildUri("Darkbase", "vex@example.com", secret, sizeof secret,
                            6u, 30u, uri, sizeof uri, &cut));
    assert(!cut);
    printf("actual:   %s\n", uri);
    assert(strcmp(uri,
        "otpauth://totp/Darkbase:vex%40example.com?secret=MZXW6YTB"
        "&issuer=Darkbase&algorithm=SHA1&digits=6&period=30") == 0);

    assert(OtpAuth_buildUri("My DB", "a:b.sh", secret, sizeof secret, 8u, 60u, uri, sizeof uri, &cut));
    assert(strstr(uri, "My%20DB:a%3Ab") != nullptr);
    assert(strstr(uri, "digits=8&period=60") != nullptr);

    assert(OtpAuth_buildUri("I", "a", secret, sizeof secret, 7u, 15u, uri, sizeof uri, &cut));
    assert(strstr(uri, "digits=7&period=15") != nullptr);

    utf8 tiny[16];
    memset(tiny, 'x', sizeof tiny);
    assert(!OtpAuth_buildUri("Darkbase", "vex", secret, sizeof secret, 6u, 30u,
                             tiny, sizeof tiny, &cut));
    assert(cut);

    assert(!OtpAuth_buildUri(nullptr, "vex", secret, sizeof secret, 6u, 30u, uri, sizeof uri, &cut));
    assert(!OtpAuth_buildUri("Darkbase", nullptr, secret, sizeof secret, 6u, 30u, uri, sizeof uri, &cut));
    assert(!OtpAuth_buildUri("Darkbase", "vex", nullptr, 0u, 6u, 30u, uri, sizeof uri, &cut));
    assert(!OtpAuth_buildUri("Darkbase", "vex", secret, sizeof secret, 5u, 30u, uri, sizeof uri, &cut));
    assert(!OtpAuth_buildUri("Darkbase", "vex", secret, sizeof secret, 9u, 30u, uri, sizeof uri, &cut));
    assert(!OtpAuth_buildUri("Darkbase", "vex", secret, sizeof secret, 6u, 0u, uri, sizeof uri, &cut));
    printf("otpauth_test: PASS\n");
    return 0;
}

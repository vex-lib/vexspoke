/**
 * touchid_demo/test.c, Secure TouchID demo using the C23 token API.
 * Compiles on macOS: clang -I src -framework Foundation -framework LocalAuthentication -o touchid_demo touchid_demo/test.c src/security/touchid_cocoa.m
 * Compiles stub:     clang -I src -o touchid_demo touchid_demo/test.c src/security/touchid.c
 */

#include "vex.h"
#include "security/touchid.h" /** not "security/touchid.h" bc its overriding the c secutiry */

#include <stdio.h>

;;DEFINITION
/** Manual TouchID biometric authentication demo exercising the C23 token API. */
;;OVERVIEW
/**
 * ============================================================================
 * MODULE: Touchid_demo (projects/vexspoke/touchid_demo/test.c)
 * ============================================================================
 * Secure TouchID demo using the C23 token API.
 *
 * FUNCTION REGISTRY:
 * ----------------------------------------------------------------------------
 * Core Functions:
 *   - main()
 *   - printf(===\n")
 *   - TouchID_discard(tok)
 * ============================================================================
 */


/** Demonstrates authenticate-once token verification, discard, and prompt flow. */
i32 main() {
    print("=== Secure TouchID token _test ===");

    TouchIDToken tok = TouchID_authenticate("Confirm operation X");
    if (!tok.magic[0] && !tok.magic[1]) {
        print("Auth was cancelled or rejected (returned null token).");
        return 1;
    }
    print("Auth initiated. Token ready.");

    bool ok = TouchID_verify(tok);
    if (!ok) {
        print("Token verification failed (consumed or invalid).");
        TouchID_discard(tok);
        return 1;
    }
    print("Token verified, user authenticated.");

    print(">>> Operation permitted. Performing... <<<");

    TouchID_discard(tok);
    print("Token discarded.");

    TouchIDToken tok2 = TouchID_authenticate("Confirm operation Y");
    if (!tok2.magic[0] && !tok2.magic[1]) {
        print("Second auth cancelled or rejected.");
        return 1;
    }
    if (!TouchID_verify(tok2)) {
        print("Second token verification failed.");
        TouchID_discard(tok2);
        return 1;
    }
    print("Second auth also verified (fresh session).");
    TouchID_discard(tok2);

    print("--- Testing TouchID_prompt convenience function ---");
    if (TouchID_prompt("Confirm operation Z (1-line prompt)")) {
        print("TouchID_prompt succeeded, operation Z permitted.");
    } else {
        print("TouchID_prompt cancelled or failed.");
        return 1;
    }

    print("=== All checks passed ===");
    return 0;
}

/**
 * src/security/touchid_cocoa.m, macOS LocalAuthentication bridge for TouchID.
 *
 * Bridges the C11 token-based TouchID API to Apple's LocalAuthentication framework
 * (LAContext). Evaluates biometric policy (TouchID) with passcode fallback if configured.
 */


/* Foundation's NSURLCredential needs the Security identity/trust types, and the
 * SDK umbrella <Security/Security.h> collides with this tree's
 * security/security.h on case-insensitive filesystems. */
#import <Security/SecIdentity.h>
#import <Security/SecTrust.h>
#import <Foundation/Foundation.h>
#import <LocalAuthentication/LocalAuthentication.h>

#include "vex.h"
#include "security/touchid.h"

;;DEFINITION
/**
 * ============================================================================
 * DEFINITION: Touchid_cocoa
 * ============================================================================
 * macOS LocalAuthentication bridge for TouchID. Presents an LAContext under
 * LAPolicyDeviceOwnerAuthentication (biometrics first, passcode fallback),
 * waits synchronously on a dispatch semaphore for the reply, and returns a
 * single-use TouchIDToken (two magic words + consumed flag) that the C core
 * must verify exactly once. The token is tracked in file-local statics so
 * verify/discard consume it atomically; normal user cancels return a clean
 * null token while unexpected system errors log to stderr. Platform-exclusive
 * to macOS per the ;;PLATFORM_EXCLUSIVE marker.
 * ============================================================================
 */

;;OVERVIEW
/**
 * ============================================================================
 * MODULE: Touchid_cocoa (security/touchid_cocoa.m)
 * ============================================================================
 * macOS LocalAuthentication bridge for TouchID.
 *
 * STRUCT FIELDS (Mirroring security/touchid.h):
 * ----------------------------------------------------------------------------
 *   TouchIDToken {
 *     u64 magic[2]; // randomness, never written by the C core
 *     bool consumed;     // set true by verify / discard
 *   }
 *
 * FUNCTION REGISTRY:
 * ----------------------------------------------------------------------------
 * Core Functions:
 *   - TouchID_authenticate(reason)
 *   - fprintf(stderr, %s\n", error.localizedDescription.UTF8String)
 *   - dispatch_semaphore_signal(sema)
 *   - dispatch_semaphore_wait(sema, DISPATCH_TIME_FOREVER)
 *   - TouchID_verify(tok)
 *   - TouchID_discard(tok)
 * ============================================================================
 */


;;PLATFORM_EXCLUSIVE("Mac")

/** Active single-use token tracking */
static TouchIDToken s_active_token = { {0, 0}, true };
static bool s_token_valid = false;

TouchIDToken TouchID_authenticate(const utf8 *reason) {
    TouchIDToken null_token;
    null_token.magic[0] = 0;
    null_token.magic[1] = 0;
    null_token.consumed = true;

    @autoreleasepool {
        LAContext *context = [[LAContext alloc] init];
        NSError *error = nil;

        LAPolicy policy = LAPolicyDeviceOwnerAuthentication;
        if (![context canEvaluatePolicy:policy error:&error]) {
            if (error) {
                fprintf(stderr, "[TouchID] Authentication not supported: %s\n",
                        error.localizedDescription.UTF8String);
            }
            return null_token;
        }

        NSString *localizedReason = reason ? [NSString stringWithUTF8String:reason]
                                           : @"Authorize security operation";

        dispatch_semaphore_t sema = dispatch_semaphore_create(0);
        __block BOOL authSuccess = NO;
        __block NSInteger authErrorCode = 0;

        [context evaluatePolicy:policy
                localizedReason:localizedReason
                          reply:^(BOOL success, NSError * _Nullable err) {
            authSuccess = success;
            if (!success && err) {
                authErrorCode = err.code;
            }
            dispatch_semaphore_signal(sema);
        }];

        dispatch_semaphore_wait(sema, DISPATCH_TIME_FOREVER);

        if (!authSuccess) {
            if (authErrorCode != 0 &&
                authErrorCode != LAErrorUserCancel &&
                authErrorCode != LAErrorUserFallback &&
                authErrorCode != LAErrorAppCancel &&
                authErrorCode != LAErrorSystemCancel) {
                fprintf(stderr, "[TouchID] Authentication rejected (code: %" PRId64 ")\n", (i64) authErrorCode);
            }
            return null_token;
        }

        TouchIDToken tok;
        arc4random_buf(tok.magic, sizeof(tok.magic));
        tok.consumed = false;

        s_active_token = tok;
        s_token_valid = true;

        return tok;
    }
}

bool TouchID_verify(TouchIDToken tok) {
    if (tok.consumed || !s_token_valid) {
        return false;
    }

    if (tok.magic[0] == s_active_token.magic[0] &&
        tok.magic[1] == s_active_token.magic[1] &&
        !s_active_token.consumed) {
        s_active_token.consumed = true;
        s_token_valid = false;
        return true;
    }

    return false;
}

fn TouchID_discard(TouchIDToken tok) {
    (discard)tok;
    s_token_valid = false;
    s_active_token.consumed = true;
    s_active_token.magic[0] = 0;
    s_active_token.magic[1] = 0;
}

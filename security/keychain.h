#ifndef SECURITY_KEYCHAIN_H
#define SECURITY_KEYCHAIN_H

#include "vex.h"

/**
 * security/keychain.h, the OS credential store.
 *
 * One seam, three backends: macOS Keychain (Security.framework), Windows
 * Credential Manager, Linux secret-service. It exists for material that must be
 * READ BACK rather than merely verified, above all the encryption key for a TOTP
 * secret, which is what lets a headless service start with no human present while
 * still keeping that secret out of the database file.
 *
 * POLICY, the important line: where no keychain is available the call FAILS
 * LOUDLY (KEYCHAIN_UNSUPPORTED). It must never silently fall back to a plaintext
 * file. A security control that degrades quietly is worse than one that is absent,
 * because the absence is at least visible.
 *
 * Secret bytes never appear in a log, a diagnostic or a projection.
 */

#define KEYCHAIN_SERVICE_MAX 128u
#define KEYCHAIN_ACCOUNT_MAX 128u
#define KEYCHAIN_SECRET_MAX  512u

/**
 * KEYCHAIN_ABSENT      - no such item
 * KEYCHAIN_DENIED      - the OS refused (user denied, ACL, locked)
 * KEYCHAIN_UNSUPPORTED - no backend on this host, never a silent fallback
 * KEYCHAIN_INVALID     - null, empty or overlong argument
 * KEYCHAIN_TOO_SMALL   - the item does not fit the caller's buffer
 * KEYCHAIN_FULL        - the store refused for capacity/quota reasons
 */
typedef enum KeychainCode {
    KEYCHAIN_OK = 0,
    KEYCHAIN_ABSENT = 1,
    KEYCHAIN_DENIED = 2,
    KEYCHAIN_UNSUPPORTED = 3,
    KEYCHAIN_INVALID = 4,
    KEYCHAIN_TOO_SMALL = 5,
    KEYCHAIN_FULL = 6,
} KeychainCode;

/** True when this host has a backend. False means every call returns UNSUPPORTED. */
bool Keychain_isAvailable();
/** Store or replace `len` bytes under (service, account). Replacing is idempotent. */
KeychainCode Keychain_store(string service, string account,
                            const u8 *secret, bytes len);
/**
 * Read the item into `dest`; *outLen receives the exact byte count. TOO_SMALL when
 * it does not fit, the caller may retry with a larger buffer, and `dest` is left
 * untouched in that case.
 */
KeychainCode Keychain_load(string service, string account,
                           u8 *dest, bytes cap, bytes *outLen);
KeychainCode Keychain_remove(string service, string account);
string Keychain_codeName(KeychainCode code);

#endif

#include "vex.h"
#include "re.h"
#include "cli/console.h"
#include <stdio.h>

;;DEFINITION
/** Bare R2 cold one-line output, not a terminal application or queue. No screen,
 * cursor, input, worker or R3 dependency is owned. System's existing init call
 * remains harmless. Output uses synchronous stdio and is not realtime/bounded. */
;;OVERVIEW
/** ========================================================================
 * MODULE: Console (cli/console.c)
 * ------------------------------------------------------------------------
 * STATE: none; no queue, allocation or retained message.
 * FUNCTION REGISTRY (exports)
 * Lifecycle: fn Console_init(), Console_drain(), Console_shutdown()
 *   Compatibility no-ops; never acquire/clear a terminal.
 * Output: fn Console_log(string message)
 *   Borrowed NUL-terminated text, controls escaped, one final newline.
 * Output: fn Console_logString(string message)
 *   Logs an immutable string and releases it when arena-owned.
 * PRIVATE BEHAVIOR: log writes printable bytes; escapes controls as \\xHH.
 * CONTRACT: cold caller-thread stdio; null rejects once with THROW. A write
 * failure reports once and may have written a prefix (no rollback of stdio).
 * Managed screens must route output through their presentation seam instead.
 * ======================================================================== */
fn Console_init()
{
}
fn Console_drain()
{
}
fn Console_shutdown()
{
}

fn Console_log(string message) {
    if (message == nullptr) {
        THROW("Console log: null message");
        return;
    }
    static string hexDigits = "0123456789ABCDEF";
    bool ok = true;
    for (readonly u8 *p = (readonly u8*) message; *p != 0; ++p) {
        u8 ch = *p;
        if (ch < 32 || ch == 127) {
            if (fputc('\\', stdout) == EOF || fputc('x', stdout) == EOF ||
                fputc(hexDigits[(ch >> 4u) & 0x0Fu], stdout) == EOF ||
                fputc(hexDigits[ch & 0x0Fu], stdout) == EOF)
                ok = false;
        } else if (fputc(ch, stdout) == EOF)
            ok = false;
        if (!ok)
            break;
    }
    if (ok)
        ok = fputc('\n', stdout) != EOF;
    if (!ok)
        THROW("Console log: output failed");
}

fn Console_logString(string message) {
    Console_log(message);
    string_free(message);
}

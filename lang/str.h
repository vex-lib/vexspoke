#ifndef LANG_STR_H
#define LANG_STR_H

#include "vex.h"

/**
 * lang/str.h, the bounded string builder (the toString Law's engine).
 *
 * Str is the ONE place a bound is checked: every write is capped at `cap` and
 * flags `truncated` on a cut (the Cold-Strict, Hot-Minimal Validation Law's
 * Truncation-Never-Silent clause). Every class's toString / toStringStruct
 * builds through one Str and reports Str_isTruncated, so no class hand-rolls a
 * bounds check. Always null-terminated (a byte is reserved for the terminator).
 */

/**
 * utf8 *dest     - borrowed destination buffer
 * bytes cap      - total capacity (including the terminator)
 * bytes len      - Bytes written so far (excluding the terminator)
 * bool truncated - a write was cut
 */
typedef struct Str {
    utf8  *dest;
    bytes cap;
    bytes len;
    bool   truncated;
} Str;

/**
 * --- Constructors ---
 * Bind a destination. cap 0 (or a null dest) makes every write a no-op that
 * flags truncated.
 */
Str Str_2(utf8 *dest, bytes cap);
#define Str(...) CONSTRUCTOR_DISPATCH(Str, __VA_ARGS__)

/** --- Core functions (all bounded) --- */
fn Str_put(Str *s, string text); /** append a C string */
fn Str_putc(Str *s, utf8 c); /** append one utf8 */
fn Str_putQuoted(Str *s, string text); /** append "text" with \n/\t/\" escapes */
fn Str_printf(Str *s, string fmt, ...); /** bounded printf (cold path) */

/** --- Getters (the Symmetric Getter/Setter Completeness Law: null-safe) --- */
bool   Str_isTruncated(readonly Str *s);
bytes Str_length(readonly Str *s);
string Str_cstr(readonly Str *s); /** the written buffer (null-safe) */

#endif /** LANG_STR_H */

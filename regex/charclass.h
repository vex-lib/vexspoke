#ifndef REGEX_CHARCLASS_H
#define REGEX_CHARCLASS_H

#include "vex.h"

/**
 * regex/charclass.h, the RegexCharClass: one 256-bit bitmap, one bit per byte
 * value. Single Class Per File Law: RegexCharClass.
 *
 * A bracket expression and each of the \d \w \s families compile to one of
 * these, so a match-time membership test is a single bit read, no range list,
 * no ordering, no binary search. Case folding is applied when bits are added,
 * so the bitmap already contains both cases and the matcher folds nothing.
 */

/** Bytes in one bitmap (256 bits). */
#define REGEX_CLASS_BYTES 32u

/**
 * u8 bits[REGEX_CLASS_BYTES] - one bit per byte value
 */
typedef struct RegexCharClass {
    u8 bits[REGEX_CLASS_BYTES];
} RegexCharClass;

/** Zero every bit. */
fn RegexCharClass_clear(RegexCharClass *cls);

/** Set one byte, and its opposite ASCII case when insensitive is true. */
fn RegexCharClass_addByte(RegexCharClass *cls, u8 byte, bool insensitive);

/**
 * Set an inclusive byte range, folding both cases when insensitive is true.
 * lo > hi is refused (the caller validates ranges; this stays total).
 */
fn RegexCharClass_addRange(RegexCharClass *cls, u8 lo, u8 hi, bool insensitive);

/** Union one of the \d \D \w \W \s \S families; an unknown letter adds nothing. */
fn RegexCharClass_addPredefined(RegexCharClass *cls, utf8 letter);

/** True when letter names a predefined family (\d \D \w \W \s \S). */
bool RegexCharClass_isPredefined(utf8 letter);

/** Complement every bit. */
fn RegexCharClass_negate(RegexCharClass *cls);

/** Test one byte. */
bool RegexCharClass_test(readonly RegexCharClass *cls, u8 byte);

#endif

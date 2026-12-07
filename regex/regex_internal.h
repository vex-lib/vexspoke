#ifndef REGEX_INTERNAL_H
#define REGEX_INTERNAL_H

#include "vex.h"

/** Bounded text formatting buffer for Regex string projections. */
typedef struct RegexText {
    utf8 *dest;
    bytes cap;
    bytes used;
    bool truncated;
} RegexText;

/** Active thread list for the Pike VM regex engine. */
typedef struct RegexList {
    u32 *pc;
    u32 *cap;
    u32 *seen;
    u32 count;
    u32 capBase;
} RegexList;

#endif

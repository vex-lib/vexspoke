#ifndef REGEX_SPAN_H
#define REGEX_SPAN_H

#include "vex.h"

/**
 * regex/span.h, the RegexSpan value: a (start, end) byte-offset pair reported
 * by a match. Single Class Per File Law: RegexSpan, a stateless value with
 * three pure operations, no allocation, no engine-arena block, no lifetime.
 */

/** A span that did not participate (an unmatched capture group). */
#define REGEX_UNSET ((bytes) -1)

/**
 * A half-open byte range inside one subject. end is exclusive.
 *
 * bytes start - inclusive byte offset within the subject
 * bytes end   - exclusive byte offset
 */
typedef struct RegexSpan {
    bytes start;
    bytes end;
} RegexSpan;

/** The "did not participate" span (both ends REGEX_UNSET). */
RegexSpan RegexSpan_none();

/** True when both ends are set, i.e. the group took part in the match. */
bool RegexSpan_isSet(RegexSpan span);

/** end - start for a set, non-inverted span; 0 otherwise. */
bytes RegexSpan_length(RegexSpan span);

#endif

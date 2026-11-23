#ifndef SEARCH_CALC_INTERNAL_H
#define SEARCH_CALC_INTERNAL_H

#include "vex.h"

/** Stack-allocated recursive-descent expression parser cursor and error flag. */
typedef struct CalcParser {
    const utf8 *p;
    bool hasError;
} CalcParser;

#endif

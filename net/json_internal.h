#ifndef NET_JSON_INTERNAL_H
#define NET_JSON_INTERNAL_H

#include "vex.h"
#include "net/json.h"

/** Internal recursive-descent JSON parser state pairing document and text cursor. */
typedef struct Parser {
    JsonDoc *doc;
    const utf8 *p;
} Parser;

#endif

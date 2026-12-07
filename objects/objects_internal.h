#ifndef OBJECTS_INTERNAL_H
#define OBJECTS_INTERNAL_H

#include "vex.h"
#include <stdatomic.h>
#include "objects/choice.h"
#include "objects/future.h"
#include "objects/global.h"
#include "objects/local.h"

/** Single branch entry pairing an object pointer with its choice callback. */
typedef struct ChoiceSlot {
    u64 objectPtr;
    ChoiceCallback callback;
} ChoiceSlot;

/** Immutable deterministic choice dispatcher holding inline branch slots. */
struct Choice {
    bytes count;
    ChoiceSlot slots[];
};

/** Asynchronous single-assignment future state. */
struct Future {
    atomic_bool isGiven;
    u64 value;
};

/** Atomic 64-bit global wrapper state. */
struct Global {
    atomic_uint_least64_t value;
};

/** Thread-local slot table indexed by thread ID. */
struct Local {
    u64 *slots;
    bytes slotCap;
};

#endif

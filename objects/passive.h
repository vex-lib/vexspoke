#ifndef OBJECTS_PASSIVE_H
#define OBJECTS_PASSIVE_H

#include "vex.h"

/**
 * objects/passive.h, Lazy-evaluated / computed Passive object wrapper.
 * Ported from legacy objects/Passive.java.
 */

typedef u64 (*PassiveGetter)(any userdata);
typedef fn (*PassiveSetter)(u64 value, any userdata);

typedef struct Passive Passive;

/** Allocate a new Passive instance with lazy getter/setter hooks */
Passive *Passive_3(PassiveGetter getter, PassiveSetter setter, any userdata);

/** Free passive memory */

Passive *Passive_2(readonly Passive *init, bytes count);

#define Passive(...) CONSTRUCTOR_DISPATCH(Passive, __VA_ARGS__)

fn Passive_free(Passive *passive);

/** Accessors invoking lazy hooks */
u64 Passive_get(Passive *passive);
fn     Passive_set(Passive *passive, u64 value);

#endif

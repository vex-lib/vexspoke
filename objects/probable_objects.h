#ifndef OBJECTS_PROBABLE_OBJECTS_H
#define OBJECTS_PROBABLE_OBJECTS_H

#include "vex.h"
#include "objects/probable.h"

/**
 * objects/probable_objects.h, the ProbableObjects class, ported from
 * objects/ProbableObjects.java.
 *
 * A weighted pool: capacity choices, each with its own weight. The total weight
 * is tracked, each slot stores a running cumulative weight, and a draw picks a
 * random value in [0, total) then binary-searches the cumulative line.
 */

/**
 * u32 count       - active choices
 * u32 totalWeight - sum of all weights
 * u32 capacity    - maximum choices
 *
 * capacity slots of 16 Bytes: object(8) + cumulativeWeight(4) + weight(4)
 */
typedef struct ProbableObjects {
    u32 count;
    u32 totalWeight;
    u32 capacity;
    u32 pad;
    u8 slots[];
} ProbableObjects;

/**
 * Allocate an empty pool with room for capacity choices. Rejects capacities
 * that cannot fit the allocator's 32-bit payload length.
 */
ProbableObjects *ProbableObjects_1(bytes capacity);


/**
 * Clone one populated pool (including its slots), or create count empty
 * zero-capacity headers. Multiple populated pools cannot be represented as a
 * contiguous C array because each pool ends in a flexible array; rejected.
 */
ProbableObjects *ProbableObjects_2(readonly ProbableObjects *init, bytes count);

#define ProbableObjects(...) CONSTRUCTOR_DISPATCH(ProbableObjects, __VA_ARGS__)

fn ProbableObjects_free(ProbableObjects *po);

bytes ProbableObjects_size(ProbableObjects *po);
bytes ProbableObjects_capacity(ProbableObjects *po);
u32 ProbableObjects_totalWeight(ProbableObjects *po);

/**
 * Append a choice. Returns 0 without changing the pool if full or if the
 * cumulative u32 weight would overflow.
 */
i32 ProbableObjects_add(ProbableObjects *po, pointer object, u32 weight);

/** Append the object/weight of an existing Probable. */
i32 ProbableObjects_addProbable(ProbableObjects *po, readonly Probable *probable);

/** Slot accessors (used by Random.probablePool's binary search). */
pointer ProbableObjects_objectAt(ProbableObjects *po, bytes index);
u32 ProbableObjects_cumulativeAt(ProbableObjects *po, bytes index);
u32 ProbableObjects_weightAt(ProbableObjects *po, bytes index);

/** Draw a weighted object from the pool using the system RNG. */
pointer ProbableObjects_get(ProbableObjects *po);

#endif

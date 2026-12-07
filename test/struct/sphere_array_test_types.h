#ifndef VEXSPOKE_TEST_SPHERE_ARRAY_TYPES_H
#define VEXSPOKE_TEST_SPHERE_ARRAY_TYPES_H

#include "vex.h"

/** SphereArray walk verification counters for sphere_array_test.c. */
typedef struct SphereWalkStats {
    bytes count;
    bytes badDistance;
    bytes nullVoxel;
    bytes mismatchedOffset;
    i64 checksum;
} SphereWalkStats;

#endif

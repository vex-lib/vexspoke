#ifndef SECURITY_ARGON2_INTERNAL_H
#define SECURITY_ARGON2_INTERNAL_H

#include "vex.h"

/** Internal Argon2id parameter and work-memory instance. */
typedef struct Argon2Instance {
    u32 lanes;
    u32 passes;
    u32 memoryBlocks;
    u32 segmentLength;
    u32 laneLength;
    u32 type;
    u32 version;
    u64 *memory;
} Argon2Instance;

#endif

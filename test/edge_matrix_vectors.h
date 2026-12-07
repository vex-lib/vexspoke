#ifndef VEXSPOKE_TEST_EDGE_MATRIX_VECTORS_H
#define VEXSPOKE_TEST_EDGE_MATRIX_VECTORS_H

#include "vex.h"

#define EDGE_VEXSPOKE_PAIRWISE_COUNT 40u

/**
 * Generated t=2 pairwise covering array for preset 'vexspoke'.
 * Full (2+e)^k space: 8000 | 2^k core: 64 | pairwise vectors: 40.
 *
 * u8 ringModeMode   - 0=off_empty, 1=on_fifo_wrap, 2=cap_zero, 3=full_overflow, 4=mpmc_contention
 * u8 keyStateMode   - 0=off_idle, 1=on_press_release, 2=oob_keycode, 3=repeat_flood
 * u8 mouseStateMode - 0=off_idle, 1=on_move_click, 2=nan_coords, 3=inf_wheel, 4=oob_button
 * u8 touchStateMode - 0=off_none, 1=on_multi_touch, 2=max_touches_plus_1, 3=neg_id
 * u8 timeScaleMode  - 0=off_normal, 1=on_fast, 2=zero_dt, 3=neg_dt, 4=nan_dt
 * u8 vthreadOpMode  - 0=off_single, 1=on_spawn_join, 2=zero_timeout, 3=null_fn
 */
typedef struct VexspokeEdgeVector {
    u8 ringModeMode;
    u8 keyStateMode;
    u8 mouseStateMode;
    u8 touchStateMode;
    u8 timeScaleMode;
    u8 vthreadOpMode;
} VexspokeEdgeVector;

/**
 * Covering array of 40 t=2 pairwise vectors for preset 'vexspoke'.
 */
static readonly VexspokeEdgeVector g_vexspokeEdgePairwise[EDGE_VEXSPOKE_PAIRWISE_COUNT] = {
    { 3, 3, 0, 0, 2, 2 },
    { 1, 0, 2, 2, 3, 2 },
    { 1, 2, 4, 0, 1, 3 },
    { 0, 1, 0, 1, 0, 3 },
    { 0, 0, 1, 3, 1, 0 },
    { 4, 1, 4, 2, 2, 0 },
    { 1, 3, 3, 1, 4, 1 },
    { 2, 3, 1, 0, 0, 1 },
    { 2, 1, 3, 3, 1, 2 },
    { 4, 3, 2, 2, 4, 3 },
    { 3, 2, 2, 3, 3, 1 },
    { 2, 2, 1, 1, 3, 2 },
    { 4, 0, 0, 3, 0, 1 },
    { 0, 0, 4, 3, 2, 3 },
    { 1, 2, 3, 2, 3, 0 },
    { 0, 3, 3, 0, 3, 1 },
    { 4, 0, 4, 0, 4, 2 },
    { 3, 1, 4, 1, 1, 1 },
    { 3, 0, 1, 1, 0, 0 },
    { 2, 1, 2, 1, 2, 0 },
    { 3, 3, 0, 2, 1, 0 },
    { 2, 0, 1, 2, 4, 2 },
    { 1, 1, 1, 0, 2, 0 },
    { 0, 1, 4, 2, 3, 3 },
    { 3, 2, 2, 2, 0, 0 },
    { 0, 2, 1, 3, 4, 0 },
    { 1, 3, 4, 3, 0, 3 },
    { 1, 2, 0, 2, 4, 3 },
    { 4, 2, 1, 0, 3, 3 },
    { 4, 0, 3, 1, 2, 3 },
    { 2, 2, 0, 3, 2, 3 },
    { 0, 3, 3, 2, 0, 2 },
    { 0, 0, 2, 1, 1, 3 },
    { 0, 1, 0, 2, 4, 1 },
    { 2, 3, 0, 3, 3, 2 },
    { 3, 0, 3, 3, 4, 1 },
    { 2, 3, 4, 2, 2, 1 },
    { 3, 3, 0, 2, 1, 3 },
    { 4, 2, 4, 1, 1, 2 },
    { 0, 1, 2, 0, 3, 0 }
};

#endif

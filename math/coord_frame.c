#include "vex.h"
#include "math/coord_frame.h"

;;DEFINITION
/**
 * ============================================================================
 * DEFINITION: CoordFrame
 * ============================================================================
 * Defines and resolves the 12 canonical 3D coordinate frames formed by the
 * primary Up axis (+/- Y, +/- Z, +/- X) and handedness (Left vs Right). Each
 * frame resolves to a CoordBasis, an axis permutation plus per-component
 * sign, that maps canonical spatial axes (0 horizontal, 1 vertical, 2 depth)
 * to engine XYZ with branchless one-line indexing math. The basis and name
 * tables are static const data, so the class is procedural and allocation-
 * free; out-of-range frames fail closed to the default Y_UP_LEFT basis or
 * "UNKNOWN". Default frame is COORD_FRAME_Y_UP_LEFT (Unity convention).
 * ============================================================================
 */

;;OVERVIEW
/**
 * ============================================================================
 * CLASS: CoordFrame (math/coord_frame.c, defined in math/coord_frame.h)
 * ============================================================================
 * Defines and resolves the 12 canonical 3D coordinate frames based on Up axis
 * (+/- Y, +/- Z, +/- X) and Handedness (Left vs Right).
 *
 * Canonical spatial axes in memory:
 *   Axis 0 (Horizontal): Negative = Left,  Positive = Right
 *   Axis 1 (Vertical):   Negative = Down,  Positive = Up
 *   Axis 2 (Depth):      Negative = Back,  Positive = Front
 *
 * Default frame is COORD_FRAME_Y_UP_LEFT (Unity convention).
 *
 * STRUCT FIELDS (Mirroring math/coord_frame.h):
 * ----------------------------------------------------------------------------
 *   CoordBasis {
 *      axis[3]; // spatial component per XYZ (0=horizontal, 1=vertical, 2=depth)
 *      sign[3]; // +1 or -1 multiplier per component
 *   }
 *
 * FUNCTION REGISTRY:
 * ----------------------------------------------------------------------------
 * Core Functions:
 *   - CoordFrame_getBasis(frame)
 *   - CoordFrame_getAxisIndex(frame, xyzIndex)
 *   - CoordFrame_getAxisSign(frame, xyzIndex)
 *   - CoordFrame_isValid(frame)
 *   - CoordFrame_name(frame)
 * ============================================================================
 */

static const CoordBasis s_bases[COORD_FRAME_COUNT] = {
    /** 0: COORD_FRAME_Y_UP_LEFT (Unity: +Y Up, +X Right, +Z Front) */
    { .axis = {0, 1, 2}, .sign = { 1,  1,  1} },

    /** 1: COORD_FRAME_Y_UP_RIGHT (OpenGL/Vulkan eye space: +Y Up, +X Right, -Z Front) */
    { .axis = {0, 1, 2}, .sign = { 1,  1, -1} },

    /** 2: COORD_FRAME_Z_UP_LEFT (+Z Up, +Y Right, +X Front) */
    { .axis = {2, 0, 1}, .sign = { 1,  1,  1} },

    /** 3: COORD_FRAME_Z_UP_RIGHT (Unreal / Blender: +Z Up, +X Right, +Y Front) */
    { .axis = {0, 2, 1}, .sign = { 1,  1,  1} },

    /** 4: COORD_FRAME_X_UP_LEFT (+X Up, +Z Right, +Y Front) */
    { .axis = {1, 2, 0}, .sign = { 1,  1,  1} },

    /** 5: COORD_FRAME_X_UP_RIGHT (+X Up, +Y Right, +Z Front) */
    { .axis = {1, 0, 2}, .sign = { 1,  1,  1} },

    /** 6: COORD_FRAME_Y_DOWN_LEFT (-Y Up / Y Down, +X Right, +Z Front) */
    { .axis = {0, 1, 2}, .sign = { 1, -1,  1} },

    /** 7: COORD_FRAME_Y_DOWN_RIGHT (Vulkan canvas/screen: -Y Up / Y Down, +X Right, -Z Front) */
    { .axis = {0, 1, 2}, .sign = { 1, -1, -1} },

    /** 8: COORD_FRAME_Z_DOWN_LEFT (-Z Up / Z Down, +Y Right, +X Front) */
    { .axis = {2, 0, 1}, .sign = { 1,  1, -1} },

    /** 9: COORD_FRAME_Z_DOWN_RIGHT (-Z Up / Z Down, +X Right, +Y Front) */
    { .axis = {0, 2, 1}, .sign = { 1,  1, -1} },

    /** 10: COORD_FRAME_X_DOWN_LEFT (-X Up / X Down, +Z Right, +Y Front) */
    { .axis = {1, 2, 0}, .sign = {-1,  1,  1} },

    /** 11: COORD_FRAME_X_DOWN_RIGHT (-X Up / X Down, +Y Right, +Z Front) */
    { .axis = {1, 0, 2}, .sign = {-1,  1,  1} }
};

static const utf8 *s_names[COORD_FRAME_COUNT] = {
    "Y_UP_LEFT",
    "Y_UP_RIGHT",
    "Z_UP_LEFT",
    "Z_UP_RIGHT",
    "X_UP_LEFT",
    "X_UP_RIGHT",
    "Y_DOWN_LEFT",
    "Y_DOWN_RIGHT",
    "Z_DOWN_LEFT",
    "Z_DOWN_RIGHT",
    "X_DOWN_LEFT",
    "X_DOWN_RIGHT"
};

CoordBasis CoordFrame_getBasis(CoordFrame frame) {
    if ((u32) frame >= COORD_FRAME_COUNT) {
        return s_bases[COORD_FRAME_DEFAULT];
    }
    return s_bases[frame];
}

i32 CoordFrame_getAxisIndex(CoordFrame frame, i32 xyzIndex) {
    if ((u32) frame >= COORD_FRAME_COUNT || (u32) xyzIndex >= 3) {
        return 0;
    }
    return s_bases[frame].axis[xyzIndex];
}

f32 CoordFrame_getAxisSign(CoordFrame frame, i32 xyzIndex) {
    if ((u32) frame >= COORD_FRAME_COUNT || (u32) xyzIndex >= 3) {
        return 1.0f;
    }
    return (f32) s_bases[frame].sign[xyzIndex];
}

bool CoordFrame_isValid(u32 frame) {
    return frame < COORD_FRAME_COUNT;
}

const utf8 *CoordFrame_name(CoordFrame frame) {
    if ((u32) frame >= COORD_FRAME_COUNT) {
        return "UNKNOWN";
    }
    return s_names[frame];
}

vec3f CoordFrame_transferVec3f(CoordFrame from, CoordFrame to, vec3f v) {
    if (from == to)
        return v;
    CoordBasis bf = CoordFrame_getBasis(from);
    CoordBasis bt = CoordFrame_getBasis(to);
    f32 semantic[3] = { 0.0f, 0.0f, 0.0f };
    for (u32 i = 0; i < 3; i++) {
        semantic[bf.axis[i]] = v.data[i] * (f32) bf.sign[i];
    }
    return vec3f_3(
        semantic[bt.axis[0]] * (f32) bt.sign[0],
        semantic[bt.axis[1]] * (f32) bt.sign[1],
        semantic[bt.axis[2]] * (f32) bt.sign[2]
    );
}

vec3d CoordFrame_transferVec3d(CoordFrame from, CoordFrame to, vec3d v) {
    if (from == to)
        return v;
    CoordBasis bf = CoordFrame_getBasis(from);
    CoordBasis bt = CoordFrame_getBasis(to);
    d64 semantic[3] = { 0.0, 0.0, 0.0 };
    for (u32 i = 0; i < 3; i++) {
        semantic[bf.axis[i]] = v.data[i] * (d64) bf.sign[i];
    }
    return vec3d_3(
        semantic[bt.axis[0]] * (d64) bt.sign[0],
        semantic[bt.axis[1]] * (d64) bt.sign[1],
        semantic[bt.axis[2]] * (d64) bt.sign[2]
    );
}

#ifndef MATH_MATH_H
#define MATH_MATH_H

/**
 * math/math.h, THE math directory header.
 * One include for the math surface: coord_frame (agnostic coordinate-frame
 * mapping), strict_math, fast_math and the vex-math unified facade.
 * Sub-headers stay includable individually; this header is the door engine
 * code uses.
 */

#include "vex.h"
#include "math/coord_frame.h"
#include "math/strict_math.h"
#include "math/fast_math.h"
#include "math/vex-math.h"

#endif /** MATH_MATH_H */

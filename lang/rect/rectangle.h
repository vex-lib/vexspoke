#ifndef LANG_RECT_RECTANGLE_H
#define LANG_RECT_RECTANGLE_H

#include "vex.h"

/**
 * lang/rect/rectangle.h, Pixel-Space Rectangle.
 *
 * Single Class Per File Law: Rectangle.
 *
 * Axis-aligned rectangle in native pixel space (the Pixel Coordinate
 * Contract: the Graphics API, layout buffers and hit-testing all speak
 * native hardware pixels; -1..1 NDC exists only inside vertex shaders).
 * Floats allow sub-pixel precision (crisp-edge snapping happens in the
 * raster backends); integer positions use the Point class.
 *
 * Screen convention: +Y is DOWN (top-left origin, Y-down), matching
 * CoreAnimation/Vulkan/Direct drawables. x/y are the TOP-LEFT corner.
 * An empty rectangle is width <= 0 or height <= 0.
 */

/**
 * f32 x      - top-left x, native pixels
 * f32 y      - top-left y, native pixels (Y-down)
 * f32 width  - extent along +X, native pixels
 * f32 height - extent along +Y, native pixels
 */
typedef struct Rectangle {
    f32 x;
    f32 y;
    f32 width;
    f32 height;
} Rectangle;

#define RECTANGLE_BYTES 16u

/**
 * Constructors:
 * Rectangle()                , empty at origin
 * Rectangle(x, y, w, h)      , explicit rectangle bounds
 */
Rectangle *Rectangle_0();
Rectangle *Rectangle_4(f32 x, f32 y, f32 width, f32 height);
#define Rectangle(...) CONSTRUCTOR_DISPATCH(Rectangle, __VA_ARGS__)
fn Rectangle_free(Rectangle *r);

/** Setters */
fn Rectangle_setX(Rectangle *r, f32 x);
fn Rectangle_setY(Rectangle *r, f32 y);
fn Rectangle_setWidth(Rectangle *r, f32 width);
fn Rectangle_setHeight(Rectangle *r, f32 height);
fn Rectangle_set(Rectangle *r, f32 x, f32 y, f32 width, f32 height);

/** Getters (null-safe: 0 on null) */
f32 Rectangle_getX(readonly Rectangle *r);
f32 Rectangle_getY(readonly Rectangle *r);
f32 Rectangle_getWidth(readonly Rectangle *r);
f32 Rectangle_getHeight(readonly Rectangle *r);
f32 Rectangle_getLeft(readonly Rectangle *r);
f32 Rectangle_getTop(readonly Rectangle *r);
f32 Rectangle_getRight(readonly Rectangle *r);
f32 Rectangle_getBottom(readonly Rectangle *r);

/** Core functions (dest-last: (srcA, srcB, dest)) */
fn Rectangle_copy(readonly Rectangle *src, Rectangle *dest);
fn Rectangle_translate(readonly Rectangle *src, f32 dx, f32 dy, Rectangle *dest);
fn Rectangle_inflate(readonly Rectangle *src, f32 dx, f32 dy, Rectangle *dest);
fn Rectangle_inset(readonly Rectangle *src, f32 l, f32 t, f32 r, f32 b, Rectangle *dest);
fn Rectangle_intersection(readonly Rectangle *a, readonly Rectangle *b, Rectangle *dest);
fn Rectangle_merge(readonly Rectangle *a, readonly Rectangle *b, Rectangle *dest);

/** Predicates (null-safe: false on null) */
bool Rectangle_isEmpty(readonly Rectangle *r);
bool Rectangle_containsPoint(readonly Rectangle *r, f32 px, f32 py);
bool Rectangle_containsRect(readonly Rectangle *outer, readonly Rectangle *inner);
bool Rectangle_intersects(readonly Rectangle *a, readonly Rectangle *b);
bool Rectangle_equals(readonly Rectangle *a, readonly Rectangle *b);

#endif

#ifndef STRUCT_CIRCLE_ARRAY_H
#define STRUCT_CIRCLE_ARRAY_H

#include "vex.h"
#include "struct/collection.h"

/**
 * struct/circle_array.h, 2D Circular Matrix evaluated via the Pythagorean Theorem.
 *
 * Represents a 2D circle bounded by a square matrix of size (2*radius + 1)^2.
 * Valid cells satisfy: (gridX - radius)^2 + (gridY - radius)^2 <= radius^2.
 * Alternatively accessible via center-relative offsets (dx, dy) where dx^2 + dy^2 <= radius^2.
 */

/**
 * Collection collection - Base collection header (typeId, activeCount, etc.)
 * i32 radius            - Radius in cells
 * i32 diameter          - 2 * radius + 1
 */
;;CLASSNAME("CircleArray")
CLASS(CircleArray) {
    CollectionData base;
    i32    radius;
    i32    diameter;
};

static inline CircleArray CircleArray_zero()
{
    CircleArray out;
    out.id = 0;
    out.pointer = nullptr;
    return out;
}

/** Allocation: creates a CircleArray with radius and element class. */
CircleArray CircleArray_2(i32 radius, u32 elementClass);
CircleArray CircleArray_3(i32 radius, u32 elementClass, bytes stride);
#define CircleArray(...) CONSTRUCTOR_DISPATCH(CircleArray, __VA_ARGS__)
fn CircleArray_releaseBackingRaw(CircleArray self);
#define CircleArray_free(obj) ({ \
    CircleArray_releaseBackingRaw(obj); \
    Object_free(obj); \
})

i32 CircleArray_radius(CircleArray self);
i32 CircleArray_diameter(CircleArray self);
bytes  CircleArray_validCellCount(CircleArray self);

/** Pythagorean containment tests */
bool CircleArray_containsGrid(CircleArray self, i32 gridX, i32 gridY);
bool CircleArray_containsOffset(CircleArray self, i32 dx, i32 dy);
i64 CircleArray_distanceSquaredGrid(CircleArray self, i32 gridX, i32 gridY);
i64 CircleArray_distanceSquaredOffset(i32 dx, i32 dy);

/** Cell access by grid coordinates [0, diameter - 1] (get output first, set input last) */
bool CircleArray_getGrid(any dest, CircleArray self, i32 gridX, i32 gridY);
bool CircleArray_setGrid(CircleArray self, i32 gridX, i32 gridY, immutable src);

/** Cell access by center-relative offsets [-radius, radius] */
bool CircleArray_getOffset(any dest, CircleArray self, i32 dx, i32 dy);
bool CircleArray_setOffset(CircleArray self, i32 dx, i32 dy, immutable src);

/** Raw pointer to cell slot inside circular matrix (nullptr if outside circle or bounds) */
u8 *CircleArray_slotGrid(CircleArray self, i32 gridX, i32 gridY);
u8 *CircleArray_slotOffset(CircleArray self, i32 dx, i32 dy);

/** Iteration callback across all valid circular cells */
typedef fn (*CircleArrayCellFn)(i32 gridX, i32 gridY, i32 dx, i32 dy, immutable element, any userData);
fn CircleArray_forEach(CircleArray self, CircleArrayCellFn callback, any userData);

/** Typed C23 array-backed construction and slot access helpers. */
#define CircleArray_of(T, radius) CircleArray_3((radius), 0u, sizeof(T))
#define CircleArray_at(self, gx, gy) ((any) CircleArray_slotGrid((self), (gx), (gy)))
#define CircleArray_atOffset(self, dx, dy) ((any) CircleArray_slotOffset((self), (dx), (dy)))

#define CircleArray_putGrid(self, gx, gy, val)                                  \
    ({                                                                          \
        auto _vex_ca_pg_v = (val);                                              \
        CircleArray _vex_ca_pg_s = (self);                                      \
        (_vex_ca_pg_s.pointer                                                   \
         && sizeof(_vex_ca_pg_v) == Collection_stride(Collection_of(_vex_ca_pg_s))) \
            ? CircleArray_setGrid(_vex_ca_pg_s, (gx), (gy), &_vex_ca_pg_v)      \
            : false;                                                            \
    })

#define CircleArray_putOffset(self, dx, dy, val)                                \
    ({                                                                          \
        auto _vex_ca_po_v = (val);                                              \
        CircleArray _vex_ca_po_s = (self);                                      \
        (_vex_ca_po_s.pointer                                                   \
         && sizeof(_vex_ca_po_v) == Collection_stride(Collection_of(_vex_ca_po_s))) \
            ? CircleArray_setOffset(_vex_ca_po_s, (dx), (dy), &_vex_ca_po_v)    \
            : false;                                                            \
    })

#define CircleArray_getGridAs(self, gx, gy, T)                                  \
    ({                                                                          \
        typeof_unqual(T) _vex_ca_gg_out;                                        \
        memset(&_vex_ca_gg_out, 0, sizeof(_vex_ca_gg_out));                     \
        CircleArray _vex_ca_gg_s = (self);                                      \
        if(_vex_ca_gg_s.pointer                                                 \
           && sizeof(_vex_ca_gg_out) == Collection_stride(Collection_of(_vex_ca_gg_s))) \
            (discard) CircleArray_getGrid(&_vex_ca_gg_out, _vex_ca_gg_s, (gx), (gy)); \
        _vex_ca_gg_out;                                                         \
    })

#define CircleArray_getOffsetAs(self, dx, dy, T)                                \
    ({                                                                          \
        typeof_unqual(T) _vex_ca_go_out;                                        \
        memset(&_vex_ca_go_out, 0, sizeof(_vex_ca_go_out));                     \
        CircleArray _vex_ca_go_s = (self);                                      \
        if(_vex_ca_go_s.pointer                                                 \
           && sizeof(_vex_ca_go_out) == Collection_stride(Collection_of(_vex_ca_go_s))) \
            (discard) CircleArray_getOffset(&_vex_ca_go_out, _vex_ca_go_s, (dx), (dy)); \
        _vex_ca_go_out;                                                         \
    })

#endif

#ifndef STRUCT_SPHERE_ARRAY_H
#define STRUCT_SPHERE_ARRAY_H

#include "vex.h"
#include "struct/collection.h"

/**
 * struct/sphere_array.h, 3D Spherical Voxel Matrix evaluated via 3D Pythagorean Theorem.
 *
 * Represents a 3D spherical volume bounded by a cubic matrix of size (2*radius + 1)^3.
 * Valid voxels satisfy: (gx - r)^2 + (gy - r)^2 + (gz - r)^2 <= r^2.
 * Alternatively accessible via center-relative offsets (dx, dy, dz) where dx^2 + dy^2 + dz^2 <= r^2.
 */

/**
 * Collection collection - Base collection header (typeId, activeCount, etc.)
 * i32 radius            - Radius in voxels
 * i32 diameter          - 2 * radius + 1
 */
;;CLASSNAME("SphereArray")
CLASS(SphereArray) {
    CollectionData base;
    i32    radius;
    i32    diameter;
};

static inline SphereArray SphereArray_zero()
{
    SphereArray out;
    out.id = 0;
    out.pointer = nullptr;
    return out;
}

/** Allocation */
SphereArray SphereArray_2(i32 radius, u32 elementClass);
SphereArray SphereArray_3(i32 radius, u32 elementClass, bytes stride);
#define SphereArray(...) CONSTRUCTOR_DISPATCH(SphereArray, __VA_ARGS__)
fn SphereArray_releaseBackingRaw(SphereArray self);
#define SphereArray_free(obj) ({ \
    SphereArray_releaseBackingRaw(obj); \
    Object_free(obj); \
})

i32 SphereArray_radius(SphereArray self);
i32 SphereArray_diameter(SphereArray self);
bytes  SphereArray_validVoxelCount(SphereArray self);

/** 3D Pythagorean containment tests */
bool SphereArray_containsGrid(SphereArray self, i32 gx, i32 gy, i32 gz);
bool SphereArray_containsOffset(SphereArray self, i32 dx, i32 dy, i32 dz);
i64 SphereArray_distanceSquaredGrid(SphereArray self, i32 gx, i32 gy, i32 gz);
i64 SphereArray_distanceSquaredOffset(i32 dx, i32 dy, i32 dz);

/** Voxel access by grid coordinates [0, diameter - 1] (get output first, set input last) */
bool SphereArray_getGrid(any dest, SphereArray self, i32 gx, i32 gy, i32 gz);
bool SphereArray_setGrid(SphereArray self, i32 gx, i32 gy, i32 gz, immutable src);

/** Voxel access by center-relative offsets [-radius, radius] */
bool SphereArray_getOffset(any dest, SphereArray self, i32 dx, i32 dy, i32 dz);
bool SphereArray_setOffset(SphereArray self, i32 dx, i32 dy, i32 dz, immutable src);

u8 *SphereArray_slotGrid(SphereArray self, i32 gx, i32 gy, i32 gz);
u8 *SphereArray_slotOffset(SphereArray self, i32 dx, i32 dy, i32 dz);

/** Iteration callback across all valid spherical voxels */
typedef fn (*SphereArrayVoxelFn)(i32 gx, i32 gy, i32 gz, i32 dx, i32 dy, i32 dz, immutable voxel, any userData);
fn SphereArray_forEach(SphereArray self, SphereArrayVoxelFn callback, any userData);

/** Typed C23 array-backed construction and voxel access helpers. */
#define SphereArray_of(T, radius) SphereArray_3((radius), 0u, sizeof(T))
#define SphereArray_at(self, gx, gy, gz) ((any) SphereArray_slotGrid((self), (gx), (gy), (gz)))
#define SphereArray_atOffset(self, dx, dy, dz) ((any) SphereArray_slotOffset((self), (dx), (dy), (dz)))

#define SphereArray_putGrid(self, gx, gy, gz, val)                              \
    ({                                                                          \
        auto _vex_sa_pg_v = (val);                                              \
        SphereArray _vex_sa_pg_s = (self);                                      \
        (_vex_sa_pg_s.pointer                                                   \
         && sizeof(_vex_sa_pg_v) == Collection_stride(Collection_of(_vex_sa_pg_s))) \
            ? SphereArray_setGrid(_vex_sa_pg_s, (gx), (gy), (gz), &_vex_sa_pg_v) \
            : false;                                                            \
    })

#define SphereArray_putOffset(self, dx, dy, dz, val)                            \
    ({                                                                          \
        auto _vex_sa_po_v = (val);                                              \
        SphereArray _vex_sa_po_s = (self);                                      \
        (_vex_sa_po_s.pointer                                                   \
         && sizeof(_vex_sa_po_v) == Collection_stride(Collection_of(_vex_sa_po_s))) \
            ? SphereArray_setOffset(_vex_sa_po_s, (dx), (dy), (dz), &_vex_sa_po_v) \
            : false;                                                            \
    })

#define SphereArray_getGridAs(self, gx, gy, gz, T)                              \
    ({                                                                          \
        typeof_unqual(T) _vex_sa_gg_out;                                        \
        memset(&_vex_sa_gg_out, 0, sizeof(_vex_sa_gg_out));                     \
        SphereArray _vex_sa_gg_s = (self);                                      \
        if(_vex_sa_gg_s.pointer                                                 \
           && sizeof(_vex_sa_gg_out) == Collection_stride(Collection_of(_vex_sa_gg_s))) \
            (discard) SphereArray_getGrid(&_vex_sa_gg_out, _vex_sa_gg_s, (gx), (gy), (gz)); \
        _vex_sa_gg_out;                                                         \
    })

#define SphereArray_getOffsetAs(self, dx, dy, dz, T)                            \
    ({                                                                          \
        typeof_unqual(T) _vex_sa_go_out;                                        \
        memset(&_vex_sa_go_out, 0, sizeof(_vex_sa_go_out));                     \
        SphereArray _vex_sa_go_s = (self);                                      \
        if(_vex_sa_go_s.pointer                                                 \
           && sizeof(_vex_sa_go_out) == Collection_stride(Collection_of(_vex_sa_go_s))) \
            (discard) SphereArray_getOffset(&_vex_sa_go_out, _vex_sa_go_s, (dx), (dy), (dz)); \
        _vex_sa_go_out;                                                         \
    })

#endif

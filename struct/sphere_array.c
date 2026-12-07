#include "vex.h"
#include "nio/mem.h"

#include "struct/sphere_array.h"
#include "struct/stride.h"
#include "oop/vexspoke_type.h"
#include "struct/exhaustion.h"
#include "nio/vexspoke_memory.h"

;;DEFINITION
/**
 * ============================================================================
 * DEFINITION: SphereArray
 * ============================================================================
 * 3D spherical voxel matrix evaluated via the 3D Pythagorean theorem: a cubic
 * bounding volume of (2*radius + 1)^3 voxels where only cells whose Euclidean
 * distance from center satisfies dx^2 + dy^2 + dz^2 <= radius^2 are valid.
 * A Collection header plus a flat data buffer hold the voxels; the active
 * count is precomputed at construction so iteration never re-tests the whole
 * cube. Grid accessors address voxels by [0, diameter) coordinates and offset
 * accessors by center-relative [-radius, radius] deltas; both bounds-check
 * before touching memory. forEach walks only the valid spherical shell.
 * ============================================================================
 */

;;OVERVIEW
/**
 * ============================================================================
 * CLASS: SphereArray (struct/sphere_array.c)
 * ============================================================================
 * 3D Spherical Voxel Matrix evaluated via the 3D Pythagorean Theorem.
 *
 * Encapsulates a cubic bounding voxel volume of size (2*radius + 1)^3 where
 * only voxels whose Euclidean distance from center satisfies:
 * dx^2 + dy^2 + dz^2 <= radius^2
 * are considered valid and accessible.
 *
 * STRUCT FIELDS (Mirroring struct/sphere_array.h):
 * ----------------------------------------------------------------------------
 *   SphereArray {
 *     Collection collection; // base collection header (typeId, activeCount, stride, data)
 *     i32 radius;        // radius in voxels
 *     i32 diameter;      // 2 * radius + 1
 *   }
 *
 * FUNCTION REGISTRY:
 * ----------------------------------------------------------------------------
 * Constructors:
 *   - SphereArray(radius, elementClass)
 *   - SphereArray(radius, elementClass, stride)
 *
 * Core Functions:
 *   - SphereArray_free(self)
 *   - SphereArray_containsGrid(self, gx, gy, gz)
 *   - SphereArray_containsOffset(self, dx, dy, dz)
 *   - SphereArray_distanceSquaredGrid(self, gx, gy, gz)
 *   - SphereArray_distanceSquaredOffset(dx, dy, dz)
 *   - SphereArray_slotGrid(self, gx, gy, gz)
 *   - SphereArray_slotOffset(self, dx, dy, dz)
 *   - SphereArray_getGrid(dest, self, gx, gy, gz)
 *   - SphereArray_setGrid(self, gx, gy, gz, src)
 *   - SphereArray_getOffset(dest, self, dx, dy, dz)
 *   - SphereArray_setOffset(self, dx, dy, dz, src)
 *   - SphereArray_forEach(self, callback, userData)
 *
 * Private Core Functions: (.c static)
 *   - SphereArray_index(gx, gy, gz, diameter)
 *
 * Getters:
 *   - SphereArray_radius(self)
 *   - SphereArray_diameter(self)
 *   - SphereArray_validVoxelCount(self)
 * ============================================================================
 */


;;GETTER
static inline u32 Collection_activeCountRaw(readonly CollectionData *s)
{
    return (*s).activeCount;
}
;;SETTER
static inline fn Collection_setActiveCountRaw(CollectionData *s, u32 v)
{
    (*s).activeCount = v;
}
;;SETTER
static inline fn Collection_setCapacityRaw(CollectionData *s, u32 v)
{
    (*s).capacity = v;
}
;;GETTER
static inline u8 * Collection_dataRaw(readonly CollectionData *s)
{
    return (*s).data;
}
;;SETTER
static inline fn Collection_setDataRaw(CollectionData *s, u8 * v)
{
    (*s).data = v;
}
;;SETTER
static inline fn Collection_setElementClassRaw(CollectionData *s, u32 v)
{
    (*s).elementClass = v;
}
;;SETTER
static inline fn Collection_setExhaustionCountRaw(CollectionData *s, u64 v)
{
    (*s).exhaustionCount = v;
}
;;SETTER
static inline fn Collection_setExhaustionReportedRaw(CollectionData *s, bool v)
{
    (*s).exhaustionReported = v;
}
;;SETTER
static inline fn Collection_setHeadRaw(CollectionData *s, u32 v)
{
    (*s).head = v;
}
;;GETTER
static inline u32 Collection_strideRaw(readonly CollectionData *s)
{
    return (*s).stride;
}
;;SETTER
static inline fn Collection_setStrideRaw(CollectionData *s, u32 v)
{
    (*s).stride = v;
}
;;SETTER
static inline fn Collection_setTypeIdRaw(CollectionData *s, u64 v)
{
    (*s).typeId = v;
}

;;GETTER
static inline readonly CollectionData *SphereArray_collectionConst(SphereArray self)
{
    SphereArrayData *x = self.pointer;
    if(!x || x == FREED)
        return nullptr;

    return &(*x).base;
}
;;GETTER
static inline CollectionData *SphereArray_collectionMut(SphereArray self)
{
    SphereArrayData *x = self.pointer;
    if(!x || x == FREED)
        return nullptr;

    return &(*x).base;
}
;;GETTER
static inline i32 SphereArray_diameterRaw(SphereArray self)
{
    SphereArrayData *x = self.pointer;
    if(!x || x == FREED)
        return 0;

    return (*x).diameter;
}
;;SETTER
static inline fn SphereArray_setDiameter(SphereArray self, i32 v)
{
    SphereArrayData *x = self.pointer;
    if(!x || x == FREED)
        return;

    (*x).diameter = v;
}
;;GETTER
static inline i32 SphereArray_radiusRaw(SphereArray self)
{
    SphereArrayData *x = self.pointer;
    if(!x || x == FREED)
        return 0;

    return (*x).radius;
}
;;SETTER
static inline fn SphereArray_setRadius(SphereArray self, i32 v)
{
    SphereArrayData *x = self.pointer;
    if(!x || x == FREED)
        return;

    (*x).radius = v;
}

SphereArray SphereArray_3(i32 radius, u32 elementClass, bytes stride) {
    if (radius < 0)
        return SphereArray_zero();
    i32 diameter = 2 * radius + 1;
    bytes totalVoxels = (bytes) diameter * (bytes) diameter * (bytes) diameter;
    bytes dataBytes = totalVoxels * stride;

    SphereArrayData *dataPtr = (SphereArrayData*) Memory_alloc(TYPE_SPHERE_ARRAY, Vexspoke_arena(), sizeof(SphereArrayData));
    if (dataPtr == nullptr) {
        (discard) Struct_reportConstructionExhaustion("sphere_array", sizeof(SphereArrayData));
        return SphereArray_zero();
    }

    u8 *data = (u8*) MemoryArena_alloc(Vexspoke_arena(), TYPE_BYTE_ARRAY, dataBytes);
    if (data == nullptr) {
        (discard) Struct_reportConstructionExhaustion("sphere_array", dataBytes);
        MemoryArena_free(Vexspoke_arena(), dataPtr);
        return SphereArray_zero();
    }
    memset(data, 0, dataBytes);

    SphereArray self;
    self.id = TYPE_SPHERE_ARRAY;
    self.pointer = dataPtr;

    CollectionData *coll = SphereArray_collectionMut(self);
    Collection_setTypeIdRaw(coll, TYPE_SPHERE_ARRAY);
    Collection_setElementClassRaw(coll, elementClass);
    Collection_setStrideRaw(coll, (u32) stride);
    Collection_setCapacityRaw(coll, (u32) totalVoxels);
    Collection_setHeadRaw(coll, 0);
    Collection_setExhaustionCountRaw(coll, 0);
    Collection_setExhaustionReportedRaw(coll, false);
    Collection_setDataRaw(coll, data);
    SphereArray_setRadius(self, radius);
    SphereArray_setDiameter(self, diameter);

    i64 rSq = (i64) radius * (i64) radius;
    u32 active = 0;
    for (i32 gz = 0; gz < diameter; gz++) {
        i64 dz = (i64) gz - (i64) radius;
        i64 dzSq = dz * dz;
        for (i32 gy = 0; gy < diameter; gy++) {
            i64 dy = (i64) gy - (i64) radius;
            i64 dyzSq = dzSq + dy * dy;
            if (dyzSq > rSq)
                continue;
            for (i32 gx = 0; gx < diameter; gx++) {
                i64 dx = (i64) gx - (i64) radius;
                if (dyzSq + dx * dx <= rSq)
                    active++;
            }
        }
    }
    Collection_setActiveCountRaw(coll, active);

    return self;
}

SphereArray SphereArray_2(i32 radius, u32 elementClass) {
    bytes stride = Stride_get(elementClass);
    if (stride == 0)
        stride = 8;
    return SphereArray_3(radius, elementClass, stride);
}

fn SphereArray_releaseBackingRaw(SphereArray self) {
    SphereArrayData *x = self.pointer;
    if (!x || x == FREED)
        return;
    CollectionData *coll = SphereArray_collectionMut(self);
    if (Collection_dataRaw(coll) != nullptr) {
        MemoryArena_free(Vexspoke_arena(), Collection_dataRaw(coll));
        Collection_setDataRaw(coll, nullptr);
    }
}

i32 SphereArray_radius(SphereArray self) {
    if (!self.pointer || self.pointer == FREED)
        return 0;
    return SphereArray_radiusRaw(self);
}

i32 SphereArray_diameter(SphereArray self) {
    if (!self.pointer || self.pointer == FREED)
        return 0;
    return SphereArray_diameterRaw(self);
}

bytes SphereArray_validVoxelCount(SphereArray self) {
    if (!self.pointer || self.pointer == FREED)
        return 0;
    readonly CollectionData *coll = SphereArray_collectionConst(self);
    return (bytes) Collection_activeCountRaw(coll);
}

i64 SphereArray_distanceSquaredOffset(i32 dx, i32 dy, i32 dz) {
    i64 x = (i64) dx;
    i64 y = (i64) dy;
    i64 z = (i64) dz;
    return x * x + y * y + z * z;
}

i64 SphereArray_distanceSquaredGrid(SphereArray self, i32 gx, i32 gy, i32 gz) {
    if (!self.pointer || self.pointer == FREED)
        return -1;
    i64 dx = (i64) gx - (i64) SphereArray_radius(self);
    i64 dy = (i64) gy - (i64) SphereArray_radius(self);
    i64 dz = (i64) gz - (i64) SphereArray_radius(self);
    return dx * dx + dy * dy + dz * dz;
}

bool SphereArray_containsOffset(SphereArray self, i32 dx, i32 dy, i32 dz) {
    if (!self.pointer || self.pointer == FREED)
        return false;
    i32 r = SphereArray_radius(self);
    if (dx < -r || dx > r || dy < -r || dy > r || dz < -r || dz > r)
        return false;
    i64 distSq = SphereArray_distanceSquaredOffset(dx, dy, dz);
    i64 rSq = (i64) r * (i64) r;
    return distSq <= rSq;
}

bool SphereArray_containsGrid(SphereArray self, i32 gx, i32 gy, i32 gz) {
    if (!self.pointer || self.pointer == FREED)
        return false;
    i32 d = SphereArray_diameter(self);
    if (gx < 0 || gx >= d || gy < 0 || gy >= d || gz < 0 || gz >= d)
        return false;
    i64 distSq = SphereArray_distanceSquaredGrid(self, gx, gy, gz);
    i64 rSq = (i64) SphereArray_radius(self) * (i64) SphereArray_radius(self);
    return distSq <= rSq;
}

static inline bytes SphereArray_index(i32 gx, i32 gy, i32 gz, i32 diameter) {
    bytes d = (bytes) diameter;
    return ((bytes) gz * d * d) + ((bytes) gy * d) + (bytes) gx;
}

u8 *SphereArray_slotGrid(SphereArray self, i32 gx, i32 gy, i32 gz) {
    if (!SphereArray_containsGrid(self, gx, gy, gz))
        return nullptr;
    bytes idx = SphereArray_index(gx, gy, gz, SphereArray_diameter(self));
    readonly CollectionData *coll = SphereArray_collectionConst(self);
    return Collection_dataRaw(coll) + (idx * (bytes) Collection_strideRaw(coll));
}

u8 *SphereArray_slotOffset(SphereArray self, i32 dx, i32 dy, i32 dz) {
    if (!self.pointer || self.pointer == FREED)
        return nullptr;
    i32 gx = dx + SphereArray_radius(self);
    i32 gy = dy + SphereArray_radius(self);
    i32 gz = dz + SphereArray_radius(self);
    return SphereArray_slotGrid(self, gx, gy, gz);
}

bool SphereArray_getGrid(any dest, SphereArray self, i32 gx, i32 gy, i32 gz) {
    if (!self.pointer || self.pointer == FREED || dest == nullptr)
        return false;
    if (!SphereArray_containsGrid(self, gx, gy, gz))
        return false;
    bytes idx = SphereArray_index(gx, gy, gz, SphereArray_diameter(self));
    readonly CollectionData *coll = SphereArray_collectionConst(self);
    bytes stride = (bytes) Collection_strideRaw(coll);
    readonly u8 *src = Collection_dataRaw(coll) + (idx * stride);
    memcpy(dest, src, stride);
    return true;
}

bool SphereArray_setGrid(SphereArray self, i32 gx, i32 gy, i32 gz, immutable src) {
    if (!self.pointer || self.pointer == FREED || src == nullptr)
        return false;
    if (!SphereArray_containsGrid(self, gx, gy, gz))
        return false;
    bytes idx = SphereArray_index(gx, gy, gz, SphereArray_diameter(self));
    CollectionData *coll = SphereArray_collectionMut(self);
    bytes stride = (bytes) Collection_strideRaw(coll);
    u8 *dest = Collection_dataRaw(coll) + (idx * stride);
    memcpy(dest, src, stride);
    return true;
}

bool SphereArray_getOffset(any dest, SphereArray self, i32 dx, i32 dy, i32 dz) {
    if (!self.pointer || self.pointer == FREED)
        return false;
    i32 gx = dx + SphereArray_radius(self);
    i32 gy = dy + SphereArray_radius(self);
    i32 gz = dz + SphereArray_radius(self);
    return SphereArray_getGrid(dest, self, gx, gy, gz);
}

bool SphereArray_setOffset(SphereArray self, i32 dx, i32 dy, i32 dz, immutable src) {
    if (!self.pointer || self.pointer == FREED)
        return false;
    i32 gx = dx + SphereArray_radius(self);
    i32 gy = dy + SphereArray_radius(self);
    i32 gz = dz + SphereArray_radius(self);
    return SphereArray_setGrid(self, gx, gy, gz, src);
}

fn SphereArray_forEach(SphereArray self, SphereArrayVoxelFn callback, any userData) {
    if (!self.pointer || self.pointer == FREED || callback == nullptr)
        return;
    i32 r = SphereArray_radius(self);
    i32 d = SphereArray_diameter(self);
    i64 rSq = (i64) r * (i64) r;
    readonly CollectionData *coll = SphereArray_collectionConst(self);
    bytes stride = (bytes) Collection_strideRaw(coll);
    for (i32 gz = 0; gz < d; gz++) {
        i32 dz = gz - r;
        i64 dzSq = (i64) dz * (i64) dz;
        for (i32 gy = 0; gy < d; gy++) {
            i32 dy = gy - r;
            i64 dyzSq = dzSq + ((i64) dy * (i64) dy);
            if (dyzSq > rSq)
                continue;
            for (i32 gx = 0; gx < d; gx++) {
                i32 dx = gx - r;
                if (dyzSq + ((i64) dx * (i64) dx) <= rSq) {
                    bytes idx = SphereArray_index(gx, gy, gz, d);
                    readonly u8 *voxel = Collection_dataRaw(coll) + (idx * stride);
                    callback(gx, gy, gz, dx, dy, dz, voxel, userData);
                }
            }
        }
    }
}

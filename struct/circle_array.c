#include "vex.h"
#include "nio/mem.h"

#include "struct/circle_array.h"
#include "struct/stride.h"
#include "oop/vexspoke_type.h"
#include "struct/exhaustion.h"
#include "nio/vexspoke_memory.h"

;;DEFINITION
/**
 * ============================================================================
 * DEFINITION: CircleArray
 * ============================================================================
 * 2D circular matrix evaluated via the Pythagorean Theorem. Encapsulates a
 * square bounding grid of size (2*radius + 1)^2 where only cells whose
 * Euclidean distance from the center satisfies dx^2 + dy^2 <= radius^2 are
 * valid and accessible. Arena-allocated: the CircleArray embeds a Collection
 * header and owns a flat byte data buffer with per-element stride, so cell
 * access is index math into one contiguous block with zero pointer chasing.
 * ============================================================================
 */

;;OVERVIEW
/**
 * ============================================================================
 * CLASS: CircleArray (struct/circle_array.c)
 * ============================================================================
 * 2D Circular Matrix evaluated via the Pythagorean Theorem.
 *
 * Encapsulates a square bounding grid of size (2*radius + 1)^2 where only cells
 * whose Euclidean distance from the center satisfies dx^2 + dy^2 <= radius^2
 * are considered valid and accessible.
 *
 * STRUCT FIELDS (Mirroring struct/circle_array.h + struct/collection.h):
 * ----------------------------------------------------------------------------
 *   CircleArray {
 *     Collection collection; // base collection header (typeId, activeCount, etc.)
 *     i32    radius;     // radius in cells
 *     i32    diameter;   // 2 * radius + 1
 *   }
 *   Collection {
 *     u64 typeId;       // mirror of the block-header type (for debug)
 *     u32 activeCount;  // number of live elements
 *     u32 elementClass; // class of elements (Map: key class)
 *     u32 stride;       // Bytes per element (Map: val class)
 *     u32 capacity;     // element capacity (or slot capacity)
 *     u32 head;         // circular head index (Deque/Queue); else 0
 *     u8 *data;         // element / slot buffer
 *   }
 *
 * FUNCTION REGISTRY:
 * ----------------------------------------------------------------------------
 * Public Constructors: (.h)
 *   - CircleArray(radius, elementClass)
 *   - CircleArray(radius, elementClass, stride)
 *
 * Public Core Functions: (.h)
 *   - CircleArray_free(self)
 *   - CircleArray_radius(self)
 *   - CircleArray_diameter(self)
 *   - CircleArray_validCellCount(self)
 *   - CircleArray_containsGrid(self, gridX, gridY)
 *   - CircleArray_containsOffset(self, dx, dy)
 *   - CircleArray_distanceSquaredGrid(self, gridX, gridY)
 *   - CircleArray_distanceSquaredOffset(dx, dy)
 *   - CircleArray_getGrid(dest, self, gridX, gridY)
 *   - CircleArray_setGrid(self, gridX, gridY, src)
 *   - CircleArray_getOffset(dest, self, dx, dy)
 *   - CircleArray_setOffset(self, dx, dy, src)
 *   - CircleArray_slotGrid(self, gridX, gridY)
 *   - CircleArray_slotOffset(self, dx, dy)
 *   - CircleArray_forEach(self, callback, userData)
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
static inline readonly CollectionData *CircleArray_collectionConst(CircleArray self)
{
    CircleArrayData *x = self.pointer;
    if(!x || x == FREED)
        return nullptr;

    return &(*x).base;
}
;;GETTER
static inline CollectionData *CircleArray_collectionMut(CircleArray self)
{
    CircleArrayData *x = self.pointer;
    if(!x || x == FREED)
        return nullptr;

    return &(*x).base;
}
;;GETTER
static inline i32 CircleArray_diameterRaw(CircleArray self)
{
    CircleArrayData *x = self.pointer;
    if(!x || x == FREED)
        return 0;

    return (*x).diameter;
}
;;SETTER
static inline fn CircleArray_setDiameter(CircleArray self, i32 v)
{
    CircleArrayData *x = self.pointer;
    if(!x || x == FREED)
        return;

    (*x).diameter = v;
}
;;GETTER
static inline i32 CircleArray_radiusRaw(CircleArray self)
{
    CircleArrayData *x = self.pointer;
    if(!x || x == FREED)
        return 0;

    return (*x).radius;
}
;;SETTER
static inline fn CircleArray_setRadius(CircleArray self, i32 v)
{
    CircleArrayData *x = self.pointer;
    if(!x || x == FREED)
        return;

    (*x).radius = v;
}

CircleArray CircleArray_3(i32 radius, u32 elementClass, bytes stride) {
    if (radius < 0)
        return CircleArray_zero();
    i32 diameter = 2 * radius + 1;
    bytes totalCells = (bytes) diameter * (bytes) diameter;
    bytes dataBytes = totalCells * stride;

    CircleArrayData *dataPtr = (CircleArrayData*) Memory_alloc(TYPE_CIRCLE_ARRAY, Vexspoke_arena(), sizeof(CircleArrayData));
    if (dataPtr == nullptr) {
        (discard) Struct_reportConstructionExhaustion("circle_array", sizeof(CircleArrayData));
        return CircleArray_zero();
    }

    u8 *data = (u8*) MemoryArena_alloc(Vexspoke_arena(), TYPE_BYTE_ARRAY, dataBytes);
    if (data == nullptr) {
        (discard) Struct_reportConstructionExhaustion("circle_array", dataBytes);
        MemoryArena_free(Vexspoke_arena(), dataPtr);
        return CircleArray_zero();
    }
    memset(data, 0, dataBytes);

    CircleArray self;
    self.id = TYPE_CIRCLE_ARRAY;
    self.pointer = dataPtr;

    CollectionData *coll = CircleArray_collectionMut(self);
    Collection_setTypeIdRaw(coll, TYPE_CIRCLE_ARRAY);
    Collection_setElementClassRaw(coll, elementClass);
    Collection_setStrideRaw(coll, (u32) stride);
    Collection_setCapacityRaw(coll, (u32) totalCells);
    Collection_setHeadRaw(coll, 0);
    Collection_setExhaustionCountRaw(coll, 0);
    Collection_setExhaustionReportedRaw(coll, false);
    Collection_setDataRaw(coll, data);
    CircleArray_setRadius(self, radius);
    CircleArray_setDiameter(self, diameter);

    i64 rSq = (i64) radius * (i64) radius;
    u32 active = 0;
    for (i32 gy = 0; gy < diameter; gy++) {
        i64 dy = (i64) gy - (i64) radius;
        for (i32 gx = 0; gx < diameter; gx++) {
            i64 dx = (i64) gx - (i64) radius;
            if (dx * dx + dy * dy <= rSq)
                active++;
        }
    }
    Collection_setActiveCountRaw(coll, active);

    return self;
}

CircleArray CircleArray_2(i32 radius, u32 elementClass) {
    bytes stride = Stride_get(elementClass);
    if (stride == 0)
        stride = 8;
    return CircleArray_3(radius, elementClass, stride);
}

fn CircleArray_releaseBackingRaw(CircleArray self) {
    CircleArrayData *x = self.pointer;
    if (!x || x == FREED)
        return;
    CollectionData *coll = CircleArray_collectionMut(self);
    if (Collection_dataRaw(coll) != nullptr) {
        MemoryArena_free(Vexspoke_arena(), Collection_dataRaw(coll));
        Collection_setDataRaw(coll, nullptr);
    }
}

i32 CircleArray_radius(CircleArray self) {
    if (!self.pointer || self.pointer == FREED)
        return 0;
    return CircleArray_radiusRaw(self);
}

i32 CircleArray_diameter(CircleArray self) {
    if (!self.pointer || self.pointer == FREED)
        return 0;
    return CircleArray_diameterRaw(self);
}

bytes CircleArray_validCellCount(CircleArray self) {
    if (!self.pointer || self.pointer == FREED)
        return 0;
    readonly CollectionData *coll = CircleArray_collectionConst(self);
    return (bytes) Collection_activeCountRaw(coll);
}

i64 CircleArray_distanceSquaredOffset(i32 dx, i32 dy) {
    i64 x = (i64) dx;
    i64 y = (i64) dy;
    return x * x + y * y;
}

i64 CircleArray_distanceSquaredGrid(CircleArray self, i32 gridX, i32 gridY) {
    if (!self.pointer || self.pointer == FREED)
        return -1;
    i64 dx = (i64) gridX - (i64) CircleArray_radius(self);
    i64 dy = (i64) gridY - (i64) CircleArray_radius(self);
    return dx * dx + dy * dy;
}

bool CircleArray_containsOffset(CircleArray self, i32 dx, i32 dy) {
    if (!self.pointer || self.pointer == FREED)
        return false;
    i32 r = CircleArray_radius(self);
    if (dx < -r || dx > r || dy < -r || dy > r)
        return false;
    i64 distSq = CircleArray_distanceSquaredOffset(dx, dy);
    i64 rSq = (i64) r * (i64) r;
    return distSq <= rSq;
}

bool CircleArray_containsGrid(CircleArray self, i32 gridX, i32 gridY) {
    if (!self.pointer || self.pointer == FREED)
        return false;
    i32 d = CircleArray_diameter(self);
    if (gridX < 0 || gridX >= d || gridY < 0 || gridY >= d)
        return false;
    i64 distSq = CircleArray_distanceSquaredGrid(self, gridX, gridY);
    i64 rSq = (i64) CircleArray_radius(self) * (i64) CircleArray_radius(self);
    return distSq <= rSq;
}

u8 *CircleArray_slotGrid(CircleArray self, i32 gridX, i32 gridY) {
    if (!CircleArray_containsGrid(self, gridX, gridY))
        return nullptr;
    bytes index = (bytes) gridY * (bytes) CircleArray_diameter(self) + (bytes) gridX;
    readonly CollectionData *coll = CircleArray_collectionConst(self);
    return Collection_dataRaw(coll) + (index * (bytes) Collection_strideRaw(coll));
}

u8 *CircleArray_slotOffset(CircleArray self, i32 dx, i32 dy) {
    if (!self.pointer || self.pointer == FREED)
        return nullptr;
    i32 gridX = dx + CircleArray_radius(self);
    i32 gridY = dy + CircleArray_radius(self);
    return CircleArray_slotGrid(self, gridX, gridY);
}

bool CircleArray_getGrid(any dest, CircleArray self, i32 gridX, i32 gridY) {
    if (!self.pointer || self.pointer == FREED || dest == nullptr)
        return false;
    if (!CircleArray_containsGrid(self, gridX, gridY))
        return false;
    bytes index = (bytes) gridY * (bytes) CircleArray_diameter(self) + (bytes) gridX;
    readonly CollectionData *coll = CircleArray_collectionConst(self);
    bytes stride = (bytes) Collection_strideRaw(coll);
    readonly u8 *src = Collection_dataRaw(coll) + (index * stride);
    memcpy(dest, src, stride);
    return true;
}

bool CircleArray_setGrid(CircleArray self, i32 gridX, i32 gridY, immutable src) {
    if (!self.pointer || self.pointer == FREED || src == nullptr)
        return false;
    if (!CircleArray_containsGrid(self, gridX, gridY))
        return false;
    bytes index = (bytes) gridY * (bytes) CircleArray_diameter(self) + (bytes) gridX;
    CollectionData *coll = CircleArray_collectionMut(self);
    bytes stride = (bytes) Collection_strideRaw(coll);
    u8 *dest = Collection_dataRaw(coll) + (index * stride);
    memcpy(dest, src, stride);
    return true;
}

bool CircleArray_getOffset(any dest, CircleArray self, i32 dx, i32 dy) {
    if (!self.pointer || self.pointer == FREED)
        return false;
    i32 gridX = dx + CircleArray_radius(self);
    i32 gridY = dy + CircleArray_radius(self);
    return CircleArray_getGrid(dest, self, gridX, gridY);
}

bool CircleArray_setOffset(CircleArray self, i32 dx, i32 dy, immutable src) {
    if (!self.pointer || self.pointer == FREED)
        return false;
    i32 gridX = dx + CircleArray_radius(self);
    i32 gridY = dy + CircleArray_radius(self);
    return CircleArray_setGrid(self, gridX, gridY, src);
}

fn CircleArray_forEach(CircleArray self, CircleArrayCellFn callback, any userData) {
    if (!self.pointer || self.pointer == FREED || callback == nullptr)
        return;
    i32 r = CircleArray_radius(self);
    i32 d = CircleArray_diameter(self);
    i64 rSq = (i64) r * (i64) r;
    readonly CollectionData *coll = CircleArray_collectionConst(self);
    bytes stride = (bytes) Collection_strideRaw(coll);
    for (i32 gy = 0; gy < d; gy++) {
        i32 dy = gy - r;
        i64 dySq = (i64) dy * (i64) dy;
        for (i32 gx = 0; gx < d; gx++) {
            i32 dx = gx - r;
            if ((i64) dx * (i64) dx + dySq <= rSq) {
                bytes index = (bytes) gy * (bytes) d + (bytes) gx;
                readonly u8 *element = Collection_dataRaw(coll) + (index * stride);
                callback(gx, gy, dx, dy, element, userData);
            }
        }
    }
}

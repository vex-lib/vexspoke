#include "vex.h"
#include "nio/mem.h"

#include "struct/sparseset.h"
#include "oop/vexspoke_type.h"
#include "nio/vexspoke_memory.h"

;;FINAL
;;DEFINITION
/**
 * ============================================================================
 * DEFINITION: Sparseset
 * ============================================================================
 * Sparse set (the classic dense/sparse pair): dense[i] holds entity ids in
 * insertion order, sparse[entity] maps id to dense index (-1 absent), and an
 * optional stride-strided data buffer carries per-entity components. add
 * returns the component slot (or a non-nullptr presence sentinel when stride
 * is 0); remove is swap-remove, moving the last dense entry into the hole in
 * O(1). All three arenas are allocated at construction and freed together,
 * no steady-state allocation on the hot add/remove/contains path.
 * ============================================================================
 */

;;OVERVIEW
/**
 * ============================================================================
 * CLASS: Sparseset (struct/sparseset.c)
 * ============================================================================
 * the SparseSet class, ported from struct/SparseSet.java.
 *
 * --FIELDS-------------------------------
 *   i32 capacity        dense/data capacity
 *   i32 maxEntities     sparse array length
 *   i32 count           live entries
 *   i32 stride          component stride (0 = set only)
 *   i32 *dense          dense[i] = entity id
 *   i32 *sparse         sparse[entity] = dense index, -1 = absent
 *   u8 *data            component data, capacity * stride Bytes
 *
 * FUNCTION REGISTRY:
 * ----------------------------------------------------------------------------
 * Constructors:
 *   - SparseSet_3(capacity, maxEntities, stride)
 *
 * Core Functions:
 *   - SparseSet_free(set)
 *   - SparseSet_count(set)
 *   - SparseSet_capacity(set)
 *   - SparseSet_maxEntities(set)
 *   - SparseSet_contains(set, entityId)
 *   - SparseSet_add(set, entityId)
 *   - SparseSet_remove(set, entityId)
 *   - SparseSet_denseEntities(set)
 *   - SparseSet_denseData(set)
 *
 * Getters:
 *   - SparseSet_get(set, entityId)
 * ============================================================================
 */



;;GETTER
static inline i32 SparseSet_capacityRaw(SparseSet s)
{
    SparseSetData *x = s.pointer;
    if(!x || x == FREED)
        return 0;

    return (*x).capacity;
}
;;SETTER
static inline fn SparseSet_setCapacity(SparseSet s, i32 v)
{
    SparseSetData *x = s.pointer;
    if(!x || x == FREED)
        return;

    (*x).capacity = v;
}
;;GETTER
static inline i32 SparseSet_countRaw(SparseSet s)
{
    SparseSetData *x = s.pointer;
    if(!x || x == FREED)
        return 0;

    return (*x).count;
}
;;SETTER
static inline fn SparseSet_setCount(SparseSet s, i32 v)
{
    SparseSetData *x = s.pointer;
    if(!x || x == FREED)
        return;

    (*x).count = v;
}
;;GETTER
static inline u8 * SparseSet_data(SparseSet s)
{
    SparseSetData *x = s.pointer;
    if(!x || x == FREED)
        return nullptr;

    return (*x).data;
}
;;SETTER
static inline fn SparseSet_setData(SparseSet s, u8 * v)
{
    SparseSetData *x = s.pointer;
    if(!x || x == FREED)
        return;

    (*x).data = v;
}
;;GETTER
static inline i32 * SparseSet_dense(SparseSet s)
{
    SparseSetData *x = s.pointer;
    if(!x || x == FREED)
        return nullptr;

    return (*x).dense;
}
;;SETTER
static inline fn SparseSet_setDense(SparseSet s, i32 * v)
{
    SparseSetData *x = s.pointer;
    if(!x || x == FREED)
        return;

    (*x).dense = v;
}
;;GETTER
static inline readonly u64 *SparseSet_exhaustionCountPtr(SparseSet s)
{
    SparseSetData *x = s.pointer;
    if(!x || x == FREED)
        return nullptr;

    return &(*x).exhaustionCount;
}
;;GETTER
static inline u64 *SparseSet_exhaustionCountMut(SparseSet s)
{
    SparseSetData *x = s.pointer;
    if(!x || x == FREED)
        return nullptr;

    return &(*x).exhaustionCount;
}
;;SETTER
static inline fn SparseSet_setExhaustionCount(SparseSet s, u64 v)
{
    SparseSetData *x = s.pointer;
    if(!x || x == FREED)
        return;

    (*x).exhaustionCount = v;
}
;;GETTER
static inline bool *SparseSet_exhaustionReportedMut(SparseSet s)
{
    SparseSetData *x = s.pointer;
    if(!x || x == FREED)
        return nullptr;

    return &(*x).exhaustionReported;
}
;;SETTER
static inline fn SparseSet_setExhaustionReported(SparseSet s, bool v)
{
    SparseSetData *x = s.pointer;
    if(!x || x == FREED)
        return;

    (*x).exhaustionReported = v;
}
;;GETTER
static inline i32 SparseSet_maxEntitiesRaw(SparseSet s)
{
    SparseSetData *x = s.pointer;
    if(!x || x == FREED)
        return 0;

    return (*x).maxEntities;
}
;;SETTER
static inline fn SparseSet_setMaxEntities(SparseSet s, i32 v)
{
    SparseSetData *x = s.pointer;
    if(!x || x == FREED)
        return;

    (*x).maxEntities = v;
}
;;GETTER
static inline i32 * SparseSet_sparse(SparseSet s)
{
    SparseSetData *x = s.pointer;
    if(!x || x == FREED)
        return nullptr;

    return (*x).sparse;
}
;;SETTER
static inline fn SparseSet_setSparse(SparseSet s, i32 * v)
{
    SparseSetData *x = s.pointer;
    if(!x || x == FREED)
        return;

    (*x).sparse = v;
}
;;GETTER
static inline i32 SparseSet_stride(SparseSet s)
{
    SparseSetData *x = s.pointer;
    if(!x || x == FREED)
        return 0;

    return (*x).stride;
}
;;SETTER
static inline fn SparseSet_setStride(SparseSet s, i32 v)
{
    SparseSetData *x = s.pointer;
    if(!x || x == FREED)
        return;

    (*x).stride = v;
}

/** sparseset.c, SparseSet port (Legacy: struct/SparseSet.java). */

static i32 *allocateInts(bytes count) {
    return (i32*) MemoryArena_alloc(Vexspoke_arena(), TYPE_INT_ARRAY, count * sizeof(i32));
}

SparseSet SparseSet_3(bytes capacity, bytes maxEntities, bytes stride) {
    u64 typeId = Type_make(PROJ_VEXSPOKE, FORM_SINGLETON, ID_SPARSE_SET);
    SparseSetData *dataPtr = (SparseSetData*) Memory_alloc(typeId, Vexspoke_arena(), sizeof(SparseSetData));
    if (!dataPtr) {
        (discard) Struct_reportConstructionExhaustion("sparseset", sizeof(SparseSetData));
        return SparseSet_zero();
    }

    SparseSet set;
    set.id = typeId;
    set.pointer = dataPtr;

    SparseSet_setCapacity(set, (i32)capacity);
    SparseSet_setMaxEntities(set, (i32)maxEntities);
    SparseSet_setCount(set, 0);
    SparseSet_setStride(set, (i32)stride);
    SparseSet_setExhaustionCount(set, 0);
    SparseSet_setExhaustionReported(set, false);

    SparseSet_setDense(set, allocateInts(capacity));
    if (!SparseSet_dense(set)) {
        (discard) Struct_reportConstructionExhaustion("sparseset", capacity * sizeof(i32));
        MemoryArena_free(Vexspoke_arena(), dataPtr);
        return SparseSet_zero();
    }

    SparseSet_setSparse(set, allocateInts(maxEntities));
    if (!SparseSet_sparse(set)) {
        (discard) Struct_reportConstructionExhaustion("sparseset", maxEntities * sizeof(i32));
        MemoryArena_free(Vexspoke_arena(), SparseSet_dense(set));
        MemoryArena_free(Vexspoke_arena(), dataPtr);
        return SparseSet_zero();
    }
    for (bytes i = 0; i < maxEntities; i++)
        SparseSet_sparse(set)[i] = -1;

    if (stride > 0) {
        bytes Bytes = capacity * stride;
        u64 bufType = Type_make(PROJ_VEXSPOKE, FORM_ARRAY, ID_SPARSE_SET);
        SparseSet_setData(set, (u8*) MemoryArena_alloc(Vexspoke_arena(), bufType, Bytes));
        if (!SparseSet_data(set)) {
            (discard) Struct_reportConstructionExhaustion("sparseset", Bytes);
            MemoryArena_free(Vexspoke_arena(), SparseSet_dense(set));
            MemoryArena_free(Vexspoke_arena(), SparseSet_sparse(set));
            MemoryArena_free(Vexspoke_arena(), dataPtr);
            return SparseSet_zero();
        }
    } else {
        SparseSet_setData(set, nullptr);
    }
    return set;
}

fn SparseSet_releaseBackingRaw(SparseSet set) {
    SparseSetData *x = set.pointer;
    if (!x || x == FREED)
        return;
    if (SparseSet_dense(set))
        MemoryArena_free(Vexspoke_arena(), SparseSet_dense(set));
    if (SparseSet_sparse(set))
        MemoryArena_free(Vexspoke_arena(), SparseSet_sparse(set));
    if (SparseSet_data(set))
        MemoryArena_free(Vexspoke_arena(), SparseSet_data(set));
    SparseSet_setDense(set, nullptr);
    SparseSet_setSparse(set, nullptr);
    SparseSet_setData(set, nullptr);
}

bytes SparseSet_count(SparseSet set) {
    if (!set.pointer || set.pointer == FREED)
        return 0;
    return (bytes)SparseSet_countRaw(set);
}

;;TEST
u64 SparseSet_exhaustionCount(SparseSet set) {
    return (set.pointer && set.pointer != FREED) ? Struct_exhaustionCount(SparseSet_exhaustionCountPtr(set)) : 0;
}

bytes SparseSet_capacity(SparseSet set) {
    if (!set.pointer || set.pointer == FREED)
        return 0;
    return (bytes)SparseSet_capacityRaw(set);
}

bytes SparseSet_maxEntities(SparseSet set)
{
    if(!set.pointer || set.pointer == FREED)
        return 0;

    return (bytes) SparseSet_maxEntitiesRaw(set);
}

bytes SparseSet_elementStride(SparseSet set)
{
    if(!set.pointer || set.pointer == FREED)
        return 0;

    return (bytes) SparseSet_stride(set);
}

bool SparseSet_contains(SparseSet set, i32 entityId) {
    if (!set.pointer || set.pointer == FREED)
        return false;
    if (entityId < 0 || entityId >= SparseSet_maxEntitiesRaw(set))
        return false;
    return SparseSet_sparse(set)[entityId] != -1;
}

u8 *SparseSet_add(SparseSet set, i32 entityId) {
    if (!set.pointer || set.pointer == FREED)
        return nullptr;
    if (entityId < 0 || entityId >= SparseSet_maxEntitiesRaw(set))
        return nullptr;

    i32 denseIndex = SparseSet_sparse(set)[entityId];
    if (denseIndex != -1) {
        if (SparseSet_stride(set) > 0)
            return SparseSet_data(set) + (bytes)denseIndex * (bytes)SparseSet_stride(set);
        return SparseSet_data(set);
    }

    if (SparseSet_count(set) >= SparseSet_capacity(set)) {
        (discard) Struct_reportExhaustion(SparseSet_exhaustionCountMut(set), SparseSet_exhaustionReportedMut(set),
                                       "sparseset", (bytes) SparseSet_capacity(set), (bytes) SparseSet_capacity(set));
        return nullptr;
    }

    i32 count = SparseSet_count(set);
    SparseSet_dense(set)[count] = entityId;
    SparseSet_sparse(set)[entityId] = count;
    SparseSet_setCount(set, count + 1);

    if (SparseSet_stride(set) > 0)
        return SparseSet_data(set) + (bytes)count * (bytes)SparseSet_stride(set);
    return SparseSet_data(set);
}

fn SparseSet_remove(SparseSet set, i32 entityId) {
    if (!set.pointer || set.pointer == FREED)
        return;
    if (entityId < 0 || entityId >= SparseSet_maxEntitiesRaw(set))
        return;

    i32 denseIndex = SparseSet_sparse(set)[entityId];
    if (denseIndex == -1)
        return;

    i32 count = SparseSet_count(set) - 1;
    i32 lastEntity = SparseSet_dense(set)[count];

    if (denseIndex != count) {
        SparseSet_dense(set)[denseIndex] = lastEntity;
        SparseSet_sparse(set)[lastEntity] = denseIndex;
        if (SparseSet_stride(set) > 0) {
            u8 *dest = SparseSet_data(set) + (bytes)denseIndex * (bytes)SparseSet_stride(set);
            u8 *src = SparseSet_data(set) + (bytes)count * (bytes)SparseSet_stride(set);
            memcpy(dest, src, (bytes)SparseSet_stride(set));
        }
    }

    SparseSet_sparse(set)[entityId] = -1;
    SparseSet_setCount(set, count);
}

u8 *SparseSet_get(SparseSet set, i32 entityId) {
    if (!set.pointer || set.pointer == FREED)
        return nullptr;
    if (entityId < 0 || entityId >= SparseSet_maxEntitiesRaw(set))
        return nullptr;

    i32 denseIndex = SparseSet_sparse(set)[entityId];
    if (denseIndex == -1)
        return nullptr;
    if (SparseSet_stride(set) == 0)
        return (u8*) set.pointer;

    return SparseSet_data(set) + (bytes)denseIndex * (bytes)SparseSet_stride(set);
}

readonly i32 *SparseSet_denseEntities(SparseSet set) {
    if (!set.pointer || set.pointer == FREED)
        return nullptr;
    return SparseSet_dense(set);
}

readonly u8 *SparseSet_denseData(SparseSet set) {
    if (!set.pointer || set.pointer == FREED)
        return nullptr;
    return SparseSet_data(set);
}

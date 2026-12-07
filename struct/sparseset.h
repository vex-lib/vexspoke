#ifndef STRUCT_SPARSESET_H
#define STRUCT_SPARSESET_H

#include "vex.h"
#include "struct/exhaustion.h"

/**
 * struct/sparseset.h, the SparseSet class, ported from struct/SparseSet.java.
 *
 * ECS sparse set: maps sparse entity ids (i32) to a tightly packed dense index.
 * Optionally carries a contiguous component data block (stride Bytes per entry)
 * so each add returns the data pointer to write into.
 */

/**
 * i32 capacity    - dense/data capacity
 * i32 maxEntities - sparse array length
 * i32 count       - live entries
 * i32 stride      - component stride (0 = set only)
 * i32 *dense      - dense[i] = entity id
 * i32 *sparse     - sparse[entity] = dense index, -1 = absent
 * u8 *data        - component data, capacity * stride Bytes
 *
 * Exhaustion observability (the Exhaustion Loudness Law).
 */
;;CLASSNAME("SparseSet")
CLASS(SparseSet) {
    i32 capacity;
    i32 maxEntities;
    i32 count;
    i32 stride;
    i32 *dense;
    i32 *sparse;
    u8 *data;
    u64 exhaustionCount;
    bool exhaustionReported;
};

static inline SparseSet SparseSet_zero()
{
    SparseSet out;
    out.id = 0;
    out.pointer = nullptr;
    return out;
}

/** Set over entity ids [0, maxEntities) with optional component stride. */
SparseSet SparseSet_3(bytes capacity, bytes maxEntities, bytes stride);

fn SparseSet_releaseBackingRaw(SparseSet set);
#define SparseSet_free(obj) ({ \
    SparseSet_releaseBackingRaw(obj); \
    Object_free(obj); \
})

bytes SparseSet_count(SparseSet set);
/** Refused-insertion count since construction (the Exhaustion Loudness Law). */
;;TEST
u64 SparseSet_exhaustionCount(SparseSet set);
bytes SparseSet_capacity(SparseSet set);
bytes SparseSet_maxEntities(SparseSet set);
bytes SparseSet_elementStride(SparseSet set);

bool SparseSet_contains(SparseSet set, i32 entityId);

/**
 * Add entity (if absent) and return a pointer to its component data (or nullptr
 * when the set carries no data block).
 */
u8 *SparseSet_add(SparseSet set, i32 entityId);

/** Remove the entity if present; data is swap-removed to keep density. */
fn SparseSet_remove(SparseSet set, i32 entityId);

/**
 * Component data pointer for the entity, or nullptr if absent (or stride == 0,
 * in which case a non-nullptr sentinel signals presence).
 */
u8 *SparseSet_get(SparseSet set, i32 entityId);

/** Tightly packed entity ids, dense[0..count). */
readonly i32 *SparseSet_denseEntities(SparseSet set);

/** Tightly packed component data, first count * stride Bytes are live. */
readonly u8 *SparseSet_denseData(SparseSet set);


#define SparseSet(...) CONSTRUCTOR_DISPATCH(SparseSet, __VA_ARGS__)

/** Typed C23 array-backed construction and component helpers. */
#define SparseSet_of(T, capacity, maxEntities) SparseSet_3((capacity), (maxEntities), sizeof(T))
#define SparseSet_at(set, entityId) ((any) SparseSet_get((set), (entityId)))

#define SparseSet_put(set, entityId, val)                                       \
    ({                                                                          \
        auto _vex_ss_put_v = (val);                                             \
        SparseSet _vex_ss_put_s = (set);                                        \
        bool _vex_ss_put_ok = false;                                            \
        if(_vex_ss_put_s.pointer                                                \
           && sizeof(_vex_ss_put_v) == SparseSet_elementStride(_vex_ss_put_s)) { \
            u8 *_vex_ss_slot = SparseSet_add(_vex_ss_put_s, (entityId));        \
            if(_vex_ss_slot) {                                                  \
                memcpy(_vex_ss_slot, &_vex_ss_put_v, sizeof(_vex_ss_put_v));    \
                _vex_ss_put_ok = true;                                          \
            }                                                                   \
        }                                                                       \
        _vex_ss_put_ok;                                                         \
    })

#define SparseSet_getAs(set, entityId, T)                                       \
    ({                                                                          \
        typeof_unqual(T) _vex_ss_ga_out;                                        \
        memset(&_vex_ss_ga_out, 0, sizeof(_vex_ss_ga_out));                     \
        SparseSet _vex_ss_ga_s = (set);                                         \
        if(_vex_ss_ga_s.pointer                                                 \
           && sizeof(_vex_ss_ga_out) == SparseSet_elementStride(_vex_ss_ga_s)) { \
            u8 *_vex_ss_slot = SparseSet_get(_vex_ss_ga_s, (entityId));         \
            if(_vex_ss_slot)                                                    \
                memcpy(&_vex_ss_ga_out, _vex_ss_slot, sizeof(_vex_ss_ga_out));  \
        }                                                                       \
        _vex_ss_ga_out;                                                         \
    })

#endif
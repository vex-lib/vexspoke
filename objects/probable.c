#include "vex.h"
#include "re.h"
#include "objects/probable.h"
#include "oop/vexspoke_type.h"
#include "util/random.h"
#include "nio/vexspoke_memory.h"

;;DEFINITION
/**
 * ============================================================================
 * DEFINITION: Probable
 * ============================================================================
 * Weighted-choice object: a payload pointer plus weight/total state used by
 * Random_sample for weighted selection. Probable_3 builds a single weighted
 * entry; Probable_2 fills an array from a template (or zeros it) for bulk
 * weighted tables. All storage is arena-allocated with TYPE_PROBABLE /
 * TYPE_PROBABLE_ARRAY identity; getters return safe defaults on null per the
 * Symmetric Getter/Setter Completeness Law.
 * ============================================================================
 */

;;OVERVIEW
/**
 * ============================================================================
 * CLASS: Probable (objects/probable.c)
 * ============================================================================
 * Core subsystem implementation for Probable.
 *
 * STRUCT FIELDS (Mirroring objects/probable.h):
 * ----------------------------------------------------------------------------
 *   Probable {
 *     pointer object; // object pointer payload
 *     u32 weight; // weighted-choice state
 *     u32 total; // weighted-choice state
 *   }
 *
 * FUNCTION REGISTRY:
 * ----------------------------------------------------------------------------
 * Constructors:
 *   - Probable_3(object, weight, total)
 *   - Probable_2(init, count)
 *
 * Core Functions:
 *   - Probable_free(p)
 *   - Probable_object(p)
 *   - Probable_weight(p)
 *   - Probable_total(p)
 *
 * Setters:
 *   - Probable_setObject(p, object)
 *   - Probable_setWeight(p, weight)
 *   - Probable_setTotal(p, total)
 *
 * Getters:
 *   - Probable_get(p)
 * ============================================================================
 */



;;GETTER
static inline pointer Probable_objectRaw(readonly Probable *s)
{
    return (*s).object;
}
;;SETTER
static inline fn Probable_setObjectRaw(Probable *s, pointer v)
{
    (*s).object = v;
}
;;GETTER
static inline u32 Probable_totalRaw(readonly Probable *s)
{
    return (*s).total;
}
;;SETTER
static inline fn Probable_setTotalRaw(Probable *s, u32 v)
{
    (*s).total = v;
}
;;GETTER
static inline u32 Probable_weightRaw(readonly Probable *s)
{
    return (*s).weight;
}
;;SETTER
static inline fn Probable_setWeightRaw(Probable *s, u32 v)
{
    (*s).weight = v;
}

Probable *Probable_3(pointer object, u32 weight, u32 total) {
    Probable *p = (Probable*) Memory_alloc(TYPE_PROBABLE, Vexspoke_arena(), sizeof(Probable));
    if (!p)
        return nullptr;
    Probable_setObjectRaw(p, object);
    Probable_setWeightRaw(p, weight);
    Probable_setTotalRaw(p, total);
    return p;
}

Probable *Probable_2(readonly Probable *init, bytes count) {
    if (count == 0)
        return nullptr;
    Probable *p = (Probable*) Memory_alloc(TYPE_PROBABLE_ARRAY, Vexspoke_arena(), sizeof(Probable) * count);
    if (!p)
        return nullptr;
    
    if (init) {
        for (bytes i = 0; i < count; i++)
            p[i] = *init;
    } else {
        memset(p, 0, sizeof(Probable) * count);
    }
    return p;
}

fn Probable_free(Probable *p) {
    Memory_freeRaw(p);
}

pointer Probable_object(Probable *p) {
    if (!p)
        return 0;
    return Probable_objectRaw(p);
}

u32 Probable_weight(Probable *p) {
    if (!p)
        return 0;
    return Probable_weightRaw(p);
}

u32 Probable_total(Probable *p) {
    if (!p)
        return 0;
    return Probable_totalRaw(p);
}

fn Probable_setObject(Probable *p, pointer object) {
    if (!p)
        return;
    Probable_setObjectRaw(p, object);
}

fn Probable_setWeight(Probable *p, u32 weight) {
    if (!p)
        return;
    Probable_setWeightRaw(p, weight);
}

fn Probable_setTotal(Probable *p, u32 total) {
    if (!p)
        return;
    Probable_setTotalRaw(p, total);
}

pointer Probable_get(Probable *p) {
    return Random_sample(Random_system(), p);
}

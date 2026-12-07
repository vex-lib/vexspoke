#include "vex.h"
#include "re.h"
#include "objects/global.h"
#include "oop/vexspoke_type.h"
#include "nio/vexspoke_memory.h"

#include "objects/objects_internal.h"

;;DEFINITION
/**
 * ============================================================================
 * DEFINITION: Global
 * ============================================================================
 * Atomic global pointer/variable object wrapper: a single
 * atomic_uint_least64_t payload with acquire/release load/store and a strong
 * compare-and-set, so cross-thread shared state updates without locks. The
 * struct is arena-allocated (ID_GLOBAL singleton or TYPE_GLOBAL_ARRAY) and
 * freed by Global_free. Lives at R2 as a leaf object behavior.
 * ============================================================================
 */

;;OVERVIEW
/**
 * ============================================================================
 * CLASS: Global (objects/global.c)
 * ============================================================================
 * Atomic global pointer/variable object wrapper.
 *
 * STRUCT FIELDS (local to this file):
 * ----------------------------------------------------------------------------
 *   Global {
 *     atomic_uint_least64_t value; // shared atomic payload
 *   }
 *
 * FUNCTION REGISTRY:
 * ----------------------------------------------------------------------------
 * Constructors:
 *   - Global_1(initialValue)
 *   - Global_2(init, count)
 *
 * Core Functions:
 *   - Global_free(global)
 *   - Global_compareAndSet(global, expected, value)
 *
 * Setters:
 *   - Global_set(global, value)
 *
 * Getters:
 *   - Global_get(global)
 * ============================================================================
 */


/** global.c, Atomic global pointer/variable object wrapper implementation. */



;;GETTER
static inline readonly atomic_uint_least64_t *Global_valuePtr(readonly Global *s)
{
    return &(*s).value;
}
;;GETTER
static inline atomic_uint_least64_t *Global_valueMut(Global *s)
{
    return &(*s).value;
}


/** Allocates one atomic global initialized to initialValue, or returns nullptr. */
Global *Global_1(u64 initialValue) {
    u64 type = Type_make(PROJ_VEXSPOKE, FORM_SINGLETON, ID_GLOBAL) | MOD_GLOBAL;
    Global *global = (Global*) Memory_alloc(type, Vexspoke_arena(), sizeof(Global));
    if (!global)
        return nullptr;
    atomic_init(Global_valueMut(global), initialValue);
    return global;
}


/** Allocates count globals, copying init when supplied or zeroing otherwise. */
Global *Global_2(readonly Global *init, bytes count) {
    if (count == 0)
        return nullptr;
    Global *p = (Global*) Memory_alloc(TYPE_GLOBAL_ARRAY, Vexspoke_arena(), sizeof(Global) * count);
    if (!p)
        return nullptr;
    if (init) {
        for (bytes i = 0; i < count; i++)
           p[i] = *init;
    } else {
        memset(p, 0, sizeof(Global) * count);
    }
    return p;
}
/** Releases the allocation through the engine-owned Memory ABI. */
fn Global_free(Global *global) {
    if (!global)
        return;
    Memory_freeRaw(global);
}

/** Loads the atomic value with acquire ordering, or returns zero for nullptr. */
u64 Global_get(readonly Global *global) {
    if (!global)
        return 0;
    return atomic_load_explicit(Global_valuePtr(global), memory_order_acquire);
}

/** Stores value with release ordering when global is non-null. */
fn Global_set(Global *global, u64 value) {
    if (!global)
        return;
    atomic_store_explicit(Global_valueMut(global), value, memory_order_release);
}

/** Atomically replaces expected with value and reports whether the comparison matched. */
bool Global_compareAndSet(Global *global, u64 expected, u64 value) {
    if (!global)
        return false;
    u64 exp = expected;
    return atomic_compare_exchange_strong_explicit(
        Global_valueMut(global), &exp, value,
        memory_order_acq_rel, memory_order_acquire);
}

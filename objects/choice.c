#include "vex.h"
#include "re.h"
#include "objects/choice.h"
#include "oop/vexspoke_type.h"
#include "nio/vexspoke_memory.h"

#include "objects/objects_internal.h"

;;DEFINITION
/**
 * ============================================================================
 * DEFINITION: Choice
 * ============================================================================
 * Immutable deterministic choice / branch dispatcher: a fixed array of
 * ChoiceSlot records (object pointer payload plus per-option callback) in a
 * flexible-array struct, arena-allocated with the WRAP2_CHOICE type tag.
 * Choice_3 builds a single choice from parallel pointer/callback arrays;
 * Choice_2 builds an array of choices. trigger() invokes the indexed slot's
 * callback with its object payload and caller userdata; length/getObject
 * expose the option table read-only.
 * ============================================================================
 */

;;OVERVIEW
/**
 * ============================================================================
 * CLASS: Choice (objects/choice.c)
 * ============================================================================
 * Immutable deterministic choice / branch dispatcher.
 *
 * STRUCT FIELDS (local to this file):
 * ----------------------------------------------------------------------------
 *   ChoiceSlot {
 *     u64 objectPtr;        // option object pointer payload
 *     ChoiceCallback callback;   // per-option branch callback
 *   }
 *   Choice {
 *     bytes count;              // number of live options
 *     ChoiceSlot slots[];        // flexible option array
 *   }
 *
 * FUNCTION REGISTRY:
 * ----------------------------------------------------------------------------
 * Constructors:
 *   - Choice_3(objectPtrs, callbacks, count)
 *   - Choice_2(init, count)
 *
 * Core Functions:
 *   - Choice_free(choice)
 *   - Choice_length(choice)
 *   - Choice_trigger(choice, index, userdata)
 *
 * Getters:
 *   - Choice_getObject(choice, index)
 * ============================================================================
 */


/** choice.c, Immutable deterministic choice / branch dispatcher implementation. */



;;GETTER
static inline u64 ChoiceSlot_objectPtr(readonly ChoiceSlot *s)
{
    return (*s).objectPtr;
}
;;SETTER
static inline fn ChoiceSlot_setObjectPtr(ChoiceSlot *s, u64 v)
{
    (*s).objectPtr = v;
}
;;GETTER
static inline ChoiceCallback ChoiceSlot_callback(readonly ChoiceSlot *s)
{
    return (*s).callback;
}
;;SETTER
static inline fn ChoiceSlot_setCallback(ChoiceSlot *s, ChoiceCallback v)
{
    (*s).callback = v;
}



;;GETTER
static inline bytes Choice_countRaw(readonly Choice *s)
{
    return (*s).count;
}
;;SETTER
static inline fn Choice_setCount(Choice *s, bytes v)
{
    (*s).count = v;
}
;;GETTER
static inline ChoiceSlot *Choice_slotAt(Choice *s, bytes i)
{
    return &(*s).slots[i];
}
;;GETTER
static inline readonly ChoiceSlot *Choice_slotAtConst(readonly Choice *s, bytes i)
{
    return &(*s).slots[i];
}

/** Allocates one choice from parallel object and callback arrays. */
Choice *Choice_3(readonly u64 *objectPtrs, readonly ChoiceCallback *callbacks, bytes count) {
    if (count == 0)
        return nullptr;
    u64 type = Type_make(PROJ_VEXSPOKE, FORM_SINGLETON, ID_CHOICE) | WRAP2_CHOICE;
    bytes Bytes = sizeof(Choice) + count * sizeof(ChoiceSlot);
    Choice *choice = (Choice*) Memory_alloc(type, Vexspoke_arena(), Bytes);
    if (!choice)
        return nullptr;
    Choice_setCount(choice, count);
    for (bytes i = 0; i < count; i++) {
        ChoiceSlot_setObjectPtr(Choice_slotAt(choice, i), objectPtrs ? objectPtrs[i] : 0);
        ChoiceSlot_setCallback(Choice_slotAt(choice, i), callbacks ? callbacks[i] : nullptr);
    }
    return choice;
}


/** Allocates count choices, copying init when supplied or zeroing otherwise. */
Choice *Choice_2(readonly Choice *init, bytes count) {
    if (count == 0)
        return nullptr;
    Choice *p = (Choice*) Memory_alloc(TYPE_CHOICE_ARRAY, Vexspoke_arena(), sizeof(Choice) * count);
    if (!p)
        return nullptr;
    if (init) {
        for (bytes i = 0; i < count; i++)
           p[i] = *init;
    } else {
        memset(p, 0, sizeof(Choice) * count);
    }
    return p;
}
/** Releases the choice allocation through the engine-owned Memory ABI. */
fn Choice_free(Choice *choice) {
    if (!choice)
        return;
    Memory_freeRaw(choice);
}

/** Returns the number of options, or zero for a null choice. */
bytes Choice_length(readonly Choice *choice) {
    return choice ? Choice_countRaw(choice) : 0;
}

/** Returns the indexed object payload, or zero when choice or index is invalid. */
u64 Choice_getObject(readonly Choice *choice, bytes index) {
    if (!choice || index >= Choice_countRaw(choice))
        return 0;
    return ChoiceSlot_objectPtr(Choice_slotAtConst(choice, index));
}

/** Invokes the selected option callback with its object payload and userdata. */
fn Choice_trigger(readonly Choice *choice, bytes index, any userdata) {
    if (!choice || index >= Choice_countRaw(choice))
        return;
    ChoiceCallback cb = ChoiceSlot_callback(Choice_slotAtConst(choice, index));
    if (cb)
        cb(ChoiceSlot_objectPtr(Choice_slotAtConst(choice, index)), userdata);
}

/** reflection/method.c, the Method metadata record. */

#include "vex.h"
#include "reflection/method.h"

#include "nio/mem.h"
#include "oop/vexspoke_type.h"
#include "nio/vexspoke_memory.h"

;;DEFINITION
/**
 * ============================================================================
 * DEFINITION: Method
 * ============================================================================
 * A 40-byte record holding a folded name (the atom's grammar), a callable, and a
 * target. A Class owns a list of these. The kind is the header typeId
 * (TYPE_REFLECT_METHOD). Records of a kind are stored segregated (one
 * homogeneous array per kind) per the BitPool Slot Segregation Law.
 *
 * Lifetime: arena-allocated (TYPE_REFLECT_METHOD), embedded, or a row inside a
 * Class's method list (no header there). Cold path only (the Cold-Only
 * Reflection Law); getters are null-safe.
 * ============================================================================
 */

;;OVERVIEW
/**
 * ============================================================================
 * CLASS: Method (reflection/method.c)
 * ============================================================================
 * the Method metadata record (name + callable + target).
 *
 * STRUCT FIELDS (Mirroring reflection/method.h):
 * ----------------------------------------------------------------------------
 *   Method {
 *     utf8 name[24];  // folded name (atom grammar)
 *     MethodFn invoke; // the callable
 *     any target;   // the owner / default receiver
 *   }
 *
 * PRIVATE HELPERS (kept file-local, pure logic, no behavior of their own): none.
 *
 * FUNCTION REGISTRY:
 * ----------------------------------------------------------------------------
 * Public Constructors: (.h) Method_0() .. _3(name, invoke, target), _init, _free
 * Public Core Functions: (.h) Method_kind, _check, _call
 * Public Setters: (.h) Method_setName / _setInvoke / _setTarget
 * Public Getters: (.h) Method_getName / _getInvoke / _getTarget
 * Public String Projections: (.h) Method_toString / _toStringStruct
 * ============================================================================
 */


;;GETTER
static inline MethodFn Method_invoke(readonly Method *s)
{
    return (*s).invoke;
}
;;SETTER
static inline fn Method_setInvokeRaw(Method *s, MethodFn v)
{
    (*s).invoke = v;
}
;;GETTER
static inline utf8 *Method_nameMut(Method *s)
{
    return (*s).name;
}
;;GETTER
static inline string Method_name(readonly Method *s)
{
    return (*s).name;
}
;;GETTER
static inline any Method_target(readonly Method *s)
{
    return (*s).target;
}
;;SETTER
static inline fn Method_setTargetRaw(Method *s, any v)
{
    (*s).target = v;
}

/** CONSTRUCTORS */

bool Method_init(Method *self, string name, MethodFn invoke, any target) {
    if (self == nullptr)
        return false;
    utf8 folded[REFLECT_METHOD_NAME_BYTES];
    if (!VariableSlot_foldName(name, folded))
        return false;
    memset(self, 0, sizeof(*self));
    memcpy(Method_nameMut(self), folded, strlen(folded) + 1);
    Method_setInvokeRaw(self, invoke);
    Method_setTargetRaw(self, target);
    return true;
}

Method *Method_0() {
    Method *self = (Method*) Memory_alloc(TYPE_REFLECT_METHOD, Vexspoke_arena(), sizeof(Method));
    if (self == nullptr)
        return nullptr;
    memset(self, 0, sizeof(*self));
    return self;
}

Method *Method_1(string name) {
    return Method_3(name, nullptr, nullptr);
}

Method *Method_2(string name, MethodFn invoke) {
    return Method_3(name, invoke, nullptr);
}

Method *Method_3(string name, MethodFn invoke, any target) {
    Method *self = Method_0();
    if (self == nullptr)
        return nullptr;
    if (!Method_init(self, name, invoke, target)) {
        Memory_freeRaw(self);
        return nullptr;
    }
    return self;
}

fn Method_free(Method *self) {
    if (self != nullptr)
        Memory_freeRaw(self);
}

/** CORE FUNCTIONS */

u64 Method_kind(readonly Method *self) {
    if (self == nullptr)
        return 0u;
    return Memory_type((any) self);
}

bool Method_check(readonly Method *self, u64 typeId) {
    if (self == nullptr)
        return false;
    return Memory_type((any) self) == typeId;
}

any Method_call(Method *self, any arg) {
    if (self == nullptr || Method_invoke(self) == nullptr)
        return nullptr;
    return Method_invoke(self)(arg);
}

/** SETTERS */

bool Method_setName(Method *self, string name) {
    if (self == nullptr)
        return false;
    utf8 folded[REFLECT_METHOD_NAME_BYTES];
    if (!VariableSlot_foldName(name, folded))
        return false;
    memset(Method_nameMut(self), 0, sizeof ((Method){0}).name);
    memcpy(Method_nameMut(self), folded, strlen(folded) + 1);
    return true;
}

fn Method_setInvoke(Method *self, MethodFn invoke) {
    if (self == nullptr)
        return;
    Method_setInvokeRaw(self, invoke);
}

fn Method_setTarget(Method *self, any target) {
    if (self == nullptr)
        return;
    Method_setTargetRaw(self, target);
}

/** GETTERS */

string Method_getName(readonly Method *self) {
    return self ? Method_name(self) : nullptr;
}

MethodFn Method_getInvoke(readonly Method *self) {
    if (self == nullptr)
        return nullptr;
    return Method_invoke(self);
}

any Method_getTarget(readonly Method *self) {
    if (self == nullptr)
        return nullptr;
    return Method_target(self);
}

/** STRING PROJECTIONS (the toString Law) */

fn Method_toString(readonly Method *self, utf8 *dest, bytes cap, bool *outTruncated) {
    if (outTruncated)
        *outTruncated = false;
    if (dest == nullptr || cap == 0u)
        return;
    if (self == nullptr) {
        snprintf(dest, cap, "nullptr");
        return;
    }
    i32 written = snprintf(dest, cap, "Method(%s)", Method_name(self)[0] == '\0' ? "?" : Method_name(self));
    if (written < 0 || (bytes) written >= cap) {
        if (outTruncated)
            *outTruncated = true;
    }
}

fn Method_toStringStruct(readonly Method *self, utf8 *dest, bytes cap, bool *outTruncated) {
    if (outTruncated)
        *outTruncated = false;
    if (dest == nullptr || cap == 0u)
        return;
    if (self == nullptr) {
        snprintf(dest, cap, "nullptr");
        return;
    }
    i32 written = snprintf(dest, cap, "Method { name=\"%s\", invoke=0x%llx, target=0x%llx }",
                           Method_name(self),
                           (u64) (pointer) Method_invoke(self),
                           (u64) (pointer) Method_target(self));
    if (written < 0 || (bytes) written >= cap) {
        if (outTruncated)
            *outTruncated = true;
    }
}

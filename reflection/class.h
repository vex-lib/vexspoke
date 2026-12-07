#ifndef REFLECTION_CLASS_H
#define REFLECTION_CLASS_H

#include "vex.h"
#include "reflection/method.h"
#include "reflection/struct.h"
#include "struct/chunked_list.h"

/**
 * reflection/class.h, the Class metadata record (a Struct layout + Methods).
 *
 * A Class is the top of the reflection hierarchy: a folded name, a constructor,
 * a Struct LAYOUT (its fields), and a list of Methods, "class { struct of the
 * class; methods }". Methods live in a never-moved ChunkedList; the layout is
 * borrowed (owned by its creator). The kind is the header typeId
 * (TYPE_REFLECT_CLASS). Block layout:
 * [MemoryHeader 16][name 24][construct 8][layout 8][methods 8][methodCount 4][pad 4].
 */

#define REFLECT_CLASS_NAME_BYTES VARIABLE_SLOT_NAME_BYTES
#define REFLECT_CLASS_NAME_MAX VARIABLE_SLOT_NAME_MAX
#define REFLECT_CLASS_METHOD_NONE UINT32_MAX

typedef any (*ClassConstructFn)(any);

typedef struct Class {
    utf8 name[REFLECT_CLASS_NAME_BYTES];
    ClassConstructFn construct;
    Struct *layout;
    ChunkedList methods;
    u32 methodCount;
    u32 pad;
} Class;

_Static_assert(sizeof(Class) == 64u, "Class must stay 64 Bytes");

bool Class_init(Class *self, string name, Struct *layout, ClassConstructFn construct);
Class *Class_0();
Class *Class_1(string name);
Class *Class_2(string name, Struct *layout);
Class *Class_3(string name, Struct *layout, ClassConstructFn construct);
#define Class(...) CONSTRUCTOR_DISPATCH(Class, __VA_ARGS__)
fn Class_free(Class *self);

u64 Class_kind(readonly Class *self);
bool Class_check(readonly Class *self, u64 typeId);
any Class_construct(Class *self, any arg);

/** The class's field layout (borrowed; may be null). */
Struct *Class_getLayout(readonly Class *self);
fn Class_setLayout(Class *self, Struct *layout);
ClassConstructFn Class_getConstruct(readonly Class *self);
fn Class_setConstruct(Class *self, ClassConstructFn construct);

/** Append a copy of a method. Returns its index, or REFLECT_CLASS_METHOD_NONE. */
u32 Class_addMethod(Class *self, readonly Method *method);
Method *Class_getMethod(readonly Class *self, u32 index);
u32 Class_methodCount(readonly Class *self);
typedef fn (*ClassMethodVisitFn)(Method *method, u32 index, any userdata);
fn Class_forEachMethod(Class *self, ClassMethodVisitFn fn, any userdata);

bool Class_setName(Class *self, string name);
string Class_getName(readonly Class *self);

fn Class_toString(readonly Class *self, utf8 *dest, bytes cap, bool *outTruncated);
fn Class_toStringStruct(readonly Class *self, utf8 *dest, bytes cap, bool *outTruncated);

#endif

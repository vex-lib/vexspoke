#ifndef GENERIC_GENERIC_H
#define GENERIC_GENERIC_H

#include "vex.h"
#include "generic/generic_cat.h"
#include "generic/reactive_vexspoke.h"
#include "struct/struct.h"

/**
 * generic/generic.h, THE generic surface of vexspoke, one include.
 *
 * #include "generic/generic.h"
 *
 * Polymorphic Collections and Typed Arrays (re-exported via struct/struct.h
 * from re/struct/ plus vexspoke spatial DOD arrays):
 *
 *   Raw arena arrays & 1D/2D/3D flat DOD arrays:
 *     u32 *xs = arrayOf(u32, 64);
 *     Array *a1 = Array(Class, 16);
 *     Array2D *a2 = Array2D(f32, 64, 64);
 *     Array3D *a3 = Array3D(u16, 16, 16, 16);
 *
 *   Lists:
 *     List *x = ArrayList(Class);
 *     List *y = LinkedList(Class);
 *     List *z = ChunkedList(Class);
 *     List *r = RadixList(Class, RADIX_LIST_TWO_LAYER_DEFAULT);
 *
 *   Maps & Sets (array-backed open addressing by default, plus linked forms):
 *     Map *m = HashMap(string, Class);
 *     Map *o = LinkedHashMap(u32, Class);
 *     Set *s = HashSet(string);
 *     Set *t = LinkedHashSet(u32);
 *
 *   Queues, Deques, Stacks, Graphs (array-backed default + linked forms):
 *     Queue *q = ArrayQueue(Class);       Queue *lq = LinkedQueue(Class);
 *     Deque *d = ArrayDeque(Class);       Deque *ld = LinkedDeque(Class);
 *     Stack *k = ArrayStack(Class);       Stack *lk = LinkedStack(Class);
 *     Graph *g = ArrayGraph(Node, f32);   Graph *lg = LinkedGraph(Node, Edge);
 *
 *   2D/3D Spatial DOD arrays (array-backed):
 *     CircleArray *c = CircleArray_of(f32, 8);
 *     SphereArray *v = SphereArray_of(u16, 4);
 *     SparseSet   *e = SparseSet_of(Transform, 64, 1024);
 *
 * Reactive(T)   re-exported from reactive/ (see reactive_vexspoke.h):
 *   Reactive(Vec4) *p = Reactive(Vec4)(initial);
 */

#endif

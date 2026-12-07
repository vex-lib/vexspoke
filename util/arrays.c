#include "vex.h"
#include "util/arrays.h"

;;DEFINITION
/**
 * ============================================================================
 * DEFINITION: Arrays
 * ============================================================================
 * The Arrays utility, ported from util/Arrays.java: in-place quicksort and
 * binary search over caller-owned int32/int64 buffers, plus byte fill and
 * memcpy-backed block copy. Pure procedural, no state, no allocation; all
 * buffers are caller-owned and mutated in place.
 * ============================================================================
 */

;;OVERVIEW
/**
 * ============================================================================
 * MODULE: Arrays (util/arrays.c)
 * ============================================================================
 * the Arrays utility, ported from util/Arrays.java.
 *
 * STRUCT FIELDS: none, procedural (operates on caller int32/int64/byte buffers (in-place))
 *
 * FUNCTION REGISTRY:
 * ----------------------------------------------------------------------------
 * Core Functions:
 *   - Arrays_sortInt(data, length)
 *   - Arrays_sortLong(data, length)
 *   - Arrays_binarySearchInt(data, length, key)
 *   - Arrays_binarySearchLong(data, length, key)
 *   - Arrays_fill(data, length, value)
 *   - Arrays_copy(src, dest, Bytes)
 * ============================================================================
 */


/**
 * arrays.c, Arrays port (Legacy: util/Arrays.java). Quicksort + search over
 * int32/int64 buffers, memcpy-backed block ops.
 */

/** would or should or will support other stuff, and maybe support struct based on field itself and compare... */

/** Exchanges two positions in an int32 buffer. */
static fn swap_int(i32 *data, bytes i, bytes j) {
    if (i == j)
        return;
    i32 temp = data[i];
    data[i] = data[j];
    data[j] = temp;
}

/** Partitions the inclusive integer range around its final element as pivot. */
static bytes partition_int(i32 *data, bytes low, bytes high) {
    i32 pivot = data[high];
    bytes i = low;
    for (bytes j = low; j < high; j++) {
        if (data[j] <= pivot) {
            swap_int(data, i, j);
            i++;
        }
    }
    swap_int(data, i, high);
    return i;
}

/** Recursively sorts an inclusive int32 range in place. */
static fn quicksort_int(i32 *data, bytes low, bytes high) {
    if (low >= high)
        return;
    bytes pi = partition_int(data, low, high);
    if (pi > low)
        quicksort_int(data, low, pi - 1);
    if (pi < high)
        quicksort_int(data, pi + 1, high);
}

/** Exchanges two positions in an int64 buffer. */
static fn swap_long(i64 *data, bytes i, bytes j) {
    if (i == j)
        return;
    i64 temp = data[i];
    data[i] = data[j];
    data[j] = temp;
}

/** Partitions the inclusive i64 range around its final element as pivot. */
static bytes partition_long(i64 *data, bytes low, bytes high) {
    i64 pivot = data[high];
    bytes i = low;
    for (bytes j = low; j < high; j++) {
        if (data[j] <= pivot) {
            swap_long(data, i, j);
            i++;
        }
    }
    swap_long(data, i, high);
    return i;
}

/** Recursively sorts an inclusive int64 range in place. */
static fn quicksort_long(i64 *data, bytes low, bytes high) {
    if (low >= high)
        return;
    bytes pi = partition_long(data, low, high);
    if (pi > low)
        quicksort_long(data, low, pi - 1);
    if (pi < high)
        quicksort_long(data, pi + 1, high);
}

/** Sorts the supplied int32 values in ascending order in place. */
fn Arrays_sortInt(i32 *data, bytes length) {
    if (!data || length <= 1)
        return;
    quicksort_int(data, 0, length - 1);
}

/** Sorts the supplied int64 values in ascending order in place. */
fn Arrays_sortLong(i64 *data, bytes length) {
    if (!data || length <= 1)
        return;
    quicksort_long(data, 0, length - 1);
}

/** Searches an ascending int32 array; returns its index or -(insertion point + 1). */
i64 Arrays_binarySearchInt(readonly i32 *data, bytes length, i32 key) {
    if (!data)
        return -1;
    bytes low = 0;
    bytes high = length;
    while (low < high) {
        bytes mid = low + (high - low) / 2;
        i32 mid_val = data[mid];
        if (mid_val < key)
            low = mid + 1;
        else if (mid_val > key)
            high = mid;
        else
            return (i64) mid;
    }
    return -(i64) (low + 1);
}

/** Searches an ascending int64 array; returns its index or -(insertion point + 1). */
i64 Arrays_binarySearchLong(readonly i64 *data, bytes length, i64 key) {
    if (!data)
        return -1;
    bytes low = 0;
    bytes high = length;
    while (low < high) {
        bytes mid = low + (high - low) / 2;
        i64 mid_val = data[mid];
        if (mid_val < key)
            low = mid + 1;
        else if (mid_val > key)
            high = mid;
        else
            return (i64) mid;
    }
    return -(i64) (low + 1);
}

/** Fills the byte span with the repeated value. */
fn Arrays_fill(u8 *data, bytes length, u8 value) {
    if (!data || length == 0)
        return;
    memset(data, value, length);
}

/** Copies Bytes bytes from src to dest; the spans must not overlap. */
fn Arrays_copy(readonly u8 *src, u8 *dest, bytes Bytes) {
    if (!src || !dest || Bytes == 0)
        return;
    memcpy(dest, src, Bytes);
}

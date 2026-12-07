#ifndef ALGO_SEGMENT_INDEX_H
#define ALGO_SEGMENT_INDEX_H

#include "vex.h"
#include "substrate/variable/variable_hash_map.h"
#include "substrate/variable/variable_mini_map.h"
#include "struct/chunked_list.h"

/**
 * algo/segment_index.h, positional segment index for dotted-name search.
 *
 * The Relational Engine's search algorithm. A registered name is one flat
 * dotted string (character.position.x); a QUERY is a '.',-split filter, and the
 * dot is a splitter, never an address, searching "b.sh.c" matches "a.b.sh.c" without
 * knowing the parent, and searching "x" alone is broad on purpose.
 *
 * The index is positional (the textbook phrase-search shape):
 *
 * segment  to  postings [ (entry, position) ... ]     "x"  to  [(17,2), (23,1)]
 *
 * A query resolves each segment's postings, walks the RAREST one, and verifies
 * the rest contiguously with a binary search, no full scan. Ranking is
 * exact (whole name) > suffix (trailing segments) > contains, then by match
 * start, then shorter name, then lexicographic, fully deterministic.
 *
 * COLD PATH ONLY (the Cold-Only Reflection Law): the query is the cold
 * rendezvous, and its walk site carries the ;;INTENTION marker. Never a frame.
 */

#define SEGMENT_NAME_BYTES 24u
#define SEGMENT_NAME_MAX 23u
/** A valid dotted name of at most 23 chars holds at most ceil(23/2) = 12 segments. */
#define SEGMENT_QUERY_SEGMENTS_MAX 12u
#define SEGMENT_ENTRY_NONE UINT32_MAX

/** Match tiers (rank order): exact whole-name, trailing suffix, contiguous anywhere. */
#define SEGMENT_MATCH_EXACT 0u
#define SEGMENT_MATCH_SUFFIX 1u
#define SEGMENT_MATCH_CONTAINS 2u

/**
 * SLOT RECORD (owned by SegmentIndex, behaviorless): one posting.
 *
 * u32 entry    - entry id
 * u32 position - segment position within the entry's name
 */
typedef struct SegmentPosting {
    u32 entry;
    u32 position;
} SegmentPosting;

/**
 * SLOT RECORD (owned by SegmentIndex, behaviorless): one indexed entry.
 *
 * utf8 name[SEGMENT_NAME_BYTES] - folded dotted name
 * pointer payload               - caller's value (the reflection search stores the VariableSlot*)
 * u32 segments                  - segment count
 * u32 pad                       - explicit padding
 */
typedef struct SegmentEntry {
    utf8 name[SEGMENT_NAME_BYTES];
    pointer payload;
    u32 segments;
    u32 pad;
} SegmentEntry;

/**
 * One ranked result.
 *
 * pointer payload - the entry's payload
 * u32 entry       - entry id
 * u32 start       - segment position where the match begins
 * u32 tier        - SEGMENT_MATCH_*
 */
typedef struct SegmentMatch {
    pointer payload;
    u32 entry;
    u32 start;
    u32 tier;
} SegmentMatch;

/**
 * bool active               - runtime-active flag
 * u32 count                 - indexed entries (== entry row count)
 * ChunkedList *entries      - never-moved SegmentEntry rows
 * VariableHashMap *postings - segment  to  ChunkedList* of SegmentPosting
 */
typedef struct SegmentIndex {
    bool active;
    u32 count;
    ChunkedList entries;
    VariableHashMap *postings;
} SegmentIndex;

/**
 * --- Path splitting (the '.' splitter) ---
 * Number of '.'-separated segments in a valid path; 0 when null, empty, has an
 * empty segment (leading/trailing/d64 dot), or a segment over SEGMENT_NAME_MAX.
 */
bytes SegmentIndex_segmentCount(string path);
/**
 * Copy segment `index` into out (bounded, NUL-terminated). Returns the length,
 * or -1 on a null out / i16 buffer / index past the end.
 */
i32 SegmentIndex_segment(string path, bytes index, utf8 *out, bytes cap);

/** --- Constructors --- */
bool SegmentIndex_init(SegmentIndex *index);
fn SegmentIndex_shutdown(SegmentIndex *index);
SegmentIndex *SegmentIndex_0();
fn SegmentIndex_free(SegmentIndex *index);
#define SegmentIndex(...) CONSTRUCTOR_DISPATCH(SegmentIndex, __VA_ARGS__)

/**
 * --- Core functions ---
 * Drop every entry + posting, keeping the index usable.
 */
fn SegmentIndex_clear(SegmentIndex *index);
/**
 * Index a name (folded + segmented + posted). Returns the entry id, or
 * SEGMENT_ENTRY_NONE on an invalid name or OOM.
 */
u32 SegmentIndex_add(SegmentIndex *index, string name, pointer payload);
/**
 * (Re)build the whole index from every live map entry, payload = the VariableSlot*.
 * Returns the entry count.
 */
bytes SegmentIndex_buildFrom(SegmentIndex *index, VariableHashMap *map);
/** (Re)build from a scoped mini map (field/method search), payload = the VariableSlot*. */
bytes SegmentIndex_buildFromMini(SegmentIndex *index, VariableMiniMap *map);
/**
 * Ranked search (dest-last + truncation flag). Returns the total match count;
 * at most cap are written, best first.
 */
bytes SegmentIndex_query(readonly SegmentIndex *index, string query, SegmentMatch *out, bytes cap, bool *outTruncated);

/** --- Getters (null-safe) --- */
u32 SegmentIndex_count(readonly SegmentIndex *index);
bool SegmentIndex_isEmpty(readonly SegmentIndex *index);

/** --- String projections (the toString Law) --- */
fn SegmentIndex_toString(readonly SegmentIndex *index, utf8 *dest, bytes cap, bool *outTruncated);
fn SegmentIndex_toStringStruct(readonly SegmentIndex *index, utf8 *dest, bytes cap, bool *outTruncated);

/** Internal build callback context carrying the target SegmentIndex. */
typedef struct BuildCtx {
    SegmentIndex *index;
} BuildCtx;

#endif

#ifndef REGEX_NODELIST_H
#define REGEX_NODELIST_H

#include "vex.h"

/**
 * regex/nodelist.h, the RegexNodeList: the flat AST a parse produces and the
 * program builder walks. Single Class Per File Law: RegexNodeList (owning the
 * behaviorless RegexNode slot records).
 *
 * Data-Oriented Storage Law: the tree is a flat, index-based array. Children
 * are indices, never pointers, so the array can grow (engine-arena realloc)
 * without invalidating a single reference. Nothing here interprets a node;
 * regex/parser.c fills it and regex/program.c emits from it.
 */

/** Not-a-node sentinel (an out-of-range or refused index). */
#define REGEX_NODE_NONE UINT32_MAX

/** Unbounded upper bound for a {m,} repetition. */
#define REGEX_REP_INF 0xFFFFFFFFu

/**
 * What a node means. The parser writes this tag; the program builder switches
 * on it.
 *
 * REGEX_NODE_EMPTY  - matches the empty string
 * REGEX_NODE_CHAR   - one literal byte (already folded)
 * REGEX_NODE_ANY    - '.', one byte, newline unless REGEX_DOTALL
 * REGEX_NODE_CLASS  - one byte in class bitmap clsIndex
 * REGEX_NODE_BOL    - '^', zero width
 * REGEX_NODE_EOL    - '$', zero width
 * REGEX_NODE_CONCAT - a then b.sh
 * REGEX_NODE_ALT    - a or b.sh
 * REGEX_NODE_STAR   - a*
 * REGEX_NODE_PLUS   - a+
 * REGEX_NODE_QUEST  - a?
 * REGEX_NODE_REPEAT - a{repMin,repMax}
 * REGEX_NODE_GROUP  - capturing group `group` around a
 */
typedef enum RegexNodeKind {
    REGEX_NODE_EMPTY = 0,
    REGEX_NODE_CHAR,
    REGEX_NODE_ANY,
    REGEX_NODE_CLASS,
    REGEX_NODE_BOL,
    REGEX_NODE_EOL,
    REGEX_NODE_CONCAT,
    REGEX_NODE_ALT,
    REGEX_NODE_STAR,
    REGEX_NODE_PLUS,
    REGEX_NODE_QUEST,
    REGEX_NODE_REPEAT,
    REGEX_NODE_GROUP
} RegexNodeKind;

/**
 * SLOT RECORD: one AST node, owned by exactly one RegexNodeList, behaviorless.
 *
 * u8 kind      - RegexNodeKind
 * u8 byte      - literal byte for REGEX_NODE_CHAR (already folded)
 * u16 reserved - keeps the record naturally aligned
 * u32 a        - first child / class index
 * u32 b        - second child (concatenation, alternation)
 * u32 repMin   - REGEX_NODE_REPEAT lower bound
 * u32 repMax   - REGEX_NODE_REPEAT upper bound (REGEX_REP_INF = none)
 * u32 group    - capturing group number (0 = non-capturing)
 * u32 clsIndex - class bitmap index for REGEX_NODE_CLASS
 */
typedef struct RegexNode {
    u8  kind;
    u8  byte;
    u16 reserved;
    u32 a;
    u32 b;
    u32 repMin;
    u32 repMax;
    u32 group;
    u32 clsIndex;
} RegexNode;

/**
 * A flat, growable array of nodes in the engine arena.
 *
 * RegexNode *nodes - engine-arena block of `capacity` nodes
 * u32 count        - nodes in use
 * u32 capacity     - nodes allocated
 */
typedef struct RegexNodeList {
    RegexNode *nodes;
    u32   count;
    u32   capacity;
} RegexNodeList;

/** Create an empty list; allocates nothing. */
RegexNodeList RegexNodeList_0();
#define RegexNodeList(...) CONSTRUCTOR_DISPATCH(RegexNodeList, __VA_ARGS__)

/**
 * Append a zeroed node of the given kind. Returns its index, or
 * REGEX_NODE_NONE when the arena refused growth.
 */
u32 RegexNodeList_add(RegexNodeList *list, u8 kind);

/** Borrowed mutable node, or nullptr when index is out of range. */
RegexNode *RegexNodeList_get(RegexNodeList *list, u32 index);

/** Borrowed read-only node, or nullptr when index is out of range. */
readonly RegexNode *RegexNodeList_at(readonly RegexNodeList *list, u32 index);

/** Release the node block and zero the list. */
fn RegexNodeList_free(RegexNodeList *list);

#endif

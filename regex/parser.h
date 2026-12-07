#ifndef REGEX_PARSER_H
#define REGEX_PARSER_H

#include "vex.h"
#include "regex/charclass.h"
#include "regex/nodelist.h"

/**
 * regex/parser.h, the RegexParser: pattern bytes in, AST plus class bitmaps
 * out. Single Class Per File Law: RegexParser.
 *
 * Recursive descent with the usual precedence: alternation < concatenation <
 * repetition < atom. It owns the node list and the class-bitmap array it
 * fills; the public compile entry (regex/regex.c) reads them, takes the
 * classes, and frees the parser. A parse either produces a complete tree or
 * records exactly one rejection reason and produces nothing usable, never a
 * half-linked AST.
 *
 * Compile-time case folding is decided here (the caller passes ignoreCase),
 * so the compiled program and its bitmaps already carry both cases and the
 * match-time code never folds.
 */

/**
 * Documented safety ceilings, owned here because this unit enforces them.
 * Each is a refusal with a stated reason, never a silent truncation.
 */
#define REGEX_MAX_NODES   8192u /** AST nodes (also bounds the emitter's recursion) */
#define REGEX_MAX_CLASSES 4096u /** class bitmaps in one pattern */
#define REGEX_MAX_DEPTH   128u /** group nesting */
#define REGEX_MAX_REPEAT  1000u /** an explicit {m,n} bound */

/**
 * string pattern     - borrowed pattern text (not owned)
 * bytes length            - pattern byte length
 * bytes pos               - parse cursor
 * bool ignoreCase         - fold ASCII case while building the AST
 * RegexNodeList nodes     - the AST being built (owned)
 * RegexCharClass *classes - growable class bitmaps (owned)
 * u32 classCount          - classes in use
 * u32 classCapacity       - classes allocated
 * u32 groupCount          - capturing groups seen
 * u32 depth               - current group nesting depth
 * bool failed             - a rejection was recorded
 * string error       - first rejection reason (static text)
 */
typedef struct RegexParser {
    string pattern;
    bytes          length;
    bytes          pos;
    bool            ignoreCase;
    RegexNodeList   nodes;
    RegexCharClass *classes;
    u32        classCount;
    u32        classCapacity;
    u32        groupCount;
    u32        depth;
    bool            failed;
    string error;
} RegexParser;

/** Create a parser over a borrowed pattern. Allocates nothing. */
RegexParser RegexParser_3(string pattern, bytes length, bool ignoreCase);
#define RegexParser(...) CONSTRUCTOR_DISPATCH(RegexParser, __VA_ARGS__)

/**
 * Parse the whole pattern. Returns the root node index, or REGEX_NODE_NONE
 * when the pattern is malformed or a ceiling was reached.
 */
u32 RegexParser_parse(RegexParser *parser);

/** True when the last parse completed without a rejection. */
bool RegexParser_ok(readonly RegexParser *parser);

/** The rejection reason, or nullptr when the parse was clean. */
string RegexParser_error(readonly RegexParser *parser);

/** The parsed AST (borrowed; valid until RegexParser_free). */
RegexNodeList *RegexParser_nodes(RegexParser *parser);

/** Capturing groups found (group 0 is the implicit whole match). */
u32 RegexParser_groupCount(readonly RegexParser *parser);

/**
 * Transfer the class-bitmap array to the caller and write its count. The
 * parser forgets it, so RegexParser_free will not release it.
 */
RegexCharClass *RegexParser_releaseClasses(RegexParser *parser, u32 *outCount);

/** Release the AST and any un-transferred class array. Null-safe. */
fn RegexParser_free(RegexParser *parser);

#endif

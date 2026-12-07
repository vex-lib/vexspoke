#ifndef NET_JSON_H
#define NET_JSON_H

#include "vex.h"

/**
 * net/json.h, off-heap JSON documents (Legacy: net/JSON.java).
 *
 * Parses into a CALLER-OWNED document: a fixed node pool plus two fixed text
 * arenas (keys+strings share one, numbers none). No malloc anywhere, a
 * document that does not fit simply reports failure, and the embedder sizes
 * the pool for its payload class. Values are views INTO your input buffer;
 * only escaped strings are copied (into the scratch arena) during parse.
 *
 * Writer builds into a caller byte buffer the same way.
 */

/**
 * Recursive-descent depth bound. This is a C-STACK SAFETY limit, not a payload
 * policy: parseValue checks depth at entry and FAILS CLOSED beyond it, so no input
 * can recurse further and overflow the stack. 32 matches the host admission bound.
 * Need deeper documents? add a separate NON-RECURSIVE parse entry rather than
 * raising this constant.
 */
#define JSON_MAX_DEPTH 32

typedef enum {
    JSON_NULL = 0,
    JSON_FALSE,
    JSON_TRUE,
    JSON_NUMBER,
    JSON_STRING,
    JSON_ARRAY,
    JSON_OBJECT,
} JsonType;

typedef i32 JsonRef; /** index into the doc's node pool; <0 = none */

typedef struct JsonStringView {
    string data;
    u32 length;
} JsonStringView;

/**
 * JsonRef child  - first element/member
 * JsonRef next   - next sibling
 * u32 offset     - string/key start (in src, or scratch when inScratch)
 * u32 length     - string/key length (decoded)
 * bool inScratch - true when offset points into the decode arena
 * d64 number     - JSON_NUMBER payload
 */
typedef struct JsonNode {
    JsonType type;
    JsonRef child;
    JsonRef next;
    u32 offset;
    u32 length;
    bool inScratch;
    d64 number;
} JsonNode;

/**
 * JsonNode *nodes - caller-owned pool
 * string src - input text (must outlive all string views)
 * utf8 *scratch   - caller-owned: decoded escape copies
 * bool ok         - parse result
 */
typedef struct JsonDoc {
    JsonNode *nodes;
    u32 nodeCap;
    u32 nodeCount;

    string src;
    utf8 *scratch;
    u32 scratchCap;
    u32 scratchUsed;

    JsonRef root;
    bool ok;
} JsonDoc;

/** Parse `text` (NUL-terminated) using caller storage. Returns (*doc).ok. */
bool Json_parse(JsonDoc *doc, JsonNode *nodes, u32 nodeCap,
                utf8 *scratch, u32 scratchCap, string text);

/** --- Navigation --- */
JsonRef Json_root(readonly JsonDoc *doc);
bool Json_ok(readonly JsonDoc *doc);

/** Object member lookup by key (objects only). JSON_NONE-ref when missing. */
JsonRef Json_member(readonly JsonDoc *doc, JsonRef obj, string key);
/** Array/object element by ordinal; JSON_NONE-ref when _out of range. */
JsonRef Json_at(readonly JsonDoc *doc, JsonRef node, u32 index);
u32 Json_count(readonly JsonDoc *doc, JsonRef node); /** array/object arity */

JsonType Json_type(readonly JsonDoc *doc, JsonRef ref);
bool Json_bool(readonly JsonDoc *doc, JsonRef ref);
d64 Json_number(readonly JsonDoc *doc, JsonRef ref);
/** String view (NUL-terminated when it came through scratch; use the length). */
string Json_string(readonly JsonDoc *doc, JsonRef ref, u32 *lengthOut);
/** Object member key of a node. */
string Json_key(readonly JsonDoc *doc, JsonRef ref, u32 *lengthOut);

/**
 * --- JS-flex helpers (defaults + paths, still zero-alloc) ---
 * Member-exists check (objects only). False on nullptr/missing/wrong type.
 */
bool Json_has(readonly JsonDoc *doc, JsonRef obj, string key);
/**
 * Dotted path lookup: "a.b.sh[0].c" (~ _.get). Array suffixes repeat
 * ("m[0][1]"). Returns value ref or -1 when any hop misses.
 */
JsonRef Json_path(readonly JsonDoc *doc, JsonRef root, string path);
/** Value getters with JS `??` defaults: wrong-type/missing ref  to  def. */
bool Json_getBool(readonly JsonDoc *doc, JsonRef ref, bool def);
d64 Json_getNumber(readonly JsonDoc *doc, JsonRef ref, d64 def);
/**
 * Borrow a JSON_STRING view. The data is length-delimited, not necessarily NUL
 * terminated. Invalid refs and wrong types return {nullptr, 0}.
 */
JsonStringView Json_getString(readonly JsonDoc *doc, JsonRef ref);

/**
 * --- Writer ---
 * Appends a JSON rendering of value into _out (NUL-terminated). Strings are
 * escaped. Returns Bytes written (excluding NUL) or -1 when _out ran _out.
 */
i64 Json_writeNumber(utf8 *out, bytes cap, d64 v);
i64 Json_writeString(utf8 *out, bytes cap, string s);
i64 Json_writeBool(utf8 *out, bytes cap, bool v);

/**
 * Streaming builder (~ JSON.stringify): appends into caller storage,
 * bounded, zero-alloc. Any overflow flips ok once and later calls no-op.
 */
typedef struct JsonWriter {
    utf8 *out;
    bytes cap;
    bytes used;
    bool ok;
    i32 depth;
    bool needComma[JSON_MAX_DEPTH];
} JsonWriter;

JsonWriter JsonWriter_2(utf8 *out, bytes cap);
#define JsonWriter(...) CONSTRUCTOR_DISPATCH(JsonWriter, __VA_ARGS__)
bool JsonWriter_ok(readonly JsonWriter *w);
bytes JsonWriter_used(readonly JsonWriter *w);
bool Json_beginObject(JsonWriter *w);
bool Json_endObject(JsonWriter *w);
bool Json_beginArray(JsonWriter *w);
bool Json_endArray(JsonWriter *w);
bool Json_addKey(JsonWriter *w, string k);
bool Json_stringVal(JsonWriter *w, string s);
bool Json_numberVal(JsonWriter *w, d64 v);
bool Json_boolVal(JsonWriter *w, bool v);
bool Json_nullVal(JsonWriter *w);
bool Json_rawVal(JsonWriter *w, string raw);

#endif

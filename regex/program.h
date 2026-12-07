#ifndef REGEX_PROGRAM_H
#define REGEX_PROGRAM_H

#include "vex.h"
#include "regex/nodelist.h"

/**
 * regex/program.h, the RegexProgram: the compiled instruction array, the
 * Thompson construction that emits it from the AST, and the instruction
 * vocabulary a matcher executes. Single Class Per File Law: RegexProgram.
 *
 * The program is flat and index-addressed: a SPLIT or JUMP names a target by
 * instruction index, never a pointer, so the array can grow and move beneath
 * the emitter without invalidating a branch it already wrote.
 */

/** Documented ceiling on one compiled program (bounds {m,n} expansion). */
#define REGEX_MAX_PROGRAM 32768u

/**
 * The instruction set. Every instruction is one machine step in the simulation.
 *
 * REGEX_OP_CHAR  - consume byte
 * REGEX_OP_ANY   - consume any byte (newline unless DOTALL at runtime)
 * REGEX_OP_CLASS - consume a byte in class bitmap a
 * REGEX_OP_SPLIT - fork to a (priority) and b.sh
 * REGEX_OP_JUMP  - continue at a
 * REGEX_OP_SAVE  - record the subject offset into capture slot a
 * REGEX_OP_BOL   - zero width: start of subject or line
 * REGEX_OP_EOL   - zero width: end of subject or line
 * REGEX_OP_MATCH - the program accepted
 */
typedef enum RegexOp {
    REGEX_OP_CHAR = 0,
    REGEX_OP_ANY,
    REGEX_OP_CLASS,
    REGEX_OP_SPLIT,
    REGEX_OP_JUMP,
    REGEX_OP_SAVE,
    REGEX_OP_BOL,
    REGEX_OP_EOL,
    REGEX_OP_MATCH
} RegexOp;

/**
 * One compiled instruction; a/b.sh mean target index, class index or save slot
 * depending on op.
 *
 * u8 op        - RegexOp
 * u8 byte      - literal byte for REGEX_OP_CHAR (already folded)
 * u16 reserved - keeps the record 12 Bytes and naturally aligned
 * u32 a        - first operand
 * u32 b        - second operand
 */
typedef struct RegexInst {
    u8  op;
    u8  byte;
    u16 reserved;
    u32 a;
    u32 b;
} RegexInst;

/**
 * A flat, growable instruction array in the engine arena.
 *
 * RegexInst *insts - engine-arena block of `capacity` instructions
 * u32 count        - instructions in use
 * u32 capacity     - instructions allocated
 */
typedef struct RegexProgram {
    RegexInst *insts;
    u32   count;
    u32   capacity;
} RegexProgram;

/** Create an empty program; allocates nothing. */
RegexProgram RegexProgram_0();
#define RegexProgram(...) CONSTRUCTOR_DISPATCH(RegexProgram, __VA_ARGS__)

/**
 * Emit the Thompson program for an AST rooted at `root`. Returns false when
 * the instruction ceiling is reached or the arena refuses; the program is then
 * unusable and must be freed.
 */
bool RegexProgram_build(RegexProgram *program, readonly RegexNodeList *nodes, u32 root);

/** Instructions in use. */
u32 RegexProgram_count(readonly RegexProgram *program);

/** Borrowed instruction, or nullptr when index is out of range. */
readonly RegexInst *RegexProgram_at(readonly RegexProgram *program, u32 index);

/** Release the instruction block and zero the program. */
fn RegexProgram_free(RegexProgram *program);

#endif

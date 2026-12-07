/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_command003e4440.h"
#include "tlg_hks.h"
#include "tlg_hks_string.h"
#include "tlg_math.h"

extern Type00503fb0 *D_57ce8f8; /* derived name: the edge's type (FUN_00344f60) */

/* derived names: a question about an edge that FUN_00349d90 answers: the
 * kind of question at +0x0 (0 for the spaces), the edge at +0x8, the two
 * points at +0x10 and +0x20, a limit at +0x30 (-1 for none), at +0x34 set
 * for the spaces at the edge's ends rather than between the points (those
 * read from the edge's +0x278 and +0x27c), and the answers: found at +0x38,
 * the spaces above, right and left at +0x3c to +0x44 and at the ends at
 * +0x60 and +0x64 */
struct EdgeQuery00349d90 { /* derived name */

    EdgeQuery00349d90()
        : kind(0), limit(-1.0f), atEnds(0), found(0), spaceTop(0), spaceRight(0), spaceLeft(0),
          spaceStartForward(0), spaceEndForward(0)
    {
    }

    int kind;                /* +0x0 */
    Object016b9108 *edge;    /* +0x8 */
    Float4A from;            /* +0x10 */
    Float4A to;              /* +0x20 */
    float limit;             /* +0x30 */
    int atEnds;              /* +0x34 */
    int found;               /* +0x38 */
    float spaceTop;          /* +0x3c */
    float spaceRight;        /* +0x40 */
    float spaceLeft;         /* +0x44 */
    u8 unknown48[0x18];      /* +0x48: not traced */
    float spaceStartForward; /* +0x60 */
    float spaceEndForward;   /* +0x64 */
};

/* the answers written into the question (its body not written) */
void FUN_00349d90(EdgeQuery00349d90 *query); /* derived name */

/* the keys of the table (more than three of the game's strings: each
 * declared by its address, docs/LEGAL.md) */
extern const char D_1564b63[9];  /* derived name: the space above */
extern const char D_1564b6c[11]; /* derived name: the space to the right */
extern const char D_1564b77[10]; /* derived name: the space to the left */
extern const char D_1564b81[18]; /* derived name: the space forward of the start */
extern const char D_1564b93[16]; /* derived name: the space forward of the end */

/* derived name: pushes a string of a known array, its length its size less one */
template <unsigned long size>
static inline void pushKnown(lua_State *state, const char (&string)[size])
{
    FUN_013aacc0(state, string, size - 1);
}

/* the script C function "CondorGetEdgeSpaceInfo" (FUN_002212a0 registers
 * it): the first argument an edge (of the type D_57ce8f8 points to), the
 * second a mode: 1 for the spaces forward of the edge's ends, 0 for the
 * spaces above, right and left between the two points of the third and
 * fourth arguments. A table of them when FUN_00349d90 finds them (one
 * result), else none. */
// NONMATCHING: in a mini with func_00503fb0.cpp 959 bytes for 965, every block the base's in its
// order (case 0 first in the source gives the base's test of 1 first: the switch's last cluster is
// the case whose block follows) and the frame's objects in the base's order, 0x10 lower: the base
// keeps the result's zero in r14 from before the mode's tests across FUN_00349d90 (one zero for
// every failure after the mode is read, `xor r14d, r14d` at 0x3240ed, and r12 for the edge, one more
// push); this build makes each zero after its test, in eax. As FUN_0031fb10's: the cases' locals end
// their lifetimes in joins of their own, so the failures do not meet in one phi (MachineCSE leaves
// the zeros apart). 3 compiles. Round 1293E (1 compile): the early-return form of the matched
// sibling FUN_003ce190 (each failure `return 0`, the switch's fall-out `return 0`) keeps the zero
// in eax per exit too, 951 bytes: the form below stays.
int FUN_00323fe0(lua_State *state) /* derived name */
{
    int results = 0;
    Object016b9108 *object = 0;
    ArgumentReader00c8c290 reader(state);
    FUN_00c8c290(&reader, &object);
    if (object && object->isKindOf(D_57ce8f8)) {
        Object016b9108 *edge = object;
        long mode = 0;
        ArgumentReader00c8c290 modeReader(state, 1);
        FUN_00c8d080(&modeReader, &mode);
        switch (mode) {
        case 0: {
            Float4A from;
            ArgumentReader00c8c290 fromReader(state, 2);
            FUN_00c8edb0(&fromReader, &from);
            Float4A to;
            ArgumentReader00c8c290 toReader(state, 3);
            FUN_00c8edb0(&toReader, &to);
            EdgeQuery00349d90 query;
            query.edge = edge;
            query.from = from;
            query.to = to;
            FUN_00349d90(&query);
            if (query.found) {
                FUN_00d91880(state, 0, 0);
                pushKnown(state, D_1564b63);
                pushNumber(state, query.spaceTop);
                setTable(state);
                pushKnown(state, D_1564b6c);
                pushNumber(state, query.spaceRight);
                setTable(state);
                pushKnown(state, D_1564b77);
                pushNumber(state, query.spaceLeft);
                setTable(state);
                results = 1;
            }
            break;
        }
        case 1: {
            EdgeQuery00349d90 query;
            query.edge = edge;
            query.atEnds = 1;
            FUN_00349d90(&query);
            if (query.found) {
                FUN_00d91880(state, 0, 0);
                pushKnown(state, D_1564b81);
                pushNumber(state, query.spaceStartForward);
                setTable(state);
                pushKnown(state, D_1564b93);
                pushNumber(state, query.spaceEndForward);
                setTable(state);
                results = 1;
            }
            break;
        }
        }
    }
    return results;
}

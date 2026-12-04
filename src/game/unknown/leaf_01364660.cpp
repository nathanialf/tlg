/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_game_value004af700.h"

/* derived name: the w axis of func_006dbd70.cpp's unit (its VECTOR_W,
 * config/header_statics.base.txt), read here as four ints */
extern Value004af700 D_5814c80;

/* derived name: two ints set together (one 8-byte store of the pair) */
struct Pair01364660 { /* derived name */

    Pair01364660(int first, int second) : first(first), second(second) {}

    int first;  /* +0x0 */
    int second; /* +0x4 */
};

/* derived names: a record FUN_01360fd0, FUN_01364e80 and FUN_0136a700
 * reset (their bodies not traced): three pointers, three points, a fourth
 * pointer, a counted reference, a name, two pairs of ints, a point, an int and
 * two more pairs */
struct Record01364660 { /* derived name */
    void *unknown0;     /* +0x0 */
    void *unknown8;     /* +0x8 */
    void *unknown10;    /* +0x10 */
    u8 unknown18[0x8];
    Value004af700 point20;                    /* +0x20 */
    Value004af700 point30;                    /* +0x30 */
    Value004af700 point40;                    /* +0x40 */
    void *unknown50;                          /* +0x50 */
    AtomicRef0045c470<Object016b9108> held58; /* +0x58 */
    Name name60;                              /* +0x60 */
    Pair01364660 pair64;                      /* +0x64 */
    Pair01364660 pair6c;                      /* +0x6c */
    u8 unknown74[0xc];
    Value004af700 point80; /* +0x80 */
    int unknown90;         /* +0x90 */
    Pair01364660 pair94;   /* +0x94 */
    Pair01364660 pair9c;   /* +0x9c */

    void reset(); /* derived name */
};

// NONMATCHING: 85/106: the base stores the pairs at +0x64 and +0x6c as two 8-byte stores with +0x90 between them;
// the build joins the two pairs into one 16-byte store (DAGCombiner's MergeConsecutiveStores, the point's load ending
// the run). Neither field order nor int pairs keep them apart; the types of +0x64..+0x70 are the open question.
/* derived name: the record emptied, its points the w axis and its pairs set */
void Record01364660::reset()
{
    unknown0 = 0;
    unknown8 = 0;
    unknown10 = 0;
    point20.set(D_5814c80);
    point30.set(D_5814c80);
    point40.set(D_5814c80);
    unknown50 = 0;
    held58.clear();
    name60.release();
    pair64 = Pair01364660(-1, -1);
    pair6c = Pair01364660(-1, 0);
    point80.set(D_5814c80);
    pair94 = Pair01364660(0, -1);
    pair9c = Pair01364660(0, 0);
    unknown90 = 0;
}

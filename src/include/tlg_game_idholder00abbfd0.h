/* src/include/tlg_game_idholder00abbfd0.h: the object FUN_00abbfd0 asks
 * about, which the tasks' slot 7 is handed at +0x10 of its argument (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_IDHOLDER00ABBFD0_H
#define TLG_GAME_IDHOLDER00ABBFD0_H

#include "tlg_game_array.h"
#include "tlg_game_name.h"

/* derived names: an object holding a stack of ids (+0x5428, its depth at
 * +0x5430) and a list of ids (+0x5440, its count at +0x5448), with four
 * values at +0x3abc and their four flag bits at +0x39dc (bit n for the
 * value n: FUN_003f4010 tests bit 1 with the value at +0x3ac0, bit 3 with
 * +0x3ac8, bit 0 with +0x3abc, bit 2 with +0x3ac4) */
struct IdHolder00abbfd0 { /* derived name */
    u8 unknown0[0x39dc];
    int flags; /* +0x39dc */
    u8 unknown39e0[0xdc];
    float values[4]; /* +0x3abc */
    u8 unknown3acc[0x195c];
    int *stack; /* +0x5428 */
    int depth;  /* +0x5430 */
    u8 unknown5434[0xc];
    int *list; /* +0x5440 */
    u32 count; /* +0x5448 */

    int listAt(int index) const
    {
        return list[index];
    } /* derived name */
};

/* derived name: whether any of the `count` names asked for is on the
 * holder's stack (every entry from the top down, or only the top one) or
 * in its list (leaf_00abbfd0.cpp) */
int FUN_00abbfd0(IdHolder00abbfd0 *holder, const Name *names, u32 count, int wholeStack);

/* derived names: the argument the tasks' slot 7 is given (FUN_003f4010,
 * FUN_003f18f0, FUN_003f24f0): the object whose names are appended to at
 * +0x8, the holder FUN_00abbfd0 asks about at +0x10, the state of the four
 * checks at +0x20 and the limit's record at +0x28 */
struct State003f4010 /* derived name */
{
    u8 unknown0[0x24];
    /* +0x24: a name whose node is handed to FUN_00aaac60 when Object016a9518's
     * slot 7 does not take the target, then cleared */
    Name name24;
    Name target28; /* +0x28: the name of slot 7's target (Object016a9518) */
    int value2c;   /* +0x2c: copied with the target's name to the object's +0x5bc */
    /* +0x30: set by FUN_00abb6d0 with the names of the nodes whose
     * components it flags (+0x38), both cleared by FUN_00abbbe0 */
    int marked;
    u8 unknown34[0x4];
    Array05943280<Name> names; /* +0x38 */
    u8 unknown50[0x44];
    int unknown94; /* +0x94: cleared by Object016a9518's slot 7 when it acts */
    u8 unknown98[0x38];
    int held[4]; /* +0xd0: a flag for each of Object016a95d8's checks */
};

struct Limit003f4010 /* derived name */
{
    u8 unknown0[0xa4];
    float limit; /* +0xa4 */
};

struct Argument003f4010 /* derived name */
{
    u8 unknown0[0x8];
    struct Object003319f0 *object; /* +0x8 */
    IdHolder00abbfd0 *holder;      /* +0x10 */
    u8 unknown18[0x8];
    State003f4010 *state; /* +0x20 */
    Limit003f4010 *limit; /* +0x28 */
};

#endif

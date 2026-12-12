/* src/include/tlg_game_entry0057aea0.h: the 0x38-byte record of the tables FUN_0135a170,
 * FUN_0135a690 and FUN_013597c0 build (docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_ENTRY0057AEA0_H
#define TLG_GAME_ENTRY0057AEA0_H

#include "tlg_types.h"

/* derived names: a record of 0x38 bytes holding at +0x24 the inverse of a time shared by its
 * table (FUN_0057aea0). Its constructor is out of line (leaf_0057aea0.cpp) and has no copy of
 * its own in the base: every table's constructor holds it inline. It takes the value at +0x0
 * (1.0f for three records of FUN_013597c0's table, 0 for every other), clears every word but
 * +0x4 and sets the four at +0x10 to -1 (one 16-byte store of all-ones in every copy). The
 * words at +0x0, +0xc, +0x24, +0x2c and +0x34 are floats: no run of the zero words is stored
 * as one vector in any copy, and the vector of -1 words starts at +0x10. Only +0x24 is traced. */
struct Entry0057aea0 /* derived name */
{
    explicit Entry0057aea0(float value = 0.0f);

    float unknown0;   /* +0x0 */
    int unknown4;     /* +0x4: not set by the constructor */
    int unknown8;     /* +0x8 */
    float unknownc;   /* +0xc */
    int unknown10[4]; /* +0x10 */
    int unknown20;    /* +0x20 */
    float inverse24;  /* +0x24 */
    int unknown28;    /* +0x28 */
    float unknown2c;  /* +0x2c */
    int unknown30;    /* +0x30 */
    float unknown34;  /* +0x34 */
};

/* derived names: two rows of 13 records, made out of line (FUN_0135a690,
 * each row's loop unrolled in it) */
struct EntryPair0057aea0 /* derived name */
{
    Entry0057aea0 first[13];  /* +0x0 */
    Entry0057aea0 second[13]; /* +0x2d8 */
};

struct Table0057aea0 /* derived name */
{
    Table0057aea0();

    void setTime(float time); /* derived name */

    EntryPair0057aea0 pairs[2]; /* +0x0 */
    Entry0057aea0 last[13];     /* +0xb60 */
};

#endif

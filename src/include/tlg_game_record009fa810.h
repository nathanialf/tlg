/* src/include/tlg_game_record009fa810.h: the records FUN_009fa810 appends
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_RECORD009FA810_H
#define TLG_GAME_RECORD009FA810_H

#include "tlg_game_array.h"

/* derived names: the two pointers a record starts with (copied as one
 * 16-byte block: `vmovups xmm0, [rbx]` at 0x9fa8dc) */
struct Pair009fa810 { /* derived name */
    void *first;      /* +0x0 */
    void *second;     /* +0x8 */
};

/* derived names: a record of 32 bytes: two pointers, three ints and a
 * byte, copied member by member in its copy constructor's order (FUN_009fa810:
 * +0x10 first, then the pair, then +0x14, +0x18, +0x1c each on its own) */
struct Record009fa810 { /* derived name */

    /* the pair cleared as one 16-byte block (`vmovaps xmmword [rbp-0xb0]`
     * at 0xa15f11, its two pointers stored over it after) and the byte
     * cleared (0xa15f55) */
    Record009fa810() : pair(), unknown1c(0) {}

    Record009fa810(const Record009fa810 &o)
    {
        unknown10 = o.unknown10;
        pair = o.pair;
        unknown14 = o.unknown14;
        unknown18 = o.unknown18;
        unknown1c = o.unknown1c;
    }

    Pair009fa810 pair; /* +0x0 */
    int unknown10;     /* +0x10 */
    int unknown14;     /* +0x14 */
    int unknown18;     /* +0x18 */
    u8 unknown1c;      /* +0x1c */
};

/* derived names: the object whose records are kept at +0x40 */
struct Holder009fa810 { /* derived name */
    u8 unknown0[0x40];
    Array05943280<Record009fa810> records; /* +0x40 */
};

/* derived name: the record appended when both its pointers are set
 * (leaf_009fa810.cpp) */
void FUN_009fa810(Holder009fa810 *self, const Record009fa810 &record);

#endif

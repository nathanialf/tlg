/* src/include/tlg_game_record00503860.h: a 0x80-byte record copied member
 * by member by FUN_00503860, the part of Member013455b0 from +0x20
 * (tlg_game_part0134af20.h) (game region; docs/TARGETS.md). Every name here
 * is derived. */
#ifndef TLG_GAME_RECORD00503860_H
#define TLG_GAME_RECORD00503860_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"

/* derived names: a 64-byte block of four rows, moved unaligned */
struct Block00503860 { /* derived name */
    Float4 rows[4];
};

/* derived names: a 16-byte aligned vector, a float (-1 from
 * Member013455b0's reset) and an int (-1 from it), a 64-byte block and a
 * 16-byte one moved unaligned, a pointer between them (0 from the reset),
 * and a counted reference at +0x78 (emptied by the reset) replaced by
 * compare-and-swap. FUN_00503860 copies it member by member, out of line
 * (FUN_0136abc0 calls it both ways). */
struct Record00503860 {                          /* derived name */
    void operator=(const Record00503860 &other); /* FUN_00503860 */

    Float4A unknown0; /* +0x0 */
    float unknown10;  /* +0x10 */
    int unknown14;    /* +0x14 */
    u8 unknown18[0x8];
    Block00503860 unknown20;                     /* +0x20 */
    void *unknown60;                             /* +0x60 */
    Float4 unknown68;                            /* +0x68 */
    AtomicRef0045c470<Object016b9108> unknown78; /* +0x78 */
};

#endif

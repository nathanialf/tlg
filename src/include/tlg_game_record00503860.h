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

/* derived names: four aligned vectors, assigned whole as two unaligned
 * 32-byte moves (FUN_00503860), copied one after the other, lane by lane, by
 * the copy constructor of the member that holds them (FUN_01347e20) */
struct Block00503860 { /* derived name */
    Float4A unknown0;  /* +0x0 */
    Float4A unknown10; /* +0x10 */
    Float4A unknown20; /* +0x20 */
    Float4A unknown30; /* +0x30 */
};

/* derived names: two bytes and one more, 4 bytes whole: FUN_00502600 clears
 * the three (`mov byte [r15+2], 0; mov word [r15], 0`) and copies them
 * whole from a hit (`mov eax, [rbp-0x50]; mov [r15], eax`) */
struct Surface00502600 { /* derived name */
    u16 unknown0;        /* +0x0 */
    u8 unknown2;         /* +0x2 */
};

/* derived names: three words of a face that go to a query's result as one value (eight bytes and
 * four, 0x21efca and 0x21efd9, then 0x21f0b5 and 0x21f0a9). That the third is the surface is
 * INFERRED: the same place in the 16 bytes below, which go from a grid's triangle to a hit whole
 * (0x21d21c, 0x21d221) */
struct Words01347230 {       /* derived name */
    u32 kinds;               /* +0x0: which of its object's kinds it is of (0x21f022) */
    int unknown4;            /* +0x4 */
    Surface00502600 surface; /* +0x8: 0x20 of its last byte: not taken (0x1053810) */
};

/* derived names: the 16 bytes of a record from +0x68, moved unaligned: a
 * face's words and the int behind them (FUN_00502600 takes the surface only
 * when the index is not negative). A result keeps them whole
 * (tlg_game_result013685a0.h: `vmovups` at 0x72267d and 0x7226bd, from the
 * record at +0x28 of a part's result), and FUN_0021d210 takes them from a
 * grid's triangle (Record00220c10) into its hit (0x21d21c, 0x21d221) */
struct Hit00503860 {     /* derived name */
    Words01347230 words; /* +0x0: the first two cleared as one with the pointers ahead (0x72255a) */
    int index;           /* +0xc: -1 for none (0x21e8cd) */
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
    /* +0x18: padding (FUN_01347e20 copies +0x10 and +0x14 as one 8-byte
     * move and nothing after them) */
    Block00503860 unknown20;                     /* +0x20 */
    void *unknown60;                             /* +0x60 */
    Hit00503860 unknown68;                       /* +0x68 */
    AtomicRef0045c470<Object016b9108> unknown78; /* +0x78 */
};

#endif

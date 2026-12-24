/* src/include/tlg_game_bounds01406110.h: the boxes found about a place and
 * the box about them (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_BOUNDS01406110_H
#define TLG_GAME_BOUNDS01406110_H

#include "tlg_game_array01343a80.h"
#include "tlg_game_object0139b6b0.h"
#include "tlg_game_object016b9108.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: the boxes found about a place and the box about them:
 * FUN_01406110's object (leaf_01406110.cpp: the flag at +0x38, the centre and
 * the half extent), whose address FUN_010ddf10 forms and passes to it
 * (0x10e09b1, 0x10e0ba0, 0x10e0c45). Object016c1380's constructor builds the
 * same members with -1 for the first (0x10a1a03 to 0x10a1b01, 0x10a1b3e to
 * 0x10a1c39): the first is an argument. The three clears stand behind the
 * last array and ahead of the fields after it (0x10d9b3d to 0x10d9b5b), the
 * constructor's body. Inferred: the class's end */
struct Bounds01406110 { /* derived name */

    Bounds01406110(int mask) : mask(mask), unknown4(-1), valid(0) /* 0x10d9afe */
    {
        valid = 0;
        unknown3c = 0;
        array60.removeAll();
    }

    int mask;                            /* +0x0: FUN_013825c0's last argument (0x10e0df9) */
    int unknown4;                        /* +0x4: -1 */
    Array01343a80<Entry01347230> array8; /* +0x8: destroyed by FUN_01347230 */
    Array01343a80<Ref00503fb0<Object016b9108>> array20; /* +0x20: destroyed by FUN_0134f620 */
    int valid;                                          /* +0x38: set once the first box is taken */
    int unknown3c;                                      /* +0x3c */
    Float4 center;                                      /* +0x40 */
    Float4 extent;                                      /* +0x50: half the size on each axis */
    Array01343a80<u32> array60;                         /* +0x60: elements not traced */
};

#endif

/* src/include/tlg_game_value00acfd10.h: the component of the type the
 * pointer at 0x5945fa0 holds, seen through its int at +0x58 (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_VALUE00ACFD10_H
#define TLG_GAME_VALUE00ACFD10_H

#include "tlg_types.h"

/* the component of the type D_5945fa0 points to: an int at +0x58 whose
 * change is marked in bit 0 of the flags at +0x20 (FUN_00acfd10,
 * FUN_002c4300) */
struct Value00acfd10 { /* derived name */
    u8 unknown0[0x20];
    int flags; /* +0x20 */
    u8 unknown24[0x34];
    int unknown58; /* +0x58 */

    void set58(int value) /* derived name */
    {
        unknown58 = value;
        flags |= 1;
    }
};

#endif

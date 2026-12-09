/* src/include/tlg_game_object00d4ece0.h: the object FUN_00d4ece0 makes the
 * animation buffer for (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_OBJECT00D4ECE0_H
#define TLG_GAME_OBJECT00D4ECE0_H

#include "tlg_types.h"
#include "tlg_game_owner00c69e10.h"

/* derived names: an object with two buffer owners (+0x88 may be none,
 * +0x1f8), the source its counts come from (+0x100), two counts (+0x1a0,
 * +0x1a4) and 0x30 bytes FUN_00d4ece0 clears (+0x220); FUN_00d4db60,
 * FUN_00d4df40 and FUN_00d501d0 call FUN_00d4ece0; the class is not traced */
struct Object00d4ece0 /* derived name */
{
    /* FUN_00d4ece0 (leaf_00d4ece0.cpp) */
    void FUN_00d4ece0();

    u8 unknown0[0x88];
    Owner00c69e10 *owner88; /* +0x88 */
    u8 unknown90[0x70];
    Source00d51e60 *source; /* +0x100 */
    u8 unknown108[0x98];
    int count1a0; /* +0x1a0 */
    int count1a4; /* +0x1a4 */
    u8 unknown1a8[0x50];
    Owner00c69e10 *owner; /* +0x1f8 */
    u8 unknown200[0x20];
    u8 unknown220[0x30]; /* +0x220 */
};

#endif

/* src/include/tlg_game_names01496780.h: a record of seven names (game
 * region; docs/TARGETS.md). derived names throughout. */
#ifndef TLG_GAME_NAMES01496780_H
#define TLG_GAME_NAMES01496780_H

#include "tlg_game_name.h"

/* a record of seven names, 0x1c bytes: a foot's base joint and its finger
 * joints (the four static ones at 0x5ada440, 0x5ada45c, 0x5ada478 and
 * 0x5ada494, func_012f51e0.cpp, destroyed by FUN_012f58a0); its destructor
 * FUN_01496780 (leaf_01496780.cpp) releases the names, the last first */
struct Names01496780 { /* derived name */
    ~Names01496780();

    Name name0;  /* +0x0 */
    Name name4;  /* +0x4 */
    Name name8;  /* +0x8 */
    Name namec;  /* +0xc */
    Name name10; /* +0x10 */
    Name name14; /* +0x14 */
    Name name18; /* +0x18 */
};

#endif

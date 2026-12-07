/* src/include/tlg_game_step00802be0.h: a counted step of the sequences
 * FUN_007ff7e0 walks (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_STEP00802BE0_H
#define TLG_GAME_STEP00802BE0_H

#include "tlg_game_name.h"
#include "tlg_game_node.h"

/* derived names: the counted steps of a sequence: two names, the one at
 * +0x28 a step's own way on (FUN_00802f10 sets it, 0x802fad), the one at
 * +0x24 the name the step before it leads to; the name at +0x34 its
 * sequence adds to its list at +0x3a8 and the one at +0xf0 it takes as its
 * own name when set (FUN_008028b0). Nothing else is traced. */
struct Step00802be0 : Object016b9108 /* derived name */
{
    Name name24; /* +0x24 */
    Name name28; /* +0x28 */
    u8 unknown2c[0x8];
    Name name34; /* +0x34 */
    u8 unknown38[0xb8];
    Name namef0; /* +0xf0 */
};

#endif

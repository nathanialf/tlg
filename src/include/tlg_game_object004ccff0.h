/* src/include/tlg_game_object004ccff0.h: the object whose virtual method
 * FUN_004ccff0 fills its slot at +0x108 from its source at +0x28, and the
 * source's flags that FUN_004fe060 tests before it does the same (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT004CCFF0_H
#define TLG_GAME_OBJECT004CCFF0_H

#include "tlg_types.h"

struct Source004ccff0 /* derived name */
{
    u8 unknown0[0x25];
    u8 flags25; /* +0x25 */
};

struct Target004ccff0 /* derived name */
{
    u8 unknown0[0x100];
    u8 flags100; /* +0x100 */
};

struct Object004ccff0 /* derived name */
{
    u8 unknown0[0x28];
    Source004ccff0 *unknown28; /* +0x28 */
    u8 unknown30[0xd8];
    Target004ccff0 *unknown108; /* +0x108 */
};

void FUN_004ccff0(Object004ccff0 *self); /* derived name */

#endif

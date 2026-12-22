/* src/include/tlg_game_color0134a530.h: the registered kind 9, a colour and
 * its scale (game region; docs/TARGETS.md). */
#ifndef TLG_GAME_COLOR0134A530_H
#define TLG_GAME_COLOR0134A530_H

#include "tlg_types.h"

/* derived names: 8 bytes copied as one, alignment 4 (FUN_0134a530: `mov
 * rax, [rsi]`): the type registration's "Color" of Object016aed28 (kind
 * 9): a colour word and a float, made (0xffffffff, 1) by default (0x83dd23)
 * and set (0xffc0c0c0, 1) field by field by the class's constructor (the
 * word a store of its own, the float in one vector with the three floats
 * after it, 0x83dd9a) */
struct Value0134a530 { /* derived name */

    Value0134a530() : color(0xffffffff), scale(1.0f) {}

    /* a colour's word and its scale (PostProcessSettings' constructor sets
     * each of its seven through a value of the class: 0xd0b39e, 0xd0b3ef) */
    Value0134a530(u32 color, float scale) : color(color), scale(scale) {}

    u32 color;   /* +0x0 */
    float scale; /* +0x4 */
};

#endif

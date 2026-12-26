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

    /* the word, or its bytes, blue to alpha: FUN_00a6d870 reads each of the four by itself
     * (0xa6dd3c, 0xa6dd3f, 0xa6dd42, 0xa6dd45) */
    union {
        u32 color;      /* +0x0 */
        u8 channels[4]; /* derived name */
    };

    float scale; /* +0x4 */
};

/* derived name: a colour's word and its scale as a file's array of colours
 * holds them, and as the array read from it keeps them: FUN_00c74fd0 puts the
 * elements straight into the member's block, with no conversion to the class
 * above on the way (0xc7773a to 0xc77749). The array makes its elements when
 * it is made to a size (the names' arm: 0xc771ef to 0xc77200), and no default
 * is written here (0xc7771b to 0xc77730) */
struct Value0134a530Data { /* derived name */

    Value0134a530Data() {}

    /* number by number, as a pair of floats is made and given
     * (tlg_game_float2.h): two reads of 4 bytes (0xc77730, 0xc77735) and two
     * stores (0xc77746, 0xc77749), where the class above is copied as one word
     * of 8 (FUN_0134a530) */
    Value0134a530Data(const Value0134a530Data &o) : color(o.color), scale(o.scale) {}

    Value0134a530Data &operator=(const Value0134a530Data &o)
    {
        color = o.color;
        scale = o.scale;
        return *this;
    }

    u32 color;   /* +0x0 */
    float scale; /* +0x4 */
};

#endif

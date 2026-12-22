/* src/include/tlg_game_blend0147b1d0.h: a rotation's blend toward a target
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_BLEND0147B1D0_H
#define TLG_GAME_BLEND0147B1D0_H

#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: the blend a fade's step reads at +0xf0 of its owner
 * (FUN_01247070) and at other offsets (FUN_01239790, FUN_01243810,
 * FUN_01245b60; their copies from 0xfa5620 to 0xfb5e30 the same): a target
 * rotation at +0x60 (read unaligned by the slerp, which reads every operand
 * so), an offset at +0x70 and the fraction at +0x80; the rest not traced */
struct Blend0147b1d0 { /* derived name */
    u8 unknown0[0x60];
    Float4A target; /* +0x60 */
    Float4A offset; /* +0x70 */
    float t;        /* +0x80 */
};

#endif

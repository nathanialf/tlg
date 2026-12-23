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
 * so), an offset at +0x70 and the fraction at +0x80. FUN_00fa5620 reads the
 * rest of it: a place in a joint's frame at +0x0 (x, y and z: 0xfa57f9), used
 * while the int at +0x18 is set (0xfa56e4), and a point at +0x20 */
struct Blend0147b1d0 { /* derived name */
    Float4A place;     /* +0x0 */
    int count;         /* +0x10: tested by every step (tlg_game_step00fb5c50.h) */
    u8 unknown14[0x4];
    int isPlaced; /* +0x18 */
    u8 unknown1c[0x4];
    Float4A point; /* +0x20 */
    u8 unknown30[0x30];
    Float4A target; /* +0x60 */
    Float4A offset; /* +0x70 */
    float t;        /* +0x80 */
    u8 unknown84[0xc];
};

#endif

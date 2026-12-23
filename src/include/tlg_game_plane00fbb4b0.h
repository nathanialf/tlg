/* src/include/tlg_game_plane00fbb4b0.h: the 32-byte element of the arrays
 * FUN_00fbb4b0 copies and FUN_00fbb590 appends to (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_PLANE00FBB4B0_H
#define TLG_GAME_PLANE00FBB4B0_H

#include "tlg_math.h"

/* derived name: the element of the arrays FUN_00fbb4b0 copies and
 * FUN_00fbb590 appends to, 32 bytes: four floats (a unit vector and a
 * product in its w, built by the caller at 0xfa3dd3), copied lane by lane,
 * an int at +0x10 out of the model's table at +0x2d0 (0xfaa660, 0xfa676e) and a
 * float at +0x14 (0xfa3de3, 0xfaa64d), the two copied as one 64-bit word
 * (0xfbb64e); FUN_00faa6c0 and FUN_00faa8f0 append arrays of them */
struct Plane00fbb4b0 { /* derived name */
    Float4A plane;
    int unknown10;   /* +0x10 */
    float unknown14; /* +0x14 */
};

#endif

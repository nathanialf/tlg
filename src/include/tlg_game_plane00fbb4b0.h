/* src/include/tlg_game_plane00fbb4b0.h: the 32-byte element of the arrays
 * FUN_00fbb4b0 copies and FUN_00fbb590 appends to (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_PLANE00FBB4B0_H
#define TLG_GAME_PLANE00FBB4B0_H

#include "tlg_math.h"

/* derived name: the element of the arrays FUN_00fbb4b0 copies and
 * FUN_00fbb590 appends to, 32 bytes: four floats (a unit vector and a
 * product in its w, built by the caller at 0xfa3dd3), copied lane by lane,
 * and a word at +0x10 (callers 0xfa3508 to 0xfaa669, func_00fba4b0.cpp's;
 * FUN_00faa6c0 and FUN_00faa8f0 append arrays of them) */
struct Plane00fbb4b0 { /* derived name */
    Float4A plane;
    void *unknown10; /* +0x10 */
};

#endif

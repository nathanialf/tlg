/* src/include/tlg_game_track013e84b0.h: the track whose slot 1 is
 * FUN_013e84b0 (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_TRACK013E84B0_H
#define TLG_GAME_TRACK013E84B0_H

#include "tlg_game_fade013d2490.h"
#include "tlg_math.h"
#include "tlg_types.h"

/* derived names: the fields slot 1 of the track classes (the vtables at
 * 0x16d4xxx to 0x16d7xxx, tlg_game_fade013e7030.h) writes: the joint's
 * position and rotation taken from the model's skeleton and the rotation's
 * x and y axes */
struct Track013e84b0 { /* derived name */
    void *vptr;
    FadeModel013d4610 *model; /* +0x8 */
    u8 unknown10[0x8];
    int joint;           /* +0x18 */
    Float4A position;    /* +0x20 */
    Quaternion rotation; /* +0x30 */
    Float4 axisX;        /* +0x40 */
    Float4 axisY;        /* +0x50 */
};

/* derived name: slot 1: the joint's pose read and its axes kept
 * (leaf_013e84b0.cpp) */
void FUN_013e84b0(Track013e84b0 *self);

#endif

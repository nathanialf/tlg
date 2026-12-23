/* src/include/tlg_game_fademodel00f9ab50.h: the model of the fading states
 * FUN_00f9ab50 makes (Object016d3ef8's classes), as FUN_00fb8a60 and
 * FUN_00fb9310 read it (game region; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_GAME_FADEMODEL00F9AB50_H
#define TLG_GAME_FADEMODEL00F9AB50_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_record013dfcb0.h"
#include "tlg_game_step00fb5c50.h"

/* derived names: what the solver is told for one side, 0x6c bytes: two
 * values, each with a weight and a kind (0xfb8ce3 to 0xfb8d07) */
struct SolverSide00fb8a60 { /* derived name */
    float value0;           /* +0x0 */
    float value4;           /* +0x4 */
    float weight8;          /* +0x8 */
    float weightc;          /* +0xc */
    u8 unknown10[0x54];
    int kind64; /* +0x64 */
    int kind68; /* +0x68 */
};

/* derived names: the model's solver: the records still to be worked on
 * (FUN_00fb0cf0 and FUN_00fb5780 append to the array at +0x15b8,
 * FUN_00fb9310 to this one) and the two sides */
struct Solver00f9ab50 { /* derived name */
    u8 unknown0[0x15e8];
    Array05943280<Record013dfcb0 *> records; /* +0x15e8 */
    u8 unknown1600[0x8];
    float unknown1608; /* +0x1608: a length of the limb FUN_00fa5620 solves (0xfa5c3b) */
    u8 unknown160c[0x2cc];
    SolverSide00fb8a60 side18d8; /* +0x18d8 */
    SolverSide00fb8a60 side1944; /* +0x1944 */
};

/* derived names: the model itself: its solver and the context its steps
 * run with (at +0x2f0, as StepOwner00fb5c50's) */
struct FadeModel00f9ab50 : FadeModelBase013d4610 { /* derived name */
    u8 unknown1c0[0xe0];
    Solver00f9ab50 *solver; /* +0x2a0 */
    u8 unknown2a8[0x28];
    /* +0x2d0: an int per kind of plane (FUN_00fa6c50 at 0xfaa660 by index,
     * FUN_00fa5620 the fourth) */
    const int *unknown2d0;
    u8 unknown2d8[0x18];
    StepContext00fb5c50 context; /* +0x2f0 */
};

#endif

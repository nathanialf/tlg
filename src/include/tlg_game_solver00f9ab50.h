/* src/include/tlg_game_solver00f9ab50.h: the solver of Object016bfea0
 * (tlg_game_object016bfea0.h), as FUN_00fb8a60 and FUN_00fb9310 read it
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_SOLVER00F9AB50_H
#define TLG_GAME_SOLVER00F9AB50_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_record013dfcb0.h"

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
    u8 unknown0[0x15b8];
    /* +0x15b8: the records "AddFixFootQueue" names, at most 33 (FUN_00fb5780) */
    Array05943280<Record013dfcb0 *> fixFootRecords;
    u8 unknown15d0[0x18];
    Array05943280<Record013dfcb0 *> records; /* +0x15e8 */
    u8 unknown1600[0x8];
    float unknown1608; /* +0x1608: a length of the limb FUN_00fa5620 solves (0xfa5c3b) */
    u8 unknown160c[0x2cc];
    SolverSide00fb8a60 side18d8; /* +0x18d8 */
    SolverSide00fb8a60 side1944; /* +0x1944 */
};

#endif

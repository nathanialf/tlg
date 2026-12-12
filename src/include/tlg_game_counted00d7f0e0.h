/* src/include/tlg_game_counted00d7f0e0.h: the kind of wind a wind emitter
 * holds references to (game region; docs/TARGETS.md). Its type registers as
 * "WindType" (FUN_00d781a0 at 0xd79d76: 0xa0 bytes, the field names and
 * offsets below are the registration's); the class keeps the name of the
 * append's row (leaf_00d7f0e0.cpp). */
#ifndef TLG_GAME_COUNTED00D7F0E0_H
#define TLG_GAME_COUNTED00D7F0E0_H

#include "tlg_game_array.h"
#include "tlg_game_node.h"
#include "tlg_game_object016b9108.h"
#include "tlg_lua_bindings.h"
#include "tlg_math.h"

/* derived name: one wave of the wind, its scale, then its cycle scale and
 * its scroll speed (two floats each): the registration names the three
 * fields with the wave's prefix ("wave1scale", "wave1cyclescale",
 * "wave1scrollSpeed" at +0x40, +0x44, +0x4c) and the wind emitter's
 * constructor sets the five floats in one 16-byte and one 4-byte store
 * after a single read of the object (0xd7e002 to 0xd7e00a) */
struct WindWave { /* derived name */
    float scale;
    float cycleScale[2];  /* +0x4 */
    float scrollSpeed[2]; /* +0xc */
};

/* derived name: the class of the wind types (registered "WindType"); the
 * root class's (the registration's parent) */
struct Counted00d7f0e0 : Object016b9108 { /* derived name */
    float intervalMin;                    /* +0x24 */
    float intervalMax;                    /* +0x28 */
    float intensity;                      /* +0x2c */
    float turbulence;                     /* +0x30 */
    float falloffF;                       /* +0x34 */
    float falloffB;                       /* +0x38 */
    float interpolation;                  /* +0x3c */
    WindWave wave1;                       /* +0x40 */
    WindWave wave2;                       /* +0x54 */
    u8 unknown68[0x8];
    Float4A moveVector; /* +0x70 */
    u8 unknown80[0x4];
    Color00c8abb0 wireColor; /* +0x84 */
    u8 unknown8c[0x4];
    float graphSize[2];      /* +0x90 */
    float graphPartition[2]; /* +0x98 */
};

/* the type the wind types are made of (`mov rsi, [0x598a050]` before
 * FUN_00cbc5a0 at 0xd7de0a) */
extern Type00503fb0 *D_598a050;

#endif

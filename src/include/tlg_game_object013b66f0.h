/* src/include/tlg_game_object013b66f0.h: the 0x6e0-byte record FUN_00d317f0
 * keeps 64 of from its +0x320 (game region; docs/TARGETS.md). Every name
 * here is derived. */
#ifndef TLG_GAME_OBJECT013B66F0_H
#define TLG_GAME_OBJECT013B66F0_H

#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_node.h"

/* derived name: a 0x20-byte element of the array at +0x178 and of an
 * Element013b66f0's second array: an array whose block its destructor gives
 * back (0x13b6ea0, stride 0x20) and 8 bytes not traced */
struct List013b66f0 {          /* derived name */
    Array01343a80<u32> array0; /* +0x0 */
    u8 unknown18[0x20 - 0x18];
};

/* derived name: a 0x38-byte element of the array at +0x160: an array and
 * an array of lists, torn down last first (0x13b6f50, stride 0x38), and 8
 * bytes not traced */
struct Element013b66f0 {                 /* derived name */
    Array01343a80<u32> array0;           /* +0x0 */
    Array01343a80<List013b66f0> lists18; /* +0x18 */
    u8 unknown30[0x38 - 0x30];
};

/* derived names: what the constructor (FUN_013b66f0, out of line, called
 * for each of the 64) sets: the counted reference at +0x140 cleared, two
 * arrays with their locks at +0x160 and +0x178, fourteen more from +0x198,
 * 0x18 bytes apart (their element types not traced), and the 16 bytes at
 * +0x328 cleared; the rest is left as it is. The destructor (FUN_013b6ae0,
 * out of line, called for each of the 64 by FUN_00d322e0) tears the arrays
 * and the reference down, last first. */
struct Object013b66f0 {
    u8 unknown0[0x140];
    Ref00503fb0<Object016b9108> held140; /* +0x140 */
    u8 unknown148[0x160 - 0x148];
    Array01343a80<Element013b66f0> elements160; /* +0x160 */
    Array01343a80<List013b66f0> lists178;       /* +0x178 */
    u8 unknown190[0x198 - 0x190];
    Array01343a80<u32> arrays[14]; /* +0x198 */
    u8 unknown2e8[0x328 - 0x2e8];
    u64 unknown328; /* +0x328 */
    u64 unknown330; /* +0x330 */
    u8 unknown338[0x6e0 - 0x338];

    Object013b66f0();
    ~Object013b66f0();
};

#endif

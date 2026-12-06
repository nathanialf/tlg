/* src/include/tlg_game_object00c0ab80.h: the owner whose handlers
 * FUN_00c0ab80 and FUN_00c0a9d0 are (their addresses taken by FUN_00be6da0,
 * the constructor storing the vtable 0x16c8000), and the target at +0xf0
 * whose count they fit an array of their argument to (game region;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_OBJECT00C0AB80_H
#define TLG_GAME_OBJECT00C0AB80_H

#include "tlg_types.h"
#include "tlg_game_array.h"

struct Target00c0ab80 { /* derived name */
    unsigned count;     /* +0x0 */
};

struct Object00c0ab80 { /* derived name */
    u8 unknown0[0xf0];
    Target00c0ab80 *unknownf0; /* +0xf0 */
};

/* an array that is not empty made the target's count long: zeros appended
 * one by one, or the elements past it dropped (leaf_00c0ab80.cpp) */
void FUN_00c0a830(Target00c0ab80 *target, Array05943280<u32> *values); /* derived name */

#endif

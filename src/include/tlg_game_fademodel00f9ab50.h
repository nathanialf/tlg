/* src/include/tlg_game_fademodel00f9ab50.h: the model of the fading states
 * FUN_00f9ab50 makes (Object016d3ef8's classes), as FUN_00fb9310 reads it
 * (game region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_FADEMODEL00F9AB50_H
#define TLG_GAME_FADEMODEL00F9AB50_H

#include "tlg_types.h"
#include "tlg_game_array.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_record013dfcb0.h"

/* derived names: the model's solver: the records still to be worked on
 * (FUN_00fb0cf0 and FUN_00fb5780 append to the array at +0x15b8,
 * FUN_00fb9310 to this one). The rest is not traced. */
struct Solver00f9ab50 { /* derived name */
    u8 unknown0[0x15e8];
    Array05943280<Record013dfcb0 *> records; /* +0x15e8 */
};

/* derived names: the model itself: its solver (0xfb94ae). The rest is not
 * traced. */
struct FadeModel00f9ab50 : FadeModelBase013d4610 { /* derived name */
    u8 unknown1c0[0xe0];
    Solver00f9ab50 *solver; /* +0x2a0 */
};

#endif

/* src/include/tlg_game_fademodel01052d30.h: the model of Object01052d30's
 * object, as the fading states see it (game region; docs/TARGETS.md). Every
 * name here is derived. */
#ifndef TLG_GAME_FADEMODEL01052D30_H
#define TLG_GAME_FADEMODEL01052D30_H

#include "tlg_types.h"
#include "tlg_game_fade013d2490.h"

/* derived names: the object at +0x248 of the model (0x104d0e6: the pointer
 * its +0x1b8 holds); the rest is not traced */
struct FadeOwned01052d30 { /* derived name */
    u8 unknown0[0x1604];
    float unknown1604; /* +0x1604: a weight (stored as a float at 0x1058dbd) */
};

/* derived names: the object at +0x220 of the model: with nothing at its
 * +0x28 the model's step is not taken (FUN_010532f0, 0x10534cf to 0x10534e5);
 * the rest is not traced */
struct FadeHeld01052d30 { /* derived name */
    u8 unknown0[0x28];
    void *unknown28; /* +0x28 */
};

/* derived names: the model Object01052d30 is made with (0x104c764: the
 * object of tlg_game_object016c0f78.h itself, which holds it at +0x2a0) */
struct FadeModel01052d30 : FadeModelBase013d4610 { /* derived name */
    u8 unknown1c0[0x60];
    FadeHeld01052d30 *unknown220; /* +0x220 */
    u8 unknown228[0x20];
    FadeOwned01052d30 *owned; /* +0x248 */
    u8 unknown250[0x28];
    const int *bones; /* +0x278: the skeleton's index of each bone by its part (0x1052b3f) */
};

#endif

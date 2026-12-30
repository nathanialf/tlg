/* src/include/tlg_game_fademodel01052d30.h: the model of Object01052d30's
 * object, as the fading states see it (game region; docs/TARGETS.md). Every
 * name here is derived. */
#ifndef TLG_GAME_FADEMODEL01052D30_H
#define TLG_GAME_FADEMODEL01052D30_H

#include "tlg_types.h"
#include "tlg_math.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_joint013eb0a0.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_owner00f707b0.h"

/* derived names: the object at +0x248 of the model (0x104d0e6: the pointer
 * its +0x1b8 holds), an owner of parts: Object016c0ed8 takes it from its
 * owner's reference (0x1035e7f); the rest is not traced */
struct FadeOwned01052d30 : Owner00f707b0 { /* derived name */
    u8 unknown190[0x8];
    int unknown198; /* +0x198: a bone (0x1039ca7) */
    u8 unknown19c[0x38];
    int unknown1d4; /* +0x1d4: compared with 1 (0x1039c01) */
    u8 unknown1d8[0x738];
    /* +0x910, +0x948, +0x1604: the names are the variable table's (func_005b2010.cpp:
     * "common.homingHand.influenceRt", "common.homingHand.influenceLf",
     * "common.homingHandSubRatio") */
    float influenceRt;
    u8 unknown914[0x34];
    float influenceLf; /* +0x948 */
    u8 unknown94c[0x594];
    float unknownee0; /* +0xee0: handed to the first of Object01052d30's members (0x1055307) */
    u8 unknownee4[0x34];
    float unknownf18; /* +0xf18: handed to the second (0x105530d) */
    u8 unknownf1c[0x6e8];
    float homingHandSubRatio; /* +0x1604: what the two influences leave (0x1058dbd) */
    u8 unknown1608[0x698];
    Float4 unknown1ca0;  /* +0x1ca0: summed with the next and taken off the frame (0x10544db) */
    Float4A unknown1cb0; /* +0x1cb0: stored aligned (FUN_01035ba0 at 0x1039378) */
    u8 unknown1cc0[0x14c];
    /* derived names: whether each of Object01052d30's members has its place, and its bone's
     * position where it has (FUN_010532f0, 0x105be18 to 0x105be75) */
    int firstPlaced;     /* +0x1e0c */
    Float4A firstPlace;  /* +0x1e10 */
    int secondPlaced;    /* +0x1e20 */
    Float4A secondPlace; /* +0x1e30 */
};

/* derived names: what the object below holds at +0x28: how hard a member is
 * pulled to its place, its position and its rotation (0x105828c, 0x1058298) */
struct FadePull01052d30 { /* derived name */
    u8 unknown0[0x9c];
    int enableLimit; /* +0x9c: handed to a hand's target (0x1058c04) */
    u8 unknowna0[0x8];
    float position;     /* +0xa8 */
    float heldPosition; /* +0xac: the same two while the member holds (0x1056b26, 0x1056b2c) */
    float rotation;     /* +0xb0 */
    float heldRotation; /* +0xb4 */
};

/* derived names: the object at +0x220 of the model: with nothing at its
 * +0x28 the model's step is not taken (FUN_010532f0, 0x10534cf to 0x10534e5);
 * the rest is not traced */
struct FadeHeld01052d30 { /* derived name */
    u8 unknown0[0x28];
    const FadePull01052d30 *unknown28; /* +0x28 */
};

/* derived names: the model Object01052d30 is made with (0x104c764: the
 * object of tlg_game_object016c0f78.h itself, which holds it at +0x2a0) */
struct FadeModel01052d30 : FadeModelBase013d4610 { /* derived name */
    u8 unknown194[0x1c0 - 0x194]; /* +0x194: in the tail padding of Object013cd320 */
    u8 unknown1c0[0x60];
    FadeHeld01052d30 *unknown220; /* +0x220 */
    u8 unknown228[0x8];
    /* +0x230: what a member that found nothing follows (0x1057682), and the node whose
     * component of the character's type is asked for (0x10598e3) */
    Object016b85e0 *unknown230;
    u8 unknown238[0x10];
    FadeOwned01052d30 *owned; /* +0x248 */
    u8 unknown250[0x28];
    const int *bones; /* +0x278: the skeleton's index of each bone by its part (0x1052b3f) */
    u8 unknown280[0x28];
    int targetsPlaced[2]; /* +0x2a8: set when the member's hand has its target (0x1058d93) */
};

#endif

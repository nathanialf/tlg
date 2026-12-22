/* src/include/tlg_game_names0134f760.h: what the player's Ai2 state says of
 * its interests: five names and the values between and after them (game
 * region; docs/TARGETS.md) */
#ifndef TLG_GAME_NAMES0134F760_H
#define TLG_GAME_NAMES0134F760_H

#include "tlg_types.h"
#include "tlg_game_name.h"

/* derived names: a set of five names held at +0x5a8 of the object
 * FUN_003fc620 takes apart and at +0x50 and +0x160 of FUN_00427cc0's, whose
 * destructors call its destructor (FUN_0134f760, leaf_0134f760.cpp);
 * FUN_00427fb0 and FUN_004282a0 copy the one at +0x50 to +0x160 with set()
 * (FUN_00429690, leaf_00429690.cpp: the implicit assignment, the names one
 * by one, the bytes between them in two copies). Its fields are registered
 * twice at the same offsets (one left out by each): at +0x5a8 of "PlayerAi2Ext" and at +0x160 of
 * "PlayerAi2SensorExt" (FUN_00423720; a field's kind there, 0 an int, 1 an
 * unsigned, 4 a float, 10 a name, is its type here). */
struct Names0134f760 { /* derived name */
    ~Names0134f760();
    void set(const Names0134f760 &other); /* derived name */

    Name attachingInterestName;        /* +0x0 */
    Name previousAttachedInterestName; /* +0x4 */
    Name approachInterestName;         /* +0x8 */
    Name possibleApproachInterestName; /* +0xc */
    float approachTimeCount;           /* +0x10 */
    int isApproachDummy;               /* +0x14 */
    int isPossibleApproach;            /* +0x18 */
    int isPossibleApproachDummy;       /* +0x1c */
    int isContinousApproach;           /* +0x20 */
    int triggerAttached;               /* +0x24 */
    int triggerAutoDettached;          /* +0x28 */
    int condorPlayToyAttached;         /* +0x2c */
    int condorPlayToyAutoDettached;    /* +0x30 */
    int featherAttached;               /* +0x34 */
    Name attachingFeatherName;         /* +0x38 */
    int colorSprayAttached;            /* +0x3c */
    int colorEraserAttached;           /* +0x40 */
    int tricoAccessoryAttached;        /* +0x44 */
    int fakeTriggerAttached;           /* +0x48 */
    int fakeTriggerAutoDettached;      /* +0x4c */
    int handyMirrorAttached;           /* +0x50 */
    int handyMirrorAutoDettached;      /* +0x54 */
    int findBySoldier;                 /* +0x58 */
    int findSoldier;                   /* +0x5c */
    int pullOutSpearApproachInrange;   /* +0x60 */
    int isTired;                       /* +0x64 */
    int isCursed;                      /* +0x68 */
    int grabInputFlag;                 /* +0x6c */
    int isSpeaking;                    /* +0x70 */
    unsigned emotionType;              /* +0x74 */
};

static_assert(__builtin_offsetof(Names0134f760, attachingFeatherName) == 0x38 &&
                  __builtin_offsetof(Names0134f760, findBySoldier) == 0x58 &&
                  sizeof(Names0134f760) == 0x78,
              "the registered offsets");

#endif

/* src/include/tlg_game_foot013e8d20.h: a foot of a fading model, whose
 * velocity and contact FUN_013e8d20 and its twin FUN_0147f100 update (game
 * region; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_GAME_FOOT013E8D20_H
#define TLG_GAME_FOOT013E8D20_H

#include "tlg_game_fade013d2490.h"
#include "tlg_game_name.h"
#include "tlg_game_object016cb1a0.h"
#include "tlg_game_object016cb260.h"
#include "tlg_math.h"

/* derived names: the models whose feet the two functions update, each
 * unit's own: the work at +0x210 is the registered class whose
 * "FootContact_velo" the function writes, "PlayerPaVariableExt" (+0x1e88,
 * 0x13e8dbd) and "SoldierPaVariableExt" (+0x18f8, 0x147f19d) */
struct FadeModel013e8d20 : FadeModelBase013d4610 { /* derived name */
    u8 unknown194[0x1c0 - 0x194]; /* +0x194: in the tail padding of Object013cd320 */
    u8 unknown1c0[0x50];
    Object016abb00 *work; /* +0x210 */
};

struct FadeModel0147f100 : FadeModelBase013d4610 { /* derived name */
    u8 unknown194[0x1c0 - 0x194]; /* +0x194: in the tail padding of Object013cd320 */
    u8 unknown1c0[0x50];
    Object016abc58 *work; /* +0x210 */
};

/* derived names: a foot, 0x30 bytes (the callers pass +0x4d0 and +0x500 of
 * the model): the model, the slot of its velocity, the joint, its name and
 * the position of the last update */
template <class Model> struct Foot013e8d20 { /* derived name */
    Model *model;                            /* +0x0 */
    s8 slot;                                 /* +0x8: `movsx rsi, byte [rbx+8]` */
    int joint;                               /* +0xc */
    Name name;                               /* +0x10 */
    Float4A previous;                        /* +0x20 */
};

void FUN_00fe1b70(const Name &first, const Name &second, const Name &third); /* derived name */

#endif

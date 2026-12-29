/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aa8e0.h"
#include "tlg_game_object01388080.h"
#include "tlg_game_object016b85e0.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_object016d25b0.h"

extern Type00503fb0 *D_598a010; /* derived name: WindSendExt's type */

/* derived name: with "bUseShockBall" and the flag at +0x390 the node gets a
 * wind object when it has none, a sphere of 0.4 that acts on fur; without
 * either the one it has is taken out. Both under the world's write lock. */
// NONMATCHING: 6/302 instructions in place, 1215 of 1314 bytes; the first unequal instruction of the base is at 0x4f4da8.
void Object016aa8e0::FUN_004f4da0()
{
    Object016b85e0 *owner = node;
    if (bUseShockBall) {
        Ref00503fb0<Object016d25b0> wind(
            static_cast<Object016d25b0 *>(owner->component(D_598a010)));
        if (unknown390) {
            if (!wind.get()) {
                wind.set(
                    static_cast<Object016d25b0 *>(FUN_00cbc5a0(D_5945a38, D_598a010, Name(), 0)));
                Object016d25b0 *made = wind.get();
                made->Flags = Object016d25b0::RadialSB | Object016d25b0::DirectiveSB |
                              Object016d25b0::TypeFur;
                made->Pos.set(0.0f, 0.0f, 0.0f, 1.0f);
                made->Vel.set(0.0f, 0.0f, 0.0f, 0.0f);
                made->unknown70 = 0.4f;
                made->Radius2 = 0.0f;
                made->Force = 1.0f;
                made->Turbulence = 0.0f;
                made->Blood = 0.0f;
                made->Dirty = 0.0f;
                made->Water = 0.0f;
                made->BloodTime = 1.0f;
                made->DirtyTime = 1.0f;
                Object016b9108 *added = wind.get();
                D_5938c40->world->lockWrite();
                owner->addChild(added);
                D_5938c40->world->unlockWrite();
            }
        } else if (wind.get()) {
            Object016b9108 *removed = wind.get();
            D_5938c40->world->lockWrite();
            owner->removeChild(removed);
            D_5938c40->world->unlockWrite();
        }
    } else {
        Object01343880 *wind = owner->component(D_598a010);
        if (wind) {
            D_5938c40->world->lockWrite();
            owner->removeChild(wind);
            D_5938c40->world->unlockWrite();
        }
    }
}

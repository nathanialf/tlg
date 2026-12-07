/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cf9f8.h"

/* derived names: slot 8 of the vtable at 0x16cf9f8 (its pointer at 0x16cfa48),
 * the override of the one slot of the base at +0x48 (its thunk 0x1398040 holds
 * this body inlined): while the object is active, one step of its bodies by
 * the kind at +0x94 (0 to 3; any other value does nothing: FUN_00b420f0,
 * FUN_00b42220, FUN_00b42350 or FUN_00b42480), a tail call with the time and the time
 * in frames at 30 per second. */
void Object016cf9f8::simulate(float dt)
{
    if (!active)
        return;
    float frames = dt * 30.0f;
    switch (kind) {
    case 0:
        step<0>(dt, frames);
        break;
    case 1:
        step<1>(dt, frames);
        break;
    case 2:
        step<2>(dt, frames);
        break;
    case 3:
        step<3>(dt, frames);
        break;
    }
}

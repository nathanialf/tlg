/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00eb2af0.h"

// NONMATCHING: equal in the module; target check: the vptr store (`lea rax, [rip+0x80bde5]` at
// 0xeb2b1c: 0x16be908, the vtable at 0x16be8f8 + 0x10) names _ZTV14Object00eb2af0, and
// config/vtables.derived.base.txt holds that vtable as _ZTV14Object016be8f8 (stored by FUN_00eb2af0):
// the line renamed to _ZTV14Object00eb2af0 0x16be8f8 Object00eb2af0 (or the class to Object016be8f8)
// places it.
Object00eb2af0::~Object00eb2af0()
{
    Record00eb2af0 *record = record28;
    record->lock.lock();
    if (bodyIds[0].value != 0x7fffffff) {
        hknpWorld *world = record->world;
        world->bodyManager.bodies[bodyIds[0].value].userData = 0;
        world->FUN_0004e980(&bodyIds[0], 1, 0);
    }
    record->lock.unlock();
}

/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016be878.h"

/* derived names: the complete destructor: with a constraint (its id not
 * 0x7fffffff, the invalid id), under the record's lock, disables it in its
 * world and removes it (hknpWorld::FUN_0004fcf0 and FUN_0004d4b0 with the one
 * id), then runs its base's destructor (the base's vtable stored) */
// NONMATCHING: the complete destructor only (the deleting one is equal), 397 bytes for 387 (mini,
// round 2158C). The base loads the world's index (+0x30) before the test of the constraint's id
// (0xeb1a4d); here the load is sunk below the test (InstCombine), and the registers follow.
Object016be878::~Object016be878()
{
    if (constraintId.value != 0x7fffffff) {
        Record00eb2af0 *record = record28;
        hknpWorld &world = record->world[unknown30];
        ScopedLock00eb1bd0 guard(record->lock);
        disable(world);
        world.FUN_0004d4b0(&constraintId, 1);
    }
}

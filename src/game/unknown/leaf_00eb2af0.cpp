/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00eb2af0.h"

// NONMATCHING: the complete destructor only (the deleting one is equal): the base's
// destructor is a tail call single-unit and its vptr store after the unlock is the open
// residual of leaf_00eab2a0.cpp (its empty destructor stores nothing).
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

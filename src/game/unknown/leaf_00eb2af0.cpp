/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00eb2af0.h"

// NONMATCHING: the complete destructor only (the deleting one is equal): the lock's
// pushfq/popfq pair after the lock cmpxchg (D88), 361 bytes against 381; the base's vptr
// store after the unlock is in place in the module (the member ListSlot,
// tlg_game_listslot.h).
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

/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00eb2af0.h"

// NONMATCHING: the complete destructor only (the deleting one is equal). Alone (mini with
// leaf_0139e0d0.cpp) 91/96, 379 bytes against 381: the base's own destructor
// (Object00cef230's, 0xcef230, the vptr store at 0xeb2c45) is called after the unlock
// instead of inlined; with leaf_00cef230.cpp in the mini it is inlined and the registers
// differ from the entry (373 bytes: `this` kept in r14 where the base spills it to
// [rbp - 0x88], 0xeb2b08, and holds the lock's 1 in r12d). Round 1822D.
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

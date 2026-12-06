/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_object016ba190.h"

/* derived name: every object of the class, each holding its place at
 * +0x3c (leaf_00d23ef0.cpp walks it under its lock) */
extern Array01343a80<Object016ba190 *> D_5948488;

/* derived names: the complete destructor 0xd237d0 (slot 0 of the vtable at
 * 0x16ba190) and the deleting one FUN_00d23ed0 (slot 1), which calls it and
 * gives the block to operator delete. The body takes the object out of the
 * class's list under the list's lock, the last object moved into its place
 * and told its new index; the members' destructors then release the
 * references, last member first, and Object016b9108's runs. */
// NONMATCHING: 0xd237d0: the held reference at +0x98 asked its slot 15 first
// (0xd237fd) is not written; Object016b9108's destructor is a call here and
// in line in the base (0xd23e2a)
Object016ba190::~Object016ba190()
{
    if (listIndex != ~0u) {
        D_5948488.lock.lock();
        if (D_5948488.removeSwap(listIndex))
            D_5948488[listIndex]->listIndex = listIndex;
        D_5948488.lock.unlock();
    }
}

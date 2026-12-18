/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_objectlist.h"
#include "tlg_game_rigidbodyext.h"

/* derived name: a component put in a list of the queue at +0xb0 of the
 * object at 0x5938c40 with a reference of the list's own, raised before
 * the list's lock (0x13b0dd2), as FUN_013b0c60 puts a node in its queue.
 * Called once (0xce271d: FUN_00ce2500, leaf_00ce2500.cpp, for the lists at
 * +0x30, +0xa0 and +0xd8); the list at +0x68 is of another class and has
 * the raise and the add in line there (0xce2563 to 0xce2661). */
// NONMATCHING: 84/92, 332 bytes against 334 (round 2060S, mini with leaf_00ce2500.cpp): every
// instruction's form is the base's (the raise, the barrier, the link, the head as the link less 0x38);
// left: register assignment, the lock's address in r13 with the list in r15 in the base (0x13b0df9),
// here r14, and the object's spill placed after it. The same class as FUN_013b0c60 and FUN_00d62c90.
void FUN_013b0db0(ObjectList00ce2900<PhysicsExt> *list, PhysicsExt *component) /* derived name */
{
    addReference(component);
    list->add(component);
}

/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_collector00ce2470.h"

/* derived name: the shape taken into the queue at its front; the queue keeps
 * a reference of its own (the count raised without a null test,
 * 0x13b0c82) */
// NONMATCHING: 84/92 (round 2012S, 3 compiles; a mini with leaf_00ce2470.cpp and leaf_00cf8120.cpp keeps
// both rows equal and the call out of line): every instruction's form is the base's; left: register
// assignment only, the lock's address in r13 and the thread's event queue in r14 in the base (0x13b0ca9,
// 0x13b0cf4), here the other way round: the class of FUN_013b0db0, FUN_00c63060 and FUN_00d62e30
void FUN_013b0c60(ObjectList00ce2900<PhysicsShape> *queue, PhysicsShape *shape)
{
    addReference(shape);
    queue->add(shape);
}

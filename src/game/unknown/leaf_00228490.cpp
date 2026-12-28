/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_links002e1b30.h"
#include "tlg_game_node.h"
#include "tlg_game_objectlist.h"
#include "tlg_game_simpleai2ext.h"

/* derived name: a component put in the world's list of its class, the list taking a reference of its
 * own (raised at 0x2284bc, ahead of the lock at +0x44, 0x2284ce) */
// NONMATCHING: 356 of 354 bytes, 85 of 95 instructions; registers alone: the lock's address is in r15,
// the 1 it takes in r12 and the event queue in r14; ours has r12, r14 and r15
void FUN_00228490(World057c9390 *world, SimpleAi2Ext *object)
{
    addReference(object);
    world->components.add(object);
}

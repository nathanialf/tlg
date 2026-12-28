/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_node.h"
#include "tlg_game_object016aed28.h"
#include "tlg_game_objectlist.h"

/* derived name: a volume put in the holder's list, the list taking a reference of its own (raised at
 * 0x84562c, ahead of the lock at +0xcc, 0x84563e), as FUN_00228490 does for the world's components */
// NONMATCHING: 386 of 384 bytes, 85 of 95 instructions; registers alone: the lock's address is in r15,
// the 1 it takes in r12 and the event queue in r14; ours has r12, r14 and r15
void FUN_00845600(Volumes00845600 *holder, Object016aed28 *object)
{
    addReference(object);
    holder->volumes.add(object);
}

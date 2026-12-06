/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ae088.h"

/* _ZN14Object016ae088D1Ev, the complete destructor (tlg_game_object016ae088.h):
 * FUN_007ec5a0 gives the pool up and empties the list, then the members'
 * destructors run, last first, and the base's. FUN_007ec6e0, slot 1, is
 * the deleting one. */
// NONMATCHING: written to the depth the deleting destructor needs (4267 bytes in the base): every
// member with a teardown declared in order; the locked table's entry name copied and dropped
// before the pool's lock (0x7ebec8 to 0x7ebf08) is not written; not compared
Object016ae088::~Object016ae088()
{
    FUN_007ec5a0(this);
}

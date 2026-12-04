/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b8fd0.h"

/* FUN_00c82450, called by FUN_00d322e0 before it deletes the registry: the
 * lists' blocks given back with operator delete (`call 0x14b0248`) and
 * cleared, the mutex destroyed, the registry's global cleared; the members'
 * destructors then give the objects' block back, destroy the mutex again
 * (a no-op once its flag is clear) and release the two references.
 * derived name */
Registry0593a938::~Registry0593a938()
{
    delete lists[0];
    lists[0] = 0;
    delete lists[1];
    lists[1] = 0;
    mutex.destroy();
    D_593a938 = 0;
}

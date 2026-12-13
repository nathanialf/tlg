/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b3e78.h"

/* derived name: the complete destructor: the references are dropped and
 * the count cleared in the body (the block kept), then the array's
 * destructor FUN_0134f620 runs out of line and the base's destructor is
 * inlined (its vptr store, then the two names). FUN_00ae88c0, slot 1, is the
 * deleting one. The destructor is the class's key function, so this file
 * emits the vtable. */
Object016b3e78::~Object016b3e78()
{
    references28.removeAll();
}

/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b7c28.h"

/* derived name: the complete destructor: the three mutexes destroyed and
 * the reference at +0xd0 emptied by compare-and-swap, then the members
 * torn down, last first. FUN_00bed6f0, slot 1, is the deleting one. The
 * destructor is the class's key function, so this file emits the vtable. */
Object016b7c28::~Object016b7c28()
{
    mutex8.destroy();
    mutex18.destroy();
    mutex30.destroy();
    heldD0.clear();
}

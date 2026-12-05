/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aff88.h"

/* derived name: the complete destructor: FUN_008b6370 called with the
 * object and the int at +0x48 cleared, then the members released, last
 * first, then the root's destructor in line (its two names). FUN_008b5d80
 * is the deleting one. The destructor is the class's key function, so this
 * file emits the vtable. */
Object016aff88::~Object016aff88()
{
    FUN_008b6370();
    unknown48 = 0;
}

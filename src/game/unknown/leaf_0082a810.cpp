/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aeb70.h"

/* derived name: the complete destructor: the pointer to the one object is
 * cleared; the members are released, last first, then the base's.
 * FUN_0082aa60, slot 1, is the deleting one. The destructor is the class's
 * key function, so this file emits the vtable. */
Object016aeb70::~Object016aeb70()
{
    D_581bce0 = 0;
}

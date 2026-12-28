/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00e82570.h"

/* derived names: the complete destructor of the class of
 * tlg_game_object00e82570.h: it stores the vtable, passes the object to
 * FUN_00e82150 and runs its base's destructor FUN_00c55550 as a tail call.
 * FUN_00e825a0, slot 1, is the deleting one. The destructor is the class's
 * key function, so this file emits the vtable. */
void FUN_00e82150(Object016b9108 *object); /* derived name */

Object00e82570::~Object00e82570()
{
    FUN_00e82150(this);
}

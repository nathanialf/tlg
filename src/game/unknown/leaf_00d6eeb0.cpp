/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00d6eeb0.h"

/* derived names: the complete destructor of the class whose vtable is at
 * 0x16baac8 (tlg_game_object00d6eeb0.h):
 * it stores the vtable, passes the object to FUN_00d6e9b0 and runs its base's
 * destructor FUN_00d30550 as a tail call. FUN_00d6eee0, slot 1, is the deleting
 * one. The destructor is the class's key function, so this file emits the
 * vtable. */
void FUN_00d6e9b0(Object00d6eeb0 *self); /* derived name */

Object00d6eeb0::~Object00d6eeb0()
{
    FUN_00d6e9b0(this);
}

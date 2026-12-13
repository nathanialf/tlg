/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016bd620.h"

/* FUN_00e0d770 (slot 0): the reference emptied by compare-and-swap, then
 * the members and the base torn down (the reference's plain release, the
 * root's vptr and its two names); FUN_00e0d910, slot 1, the deleting one.
 * The destructor is the class's key function, so this file emits the
 * vtable. */
Object016bd620::~Object016bd620()
{
    held28.clear();
}

/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ad480.h"

/* derived name: the complete destructor: the reference at +0x100 emptied
 * first (the exchange with 0), then the members released, last first, then
 * Object00774560's complete destructor (the tail jump to 0x774560).
 * FUN_00784d20 is the deleting one. The destructor is the class's key
 * function, so this file emits the vtable. */
Object016ad480::~Object016ad480()
{
    held100.clear();
}

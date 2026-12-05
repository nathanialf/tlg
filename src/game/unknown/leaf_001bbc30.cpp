/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a7650.h"

/* derived name: the pointer to the game's record (FUN_00203010 sets it) */
extern Object016a7650 *D_57c9390;

/* derived name: the complete destructor: the pointer at 0x57c9390 cleared,
 * then the members go, last first. FUN_001bcff0, slot 1, is the deleting
 * one. The destructor is the class's key function, so this file emits the
 * vtable. */
Object016a7650::~Object016a7650()
{
    D_57c9390 = 0;
}

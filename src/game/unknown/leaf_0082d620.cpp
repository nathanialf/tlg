/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aeba8.h"

/* derived name: FUN_0082d620, the key function (FUN_0082dde0 the deleting
 * one): the references at +0xc8 emptied with no room kept (clear(0), the
 * shared 0x138c8d0); then the members, last first, and the base */
Object016aeba8::~Object016aeba8()
{
    objectsc8.clear(0);
}

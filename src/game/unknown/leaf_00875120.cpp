/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00875120.h"

/* derived names: the complete destructor: the pointer at 0x581e3a8
 * cleared, then the member at +0x98 and the base destroyed (0xb129d0, then
 * 0xd687e0 as a tail call). FUN_00875160, slot 1, is the deleting one. The
 * destructor is the class's key function, so this file emits the vtable. */
Object00875120::~Object00875120()
{
    D_581e3a8 = 0;
}

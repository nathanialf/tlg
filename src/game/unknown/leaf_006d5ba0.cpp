/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_charactersensorext.h"

/* derived name: the complete destructor: the pool closed when there is one
 * and the reference emptied either way, then the members released, last
 * first, and Object016c78d0's destructor (`jmp 0x7b1d50`). FUN_006d5ee0 is
 * the deleting one. The destructor is the class's key function, so this
 * file emits the vtable. */
CharacterSensorExt::~CharacterSensorExt()
{
    pool2978.closeAndClear();
}

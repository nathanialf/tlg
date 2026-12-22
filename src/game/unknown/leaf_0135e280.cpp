/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cb1a0.h"

/* derived name: slot 0 of the vtable at 0x16cb1a0: whether the int at +0x14 is 1, 2 or 3; the class's key function, so this unit
 * emits the vtable */
int Object016cb1a0::slot0() const
{
    return state8[3] >= 1 && state8[3] <= 3;
}

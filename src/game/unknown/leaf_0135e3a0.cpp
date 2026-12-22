/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cb1a0.h"

/* derived name: slot 12 of the vtable at 0x16cb1a0: whether the int at +0xc is 2 or 26 */
int Object016cb1a0::slot12() const
{
    return state8[1] == 2 || state8[1] == 26;
}

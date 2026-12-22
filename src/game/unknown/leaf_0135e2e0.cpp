/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cb1a0.h"

/* derived name: slot 6 of the vtable at 0x16cb1a0: whether slot 7 or, when
 * that returns 0, slot 12 returns nonzero */
int Object016cb1a0::slot6() const
{
    return slot7() != 0 || slot12() != 0;
}

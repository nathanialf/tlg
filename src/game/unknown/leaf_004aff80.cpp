/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aa0d0.h"

/* slot 9 of the vtable at 0x16aa0d0 (its pointer at 0x16aa128), kept by the
 * capture door's (0x16aa198): the position and the direction brought up to
 * date by the object's own slot 11 */
void SoldierTarget::slot9()
{
    slot11(&position, &direction);
}

/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_holder004b6fe0.h"

/* FUN_004b6fe0 (tlg_game_holder004b6fe0.h): the target's reference taken
 * while the array is searched, dropped, then its element removed and the
 * ones after it moved down */
void Holder004b6fe0::remove(SoldierTarget *target)
{
    int index = targets.indexOf(Ref00503fb0<SoldierTarget>(target));
    if (index >= 0)
        targets.removeAt(index);
}

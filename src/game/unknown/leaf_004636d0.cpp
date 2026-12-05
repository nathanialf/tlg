/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object004636d0.h"

/* derived name: the three emptied in order, the reference by
 * compare-and-swap */
void FUN_004636d0(Object004636d0 *object)
{
    object->unknownd8 = 0;
    object->namee0.release();
    object->helde8.clear();
}

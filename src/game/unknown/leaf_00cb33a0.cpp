/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b8fd0.h"

/* slot 11 (the destructor calls it directly): nothing while the grid is
 * off; else the reference emptied, the grid turned off and released */
void Object016b8fd0::FUN_00cb33a0()
{
    if (!unknown50)
        return;
    unknownb8.clear();
    unknown50 = 0;
    grid.release();
}

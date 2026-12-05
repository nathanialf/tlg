/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_record01372af0.h"

void Record01372c50::reset()
{
    unknown14 = 0;
    unknown0 = 0;
    unknown8 = 0;
    unknown10 = -1;
    elements.clear();
    references.clear(0);
    for (int i = 0; i < 4; ++i)
        unknown18[i] = 0;
}

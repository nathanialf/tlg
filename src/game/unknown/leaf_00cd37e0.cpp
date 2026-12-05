/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b9330.h"

Object016b9330::~Object016b9330()
{
    Link00cd37e0 *link = link48;
    if (link && link->owner20) {
        link->owner20->link48 = 0;
        link->owner20 = 0;
    }
}

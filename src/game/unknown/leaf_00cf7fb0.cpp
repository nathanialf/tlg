/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00cf7fb0.h"

/* the link at +0xb8 undone from both sides (the object its back pointer
 * names loses its own link, then the back pointer is cleared); the
 * reference at +0xc0 and the base's names go after */
Object016b9ba0::~Object016b9ba0()
{
    if (Link00cf7fb0 *link = linkb8) {
        if (Object016b9ba0 *owner = link->owner20) {
            owner->linkb8 = 0;
            link->owner20 = 0;
        }
    }
}

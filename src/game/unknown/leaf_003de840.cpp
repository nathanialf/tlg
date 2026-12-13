/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a8eb8.h"

/* derived name: the records destroyed and freed and their pointer cleared;
 * then the members, last first, and the base */
Object016a8eb8::~Object016a8eb8()
{
    if (records) {
        delete[] records;
        records = 0;
    }
}

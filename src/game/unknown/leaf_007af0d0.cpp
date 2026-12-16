/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016adec8.h"

/* derived name: FUN_007af0d0, the complete destructor: the elements and the
 * block deleted, each pointer then cleared; then the members, last first,
 * and the base */
Object016adec8::~Object016adec8()
{
    if (elements) {
        delete[] elements;
        elements = 0;
    }
    if (block320) {
        delete[] block320;
        block320 = 0;
    }
}

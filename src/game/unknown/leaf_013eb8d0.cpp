/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013eb8d0.h"

Object013eb8d0::~Object013eb8d0() {}

/* derived name: the base's destructor, 0x13eb8e0: the two objects and the
 * block deleted, each pointer cleared behind its own test, then what
 * FUN_00fe9c50 gives up, then the members */
Object016d4de8::~Object016d4de8()
{
    if (part1e8) {
        delete part1e8;
        part1e8 = 0;
    }
    if (block220) {
        delete block220;
        block220 = 0;
    }
    if (part228) {
        delete part228;
        part228 = 0;
    }
    FUN_00fe9c50(this);
}

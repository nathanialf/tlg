/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01481650.h"

Object01481650::~Object01481650() {}

/* derived name: the base's destructor, 0x1481660: the two objects and the
 * block deleted, each pointer cleared behind its own test, then what
 * FUN_01256320 gives up, then the members (0x13eb8e0's copy) */
Object016d74e8::~Object016d74e8()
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
    FUN_01256320(this);
}

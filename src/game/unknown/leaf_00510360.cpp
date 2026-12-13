/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016aaff8.h"

/* 0x510360: the pool given up, its word at +0x48 reset first; the Name
 * and the reference released, then the base's destructor as a tail call */
Object016aaff8::~Object016aaff8()
{
    pool.resetAndShutdown();
}

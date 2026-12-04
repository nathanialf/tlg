/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ae5f8.h"
#include "tlg_game_object016b85e0.h"

void FUN_00c57220(Object016b85e0 *node); /* derived name (leaf_00c57120.cpp) */

/* derived name: FUN_00812ac0: each object of the array at +0x1208 handed to
 * FUN_00c57220 (the count read again after each); then the members, last
 * first, and the base */
Object016ae5f8::~Object016ae5f8()
{
    for (unsigned i = 0; i < objects1208.size(); ++i)
        FUN_00c57220(static_cast<Object016b85e0 *>(objects1208.at(i).get()));
}

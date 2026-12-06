/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ab5d0.h"

/* FUN_0054cdd0, the complete destructor (tlg_game_object016ab5d0.h): the
 * reference at +0x1e0 emptied by compare-and-swap and the block at +0x188
 * deleted, then the members released, last first, and Object016cb108's
 * destructor (0x1358d70). FUN_0054daa0, slot 1, is the deleting one. */
Object016ab5d0::~Object016ab5d0()
{
    reference1e0.clear();
    delete holder188;
}

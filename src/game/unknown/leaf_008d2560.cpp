/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b02e0.h"

void FUN_008eb740(); /* derived name */

/* FUN_008d2560, the complete destructor (tlg_game_object016b02e0.h): the
 * reference at +0x1f0 emptied by compare-and-swap; the object at +0x1c8,
 * when there is one, deleted after FUN_008eb740 and the pointer cleared;
 * the pointer to the one object at 0x581f4b8 cleared; then the members
 * released, last first, and Object016c81c0's destructor (0xd687e0).
 * FUN_008d31c0, slot 1, is the deleting one. */
Object016b02e0::~Object016b02e0()
{
    reference1f0.clear();
    if (object1c8) {
        FUN_008eb740();
        delete object1c8;
        object1c8 = 0;
    }
    D_581f4b8 = 0;
}

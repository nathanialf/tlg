/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016abd48.h"

/* FUN_00608580, the complete destructor (tlg_game_object016abd48.h):
 * FUN_00609480 on the object, then the members released, the last first,
 * and Object016c81c0's destructor (0xd687e0). FUN_0060a3c0, slot 1, is the
 * deleting one. */
Object016abd48::~Object016abd48()
{
    FUN_00609480();
}

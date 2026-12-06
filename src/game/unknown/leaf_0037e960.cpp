/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a8dd8.h"

/* FUN_0037e960, the complete destructor (tlg_game_object016a8dd8.h): the
 * two holders deleted; the members' destructors and the base's follow */
Object016a8dd8::~Object016a8dd8()
{
    delete buffer158;
    delete values160;
}

/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a80b0.h"

/* FUN_002bff40, the complete destructor (tlg_game_object016a80b0.h): the
 * reference emptied by compare-and-swap and both arrays emptied with their
 * blocks given back; the members' destructors and the base's follow */
Object016a80b0::~Object016a80b0()
{
    held238.clear();
    array240.clear();
    array258.clear();
}

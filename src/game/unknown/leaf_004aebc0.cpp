/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_target004ad600.h"

/* derived name: with neither count above zero, the references cleared,
 * the one at +0x80 last */
void FUN_004aebc0(Manager004ae010 *object) /* derived name */
{
    if (object->unknownC0 > 0 || object->unknownC4 > 0)
        return;
    object->held78.clear();
    object->held90.clear();
    object->held98.clear();
    object->heldA0.clear();
    object->held80.clear();
}

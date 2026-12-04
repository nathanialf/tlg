/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016be370.h"

void FUN_00e97d70(Object016be370 *object) /* derived name */
{
    if (object->pending50)
        object->pending50 = 0;
    if (Object00e97d70 *held = object->held38.get()) {
        held->buffer28.reset();
        object->held38.clear();
    }
}

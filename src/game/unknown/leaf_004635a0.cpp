/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object004636d0.h"
#include "tlg_libc.h"

/* derived names: the object reset: its name released, the five arrays of
 * names emptied to no capacity, the counts cleared and the bounds made
 * infinite, the three FUN_004636d0 empties emptied, then the rest cleared.
 * Called by 0x42f950, 0x4315b0 and 0x463070. */
void FUN_004635a0(Object004636d0 *object) /* derived name */
{
    object->name24.release();
    object->names28.clear(0);
    object->names40.clear(0);
    object->names58.clear(0);
    object->names70.clear(0);
    object->names88.clear(0);
    object->unknowna0 = 0;
    object->unknowna4 = 0;
    object->unknownac = 0;
    object->unknownb0 = HUGE_VALF;
    object->unknownb4 = HUGE_VALF;
    object->unknownc0 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
    object->unknownd4 = HUGE_VALF;
    FUN_004636d0(object);
    object->unknownf4 = -HUGE_VALF;
    object->unknownf0 = -HUGE_VALF;
    object->unknown100 = 0;
    object->unknownfe = 0;
    object->unknownfc = 0;
    object->unknownf8 = 0;
    for (int i = 0; i < 9; ++i)
        object->unknown190[i] = 0;
}

/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object009690d0.h"

/* derived names: puts an object in slot `index` of the target's array of
 * exchanged references at +0x1e8, or the target's own object for that array
 * when none is given; nothing without a target or past the array's count. */
void FUN_009690d0(Object009690d0 *self, Value009690d0 *value, int index) /* derived name */
{
    Object016b91f0 *target = self->target;
    if (target && index < target->array1e8.size()) {
        if (value)
            target->array1e8.at(index).set(value);
        else
            target->array1e8.at(index).set(target->reference50.get());
    }
}

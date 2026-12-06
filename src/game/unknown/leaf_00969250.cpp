/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object009690d0.h"

/* derived name: the reference at `index` of the target's array at +0x200
 * replaced by `value` where the owner has its target and the index is
 * below the array's count (compared unsigned, `cmp [rax+0x208], edx; jbe`, the element at the signed index);
 * called from 0x96a00a and two more sites */
void FUN_00969250(Object009690d0 *self, Value009690d0 *value, int index)
{
    Target009690d0 *target = self->target;
    if (target && unsigned(index) < target->slots200.size())
        target->slots200.at(index).set(value);
}

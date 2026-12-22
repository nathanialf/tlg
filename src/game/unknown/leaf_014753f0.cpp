/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_clipapply013f9e20.h"

/* derived name: the owner's step: its records' blends stepped by the step of
 * its element (or the set's own), the block's four switches' edges taken,
 * then every element's on flag's edges taken and its step set to the
 * owner's time, with one over it (zero for none). */
void FUN_014753f0(ClipBlockOwner01474cc0 *owner) /* derived name */
{
    ClipBlockSet01474cc0 *set = owner->set;
    ClipBlock014753f0 *block = set->target;
    const float step = set->elementOrOwn(&owner->id)->step;
    FUN_01474cc0(owner, 2, -1, 0, step);
    for (int i = 0; i < 4; ++i)
        block->switches[i].update();
    const float time = owner->time->time;
    const int count = set->count;
    if (count <= 0)
        return;
    const int flag = owner->set->flag != 0;
    for (int i = 0; i < count; ++i) {
        ParamElement013f9ca0 *each = set->elements[i];
        const int was = each->wasOn;
        const int now = each->on;
        const bool ended = was && now == 0;
        each->fade = was || now == 0 ? flag : 1;
        each->ended = ended;
        each->wasOn = now;
        each->step = time;
        if (time == 0.0f)
            each->rate = 0.0f;
        else
            each->rate = 1.0f / each->step;
    }
}

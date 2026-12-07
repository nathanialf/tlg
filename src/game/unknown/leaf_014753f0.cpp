/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_clipapply013f9e20.h"

// NONMATCHING: 85/158 at 629 bytes against 615 (mini with leaf_01474cc0.cpp, round 1580S, six
// compiles): equal through the four switches. The rate's `if` reading the step back after
// the zero store keeps the branch to LoopUnswitch (a select is not unswitched; the arm's load
// blocks SimplifyCFG's speculation), so the element loop is copied on the time as the base's
// is. Left: the copies' order (the base falls into the zero copy, `jne` to the other), the
// fade's two cmovs (the base tests `on` inside, `wasOn` outside; here the other way round,
// with either order of the && written) with the 1 made in each iteration, and the count in
// r8d (r9d here). `!now && wasOn` for the end gives branches (jump threading), not selects.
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
    const int count = set->count;
    const float time = owner->time->time;
    const int flag = owner->set->flag != 0;
    for (int i = 0; i < count; ++i) {
        ParamElement013f9ca0 *each = set->elements[i];
        const int now = each->on;
        each->fade = now && !each->wasOn ? 1 : flag;
        each->ended = each->wasOn && !now;
        each->wasOn = now;
        each->step = time;
        each->rate = 0.0f;
        if (time != 0.0f)
            each->rate = 1.0f / each->step;
    }
}

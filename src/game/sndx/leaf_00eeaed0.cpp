/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_player00ef0800.h"
#include "tlg_types.h"

/* derived name: one group of a player stepped by `step`. Its text is its
 * condition (on without one) unless the group is timed. An idle group waits
 * for its condition, then sets its bits; it stays on while the condition
 * holds and for its release time after, or, timed, for the time its text
 * gives; then its bits are cleared, and it waits again unless it is timed. */
// NONMATCHING: 139 of 141 at the base's size (641 bytes): one pair. Where a timed group
// turns on (0xeeb037) the base makes the 0.0 that stands for its time (`vxorps xmm0`)
// before the store of the time and this build after it. Measured: the order is the
// instruction selector's in this build (the store, then the constant exported for the
// next block's phi) and no later pass moves it; the other arm's pair (0xeeb0be) is equal.
// Round 1709E (no compile): the block is `store float 0.0; br` and the join's phi takes 0.0
// from it. The builder makes a phi's constant before it counts the terminator
// (SelectionDAGBuilder::visit), so the constant, its copy and the store carry one order
// number and the source-order scheduler falls to its tie-break (src_ls_rr_sort to
// BURRSort): the scheduler-tie class. The base's order would follow from an instruction
// before the store that uses 0.0f in that block; the base's block has none that emits code
// (0xeeb037: `vxorps`, the store, the join at 0xeeb047).
// Refuted in the round before 3010F: the time read in the compare itself with no local.
void FUN_00eeaed0(Player00ef0800 *player, u32 group, f32 step) /* derived name */
{
    Group00ef0800 *g = &player->groups[group];
    const char *text = 0;
    if (g->text)
        text = (const char *)(g->text + reinterpret_cast<s64>(player->object->base));
    if (!g->timed)
        g->on = player->flag(text, true);
    switch (g->state) {
    case -1:
    case GROUP_IDLE:
    idle:
        g->set = false;
    case GROUP_WAIT:
        if (!g->on) {
            g->state = GROUP_WAIT;
            break;
        }
        FUN_00ef0800(player, group, true);
        g->set = true;
        if (g->timed) {
            g->time = 0.0f;
            goto timed;
        }
        g->offTime = 0.0f;
        goto release;
    case GROUP_RELEASE:
        g->offTime = g->on ? 0.0f : g->offTime + step;
    release:
        if (g->on || g->release > g->offTime) {
            g->state = GROUP_RELEASE;
            break;
        }
        goto end;
    case GROUP_TIMED:
        g->time += step;
    timed:
        {
            const f32 time = g->time;
            if (player->number(text, 0.0f) > time) {
                g->state = GROUP_TIMED;
                break;
            }
            g->on = false;
        }
    end:
        FUN_00ef0800(player, group, false);
        if (!g->timed)
            goto idle;
        if (group <= 3) {
            FUN_00ef0800(player, group, false);
            g->active = false;
        }
        g->state = GROUP_IDLE;
        break;
    }
}

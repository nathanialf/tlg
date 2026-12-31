/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_player00ef0800.h"
#include "tlg_types.h"

/* derived name: one group of a player stepped by `step`. Its text is its
 * condition (on without one) unless the group is timed. An idle group waits
 * for its condition, then sets its bits; it stays on while the condition
 * holds and for its release time after, or, timed, for the time its text
 * gives; then its bits are cleared, and it waits again unless it is timed. */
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
        timed:
            {
                const f32 time = g->time;
                if (player->number(text, 0.0f) > time) {
                    g->state = GROUP_TIMED;
                    break;
                }
                g->on = false;
            }
        } else {
            g->offTime = 0.0f;
        release:
            if (g->on || g->release > g->offTime) {
                g->state = GROUP_RELEASE;
                break;
            }
        }
        FUN_00ef0800(player, group, false);
        if (!g->timed)
            goto idle;
        if (group <= 3) {
            FUN_00ef0800(player, group, false);
            g->active = false;
        }
        g->state = GROUP_IDLE;
        break;
    case GROUP_RELEASE:
        g->offTime = g->on ? 0.0f : g->offTime + step;
        goto release;
    case GROUP_TIMED:
        g->time += step;
        goto timed;
    }
}

/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016d7a28.h"

using namespace fade013e7030;

/* derived names: slot 3 of the vtable at 0x16d54f8: one step of the sine fade,
 * byte for byte FUN_013e7030's (leaf_013e7030.cpp, tlg_game_fade013e7030.h).
 * The member is the class's key function, so this file emits the vtable. */
void Object016d54f8::FUN_013f56a0()
{
    if (control->restart) {
        control->state = 0;
        value = 0.0f;
        time = 0.0f;
    }
    restarted = control->restart;
    restarted = control->state == 0 && control->direction == 1 ? 1 : restarted;
    if (control->direction == 1)
        time += control->step / duration;
    else
        time -= control->step / duration;
    time = clamp(time, 0.0f, 1.0f);
    const float t = time;
    if (t < 0.5f)
        value = easeInSine(t * 2.0f) * 0.5f;
    else
        value = easeOutSine((t - 0.5f) * 2.0f) * 0.5f + 0.5f;
    if (control->direction == 1)
        control->state = 1;
    else
        control->state = value > 1e-8f ? 2 : 0;
}

/* derived name: the rate the track goes by. Out of line in the class's unit (no copy of it is left
 * in the executable): FUN_01035ba0 reads the pointer again behind its store of the rate (0x103927c,
 * 0x1039288), which a body seen by the caller's own unit does not leave. */
const FadeControl013e7030 *Object016d54f8::pace() const
{
    return control;
}

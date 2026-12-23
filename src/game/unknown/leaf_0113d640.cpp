/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

extern const float D_15251c0[11]; /* derived: the rates by speed (leaf_00fbcff0.cpp) */

/* derived names: FUN_00fbcff0's walk toward a target (leaf_00fbcff0.cpp)
 * with the distance under which the value is set to the target an argument
 * instead of 1e-10, over its own unit's constants (10, 1 and 59.999996, the
 * same values).
 * NOINLINE (D106), as FUN_00fbcff0: the base calls it at all 22 sites (2 in FUN_01114f30, 13 in FUN_01124b60, 3 in
 * FUN_0112bcd0: 0x112d579, 0x112eafc, 0x112eb4c, 4 in FUN_011331c0) and jumps to it nowhere, with a constant speed and
 * threshold at 0x112d579, and none of the four callers holds a copy of the body (none reads D_15251c0); without the
 * mark this build takes it in line in FUN_0112bcd0. */
NOINLINE void FUN_0113d640(float *value, float target, float speed, float step,
                           float threshold) /* derived name */
{
    float distance = target - *value > 0.0f ? target - *value : *value - target;
    if (distance >= threshold) {
        speed = speed < 0.0f ? 0.0f : (speed < 10.0f ? speed : 10.0f);
        unsigned index = (unsigned)speed;
        if (index == 10)
            index = 9;
        float part = speed - (float)index;
        float rate = (1.0f - part) * D_15251c0[index] + part * D_15251c0[index + 1];
        float frames = step * 59.999996f;
        int whole = (int)frames;
        float fraction = frames - (float)whole;
        while (whole-- > 0)
            *value = *value + (target - *value) * rate;
        *value = *value + fraction * rate * (target - *value);
    } else {
        *value = target;
    }
}

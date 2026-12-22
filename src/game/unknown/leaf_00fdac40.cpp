/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

/* derived names: a copy of FUN_00fbcff0 (leaf_00fbcff0.cpp, where the walk
 * is described) over its own unit's constants: moves a value toward a target
 * at 60 frames a second by a rate read from the eleven-entry table D_15251c0
 * at a speed clamped to 0..10. Called only from its own unit. NOINLINE (D106): the base
 * calls it at all 13 sites, FUN_00fd91a0's with a constant speed among them,
 * and its copies FUN_010c3260, FUN_010f2570, FUN_011e5140, FUN_012a78e0 and
 * FUN_012cf0d0 stay out of line for one call each. */
extern const float D_15251c0[11]; /* derived: the rates by speed */

NOINLINE void FUN_00fdac40(float *value, float target, float speed, float step) /* derived name */
{
    float distance = target - *value > 0.0f ? target - *value : *value - target;
    if (distance >= 1e-10f) {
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

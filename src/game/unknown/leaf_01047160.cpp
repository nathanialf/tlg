/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"

/* derived names: a copy of FUN_00fbcff0 (leaf_00fbcff0.cpp, where the walk
 * is described) over its own unit's constants: moves a value toward a target
 * at 60 frames a second by a rate read from the eleven-entry table D_15251c0
 * at a speed clamped to 0..10. Called only from its own unit.
 * NOINLINE (docs/DECISIONS.md D106): the base calls it at its 12 sites (nine
 * in FUN_01039fe0, two in FUN_01035ba0, 0x1046a0b in FUN_01045f90), and this
 * build takes it in line at the last without the mark, as its copies
 * FUN_00fbcff0, FUN_00fdac40 and FUN_010f2570. */
extern const float D_15251c0[11]; /* derived: the rates by speed */

NOINLINE void FUN_01047160(float *value, float target, float speed, float step) /* derived name */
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

/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_vector00fdab40.h"

/* derived names: FUN_00fdab40's walk of a vector toward a target
 * (leaf_00fdab40.cpp) with the distance under which the vector is set to
 * the target an argument instead of 1e-10 (as FUN_01190a80 is
 * FUN_00fbcff0's), over its own unit's constants (10, 1 and 59.999996).
 * Called from FUN_0117b3d0 and FUN_01184060. */
extern const float D_15251c0[11]; /* derived: the rates by speed */

void FUN_01190ed0(Vector4Loop *value, const Vector4Loop &target, float speed, float step,
                  float threshold) /* derived name */
{
    Vector4Loop d = target - *value;
    if (dot(d, d) >= threshold * threshold) {
        speed = speed < 0.0f ? 0.0f : (speed < 10.0f ? speed : 10.0f);
        unsigned index = (unsigned)speed;
        if (index == 10)
            index = 9;
        float part = speed - (float)index;
        float rate = (1.0f - part) * D_15251c0[index] + part * D_15251c0[index + 1];
        float frames = step * 59.999996f;
        int whole = (int)frames;
        float fraction = frames - (float)whole;
        for (;;) {
            d = target - *value;
            if (!(whole-- > 0))
                break;
            *value = rate * d + *value;
        }
        *value = fraction * rate * d + *value;
    } else {
        *value = target;
    }
}

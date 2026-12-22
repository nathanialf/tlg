/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_vector00fdab40.h"

/* derived names: the speeds and the ratios by level (leaf_0113ef30.cpp) */
extern const float D_1525160[11];
extern const float D_1525190[11];

/* derived name: the length of a whole step, a sixtieth of a second */
static const float STEP_01190cb0 = 1.0f / 60.0f; /* derived name */

/* derived names: one step of the given length: the vector pulled toward the
 * target by the speed times the distance left, its rate then scaled by the
 * ratio */
static inline void step(Vector4Loop *value, Vector4Loop *rate, const Vector4Loop &target,
                        float speed, float ratio, float time) /* derived name */
{
    const Vector4Loop pull = speed * (target - *value);
    *value = *value + time * *rate + pull * (0.5f * time * time);
    *rate = ratio * (*rate + pull * time);
}

/* derived names: FUN_0113ef30's steps over a time for a vector: the speed and the ratio read
 * from the two tables at the level (clamped to 0 and 10, the fraction between
 * two entries blended), a whole step taken while more than a sixtieth of a
 * second is left, then the rest as one last step with the ratio rescaled to
 * its length. Called by FUN_01184060. */
// NONMATCHING: 62/108 aligned at the base's 532 bytes and 108 instructions (round 2170B; a mini with
// leaf_0113ef30.cpp). Left: the base sums (value + time * rate) + pull * half where this adds the pull to
// the value first, and it makes the last step's ratio after the sum it scales. In FUN_011e4ed0, the same
// bytes in another unit, the ratio rescaled inside step() gave the second; `moved` (value + time * rate)
// read before the pull gave the first but reads the rate first in both arms (539 bytes).
void FUN_01190cb0(Vector4Loop *value, Vector4Loop *rate, const Vector4Loop &target, float level,
                  float time) /* derived name */
{
    level = level < 0.0f ? 0.0f : (level < 10.0f ? level : 10.0f);
    unsigned index = unsigned(level);
    if (index == 10)
        index = 9;
    const float t = level - float(index);
    const float speed = D_1525160[index] * (1.0f - t) + D_1525160[index + 1] * t;
    const float ratio = D_1525190[index] * (1.0f - t) + D_1525190[index + 1] * t;
    while (time > STEP_01190cb0) {
        step(value, rate, target, speed, ratio, STEP_01190cb0);
        time -= STEP_01190cb0;
    }
    step(value, rate, target, speed, ratio / (ratio + (1.0f - ratio) * (time / STEP_01190cb0)),
         time);
}

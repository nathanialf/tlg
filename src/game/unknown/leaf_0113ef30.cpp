/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_math.h"

/* derived names: two tables of eleven floats indexed by a level from 0 to
 * 10: a speed (22 to 256) and a ratio (0.835 down to 0.62). Twelve other
 * functions read the pair (FUN_0052b180, FUN_00590aa0, FUN_00f65830, ...).
 * Defined here: with the tables only declared, the unit reaches them
 * through loads that the scheduler places apart from the base's `lea`
 * (cookbook 15541; 65 of 69 then). */
extern const float D_1525160[11];
const float D_1525160[11] = {
#include "gen/D_1525160.inc"
};
extern const float D_1525190[11];
const float D_1525190[11] = {
#include "gen/D_1525190.inc"
};

struct Target011424a0; /* derived name: not traced */

/* derived name: one step of the given length (FUN_011424a0, 0x675 bytes, not
 * written): the point and the goal are four floats each */
void FUN_011424a0(Float4 *point, const Float4 *goal, Target011424a0 *target, float speed,
                  float ratio, float step); /* derived name */

/* derived name: the length of a whole step, a sixtieth of a second */
static const float STEP_011424a0 = 1.0f / 60.0f; /* derived name */

/* derived names: the steps of FUN_011424a0 over a time: the speed and the
 * ratio read from the two tables at the level (clamped to 0 and 10, the
 * fraction between two entries blended), a whole step taken while more than
 * a sixtieth of a second is left, then the rest as one last step with the
 * ratio rescaled to its length. Called by FUN_01114f30. */
void FUN_0113ef30(Float4 *point, const Float4 *goal, Target011424a0 *target, float level,
                  float time) /* derived name */
{
    level = level < 0.0f ? 0.0f : (level < 10.0f ? level : 10.0f);
    unsigned index = unsigned(level);
    if (index == 10)
        index = 9;
    const float t = level - float(index);
    const float speed = D_1525160[index] * (1.0f - t) + D_1525160[index + 1] * t;
    const float ratio = D_1525190[index] * (1.0f - t) + D_1525190[index + 1] * t;
    while (time > STEP_011424a0) {
        FUN_011424a0(point, goal, target, speed, ratio, STEP_011424a0);
        time -= STEP_011424a0;
    }
    FUN_011424a0(point, goal, target, speed,
                 ratio / (ratio + (1.0f - ratio) * (time / STEP_011424a0)), time);
}

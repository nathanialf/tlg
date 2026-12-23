/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"
#include "tlg_game_object016a7be0.h"

/* derived names: the lower and the higher of two values, by value (the base
 * chooses between two values, not two addresses: 0x29e3c7 and 0x29e3d4,
 * 0x29e42a and 0x29e439, 0x29e472 and 0x29e483) */
static inline float lower(float a, float b) /* derived name */
{
    return a < b ? a : b;
}

static inline float higher(float a, float b) /* derived name */
{
    return a > b ? a : b;
}

/* derived names: the level of a track at a time, one level per step: the
 * first at 0, the last at the length or past it, else the two levels around
 * the time mixed by how far into its step it falls (left as it is where the
 * track has no step for it). In line twice in FUN_0029e280, twice in
 * FUN_0029e4a0 and twice in FUN_0029e630 (0x29e785, 0x29e818); the time held
 * to the length for the two end tests alone shows at 0x29e347 (the walk
 * starts from the time itself, 0x29e37a); the length comes by reference: it
 * is read again there, behind the first copy's stores, and stands first in
 * the test at 0x29e35d; the walk is tested at its head and counts from 1 the
 * level at the end of the step: its guard is `count > 1` (0x29e2e3), its
 * register one below the index (0x29e2fa, 0x29e2fe) */
static inline void levelAt(float *level, const Array01343a80<float> &levels, float time,
                           const float &length, float step) /* derived name */
{
    const unsigned count = levels.size();
    const float end = lower(length, time);
    if (end == 0.0f) {
        *level = levels.at(0);
        return;
    }
    if (length == end) {
        *level = levels.at(count - 1);
        return;
    }
    for (unsigned i = 1; i < count; ++i) {
        if (time <= step) {
            const float first = levels.at(i - 1);
            *level = (levels.at(i) - first) * (time / step) + first;
            return;
        }
        time -= step;
    }
}

/* derived names: the lowest and the highest level of a track between two
 * times (called by FUN_002a14e0, FUN_002a1700, FUN_002a1920 and
 * FUN_0029e940): both clamped to [0, the surface's distance], ahead of the
 * readiness test (the clamps' zero is not the first end test's, made again at
 * 0x29e2b5; in FUN_0029e4a0 at 0x29e4cd); 0 unless the surface is ready and
 * the first is below the second; else the levels at the two times and every
 * level whose step falls strictly between them (with the mode set, those
 * above 0 alone, 0x29e424), and 1. */
int FUN_0029e280(Object016a7be0 *track, const Array01343a80<float> &levels, float *minimum,
                 float *maximum, int mode, float from, float to, float step)
{
    if (from < 0.0f)
        from = 0.0f;
    if (from > track->distance)
        from = track->distance;
    if (to < 0.0f)
        to = 0.0f;
    if (to > track->distance)
        to = track->distance;
    if (track->isReady != 1 || from >= to)
        return 0;
    float level = 0.0f;
    levelAt(&level, levels, from, track->distance, step);
    *minimum = level;
    *maximum = level;
    levelAt(&level, levels, to, track->distance, step);
    *minimum = lower(*minimum, level);
    *maximum = higher(*maximum, level);
    const unsigned count = levels.size();
    for (unsigned i = 0; i < count; ++i) {
        const float time = i * step;
        if (from < time) {
            if (time >= to)
                break;
            if (mode && levels.at(i) <= 0.0f)
                continue;
            *minimum = lower(*minimum, levels.at(i));
            *maximum = higher(*maximum, levels.at(i));
        }
    }
    return 1;
}

/* derived names: the average level of a track between two times (called by
 * FUN_002a1e10): both clamped to [0, length]; 0 unless the mode is 1 and
 * the first is below the second; else the levels at the two times and every
 * level whose step falls strictly between them, averaged into `average`,
 * and 1. */
int FUN_0029e4a0(int mode, const Array01343a80<float> &levels, float *average, float length,
                 float from, float to, float step)
{
    if (from < 0.0f)
        from = 0.0f;
    if (from > length)
        from = length;
    if (to < 0.0f)
        to = 0.0f;
    if (to > length)
        to = length;
    if (mode != 1 || from >= to)
        return 0;
    float level = 0.0f;
    levelAt(&level, levels, from, length, step);
    float sum = level;
    levelAt(&level, levels, to, length, step);
    sum += level;
    unsigned count = 2;
    for (unsigned i = 0; i < levels.size(); ++i) {
        const float time = i * step;
        if (from < time) {
            if (time >= to)
                break;
            sum += levels.at(i);
            ++count;
        }
    }
    *average = sum / count;
    return 1;
}

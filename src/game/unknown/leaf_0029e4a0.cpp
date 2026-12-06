/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01343a80.h"

/* derived names: the level of a track at a time, one level per step: the
 * first at 0, the last at the length, else the two levels around the time
 * mixed by how far into its step it falls (left as it is past the end);
 * inlined twice in FUN_0029e4a0 */
static inline void levelAt(float *level, const Array01343a80<float> *levels, float time,
                           float length, float step) /* derived name */
{
    const unsigned count = levels->size();
    if (time == 0.0f) {
        *level = levels->at(0);
        return;
    }
    if (time == length) {
        *level = levels->at(count - 1);
        return;
    }
    for (unsigned i = 0; i + 1 < count; ++i) {
        if (time <= step) {
            const float first = levels->at(i);
            *level = (levels->at(i + 1) - first) * (time / step) + first;
            return;
        }
        time -= step;
    }
}

/* derived names: the average level of a track between two times (called by
 * FUN_002a1e10): both clamped to [0, length]; 0 unless the mode is 1 and
 * the first is below the second; else the levels at the two times and every
 * level whose step falls strictly between them, averaged into `average`,
 * and 1. */
// NONMATCHING: 9/116, 386 bytes for 397 (four compiles; landed: the helper writing through a
// pointer into one shared level (the int phis, `vmovd r8d`, the second's default the first's),
// the count read once at the helper's head, the unsigned step counter). Left: the step loop's
// induction: the base keeps i and tests (i + 1) + 1 against the count (`lea ecx, [rdi+1]; add
// edi, 2; cmp edi, r9d; mov edi, ecx`), indexing at(i) and at(i + 1) through `inc ecx; movsxd`;
// this build counts j = i + 1 (`inc edi`) and indexes at(j - 1), at(j); then registers.
int FUN_0029e4a0(int mode, const Array01343a80<float> *levels, float *average, float length,
                 float from, float to, float step)
{
    if (mode != 1)
        return 0;
    if (from < 0.0f)
        from = 0.0f;
    if (from > length)
        from = length;
    if (to < 0.0f)
        to = 0.0f;
    if (to > length)
        to = length;
    if (from >= to)
        return 0;
    float level = 0.0f;
    levelAt(&level, levels, from, length, step);
    float sum = level;
    levelAt(&level, levels, to, length, step);
    sum += level;
    unsigned count = 2;
    for (unsigned i = 0; i < levels->size(); ++i) {
        const float time = i * step;
        if (from < time) {
            if (time >= to)
                break;
            sum += levels->at(i);
            ++count;
        }
    }
    *average = sum / count;
    return 1;
}

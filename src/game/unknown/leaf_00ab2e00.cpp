/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>

#include "tlg_game_object016ab1d8.h"

/* derived names: the path's points from the current one (+0x270) walked
 * with a position from `first`: forward (+0x0) while it is short of
 * `second`, the step (+0x14) added after each point, or, for a negative
 * `second`, back (+0x8) while it is past `second`, each point's step taken
 * off on reaching it; a point at or beyond `first` that FUN_0051f6a0 gives
 * a radius for counts: the least radius kept and the radii added up, the
 * sum divided by the count at the end. 1 when a point counted. */
// NONMATCHING: 442 bytes against 422 (round 1510C, 2 compiles): the base's code in its order but
// the count and the found flag zeroed once before the direction's test (the two loops' entries
// sharing them), where this build zeroes them in each loop's entry in different orders; `found` in
// r15d and `minRadius` in r14 there, the other way round here; the mean's divide with the sum in
// xmm0 (no `vxorps` before the conversion)
int FUN_00ab2e00(Object016ab1d8 *path, float first, float second, float *minRadius,
                 float *averageRadius)
{
    *minRadius = FLT_MAX;
    *averageRadius = 0.0f;
    int found = 0;
    unsigned count = 0;
    if (PathPoint0051b980 *point = path->unknown270) {
        float position = first;
        if (second >= 0.0f) {
            for (; point; point = static_cast<PathPoint0051b980 *>(point->next0)) {
                if (position >= first) {
                    if (position >= second)
                        break;
                    float radius;
                    if (FUN_0051f6a0(&radius, point, 0)) {
                        ++count;
                        found = 1;
                        *averageRadius += radius;
                        if (radius < *minRadius)
                            *minRadius = radius;
                    }
                }
                position += point->step14;
            }
        } else {
            for (;;) {
                if (position <= first) {
                    if (position <= second)
                        break;
                    float radius;
                    if (FUN_0051f6a0(&radius, point, 0)) {
                        ++count;
                        found = 1;
                        *averageRadius += radius;
                        if (radius < *minRadius)
                            *minRadius = radius;
                    }
                }
                point = static_cast<PathPoint0051b980 *>(point->previous8);
                if (!point)
                    break;
                position -= point->step14;
            }
        }
        if (count)
            *averageRadius /= count;
    }
    return found;
}

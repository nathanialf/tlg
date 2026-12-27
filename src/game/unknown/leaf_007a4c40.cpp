/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>

#include "tlg_game_lanedistance.h"
#include "tlg_game_target013d02c0.h"

/* derived names: the open end nearest to a point among the segments whose
 * index is not in `skipped`, no farther than the target's range: the
 * segment's index and which end (1 the first, 0 the second); 0 when
 * there is none, else 1 (FUN_013d02c0 passes the list and its count from a pair) */
// NONMATCHING: 873 of 857 bytes, 124 of 217 instructions, 164 of 215 with registers masked (a mini, round
// 2684S). Left: the index as in FUN_007a4fa0 (in ebp in the base, 0x7a4c9c), and the floats of the loop with
// the list: the point in xmm10 to xmm12 there (0x7a4c59), in xmm11 to xmm13 here
int FUN_007a4c40(Target013d02c0 *target, const Float4 *point, const int *skipped,
                 unsigned skippedCount, int *index, int *end) /* derived name */
{
    const unsigned count = target->segments.size();
    if (count == 0)
        return 0;
    const float x = point->x;
    const float y = point->y;
    const float z = point->z;
    float nearest = FLT_MAX;
    int foundEnd = 0;
    int found = -1;
    for (unsigned i = 0; i < count; ++i) {
        bool skip = false;
        for (unsigned k = 0; k < skippedCount; ++k) {
            if (skipped[k] == i) {
                skip = true;
                break;
            }
        }
        if (skip)
            continue;
        const Segment007a4c40 &segment = target->segments.at(i);
        /* both ends are copied ahead of both flags: the second's lanes stand there
         * (0x7a4cd0 to 0x7a4cdc, 0x7a4e4b to 0x7a4e57) */
        const Float4 first = segment.ends[0];
        const Float4 second = segment.ends[1];
        if (segment.open[0]) {
            const float distance = distanceBetweenPoints(first.x, first.y, first.z, x, y, z);
            if (distance <= target->range && distance >= 0.0f && nearest > distance) {
                nearest = distance;
                found = i;
                foundEnd = 1;
            }
        }
        if (segment.open[1]) {
            const float distance = distanceBetweenPoints(second.x, second.y, second.z, x, y, z);
            if (distance <= target->range && distance >= 0.0f && nearest > distance) {
                nearest = distance;
                found = i;
                foundEnd = 0;
            }
        }
    }
    if (found == -1)
        return 0;
    *index = found;
    *end = foundEnd;
    return 1;
}

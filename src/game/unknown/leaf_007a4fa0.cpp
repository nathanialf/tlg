/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>
#include "tlg_libc.h"
#include "tlg_game_target013d02c0.h"

/* derived names: FUN_007a4c40's search among the ends whose flag is not set
 * (0x7a5032, 0x7a50a3), however far: the end nearest to a point among the
 * segments whose index is not in `skipped`: the segment's index and which end
 * (1 the first, 0 the second); 0 when there is none, else 1 */
// NONMATCHING: 707 of 707 bytes, 150 of 170 instructions at the gate (a mini, round 2676S). One block,
// twice (0x7a5039 to 0x7a5062, 0x7a5174 to 0x7a519d): the first end has x in xmm3, y in xmm4 and z in
// xmm6 in the base, and the third square is made behind the first sum; here x is in xmm6, y in xmm3,
// z in xmm4. `nearest > distance` and `distance < nearest` give different bytes (0x7a5092)
int FUN_007a4fa0(Target013d02c0 *target, float x, float y, float z, const int *skipped,
                 unsigned skippedCount, int *index, int *end) /* derived name */
{
    const unsigned count = target->segments.size();
    if (count == 0)
        return 0;
    float nearest = FLT_MAX;
    int found = -1;
    int foundEnd = 0;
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
        const Float4 second = segment.ends[1];
        if (!segment.open[0]) {
            const float dx = segment.ends[0].x - x;
            const float dy = segment.ends[0].y - y;
            const float dz = segment.ends[0].z - z;
            const float distance = sqrtf(dx * dx + dy * dy + dz * dz);
            if (nearest > distance) {
                nearest = distance;
                found = i;
                foundEnd = 1;
            }
        }
        if (!segment.open[1]) {
            const float dx = second.x - x;
            const float dy = second.y - y;
            const float dz = second.z - z;
            const float distance = sqrtf(dx * dx + dy * dy + dz * dz);
            if (nearest > distance) {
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

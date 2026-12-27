/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>
#include "tlg_game_lanedistance.h"
#include "tlg_game_target013d02c0.h"

/* derived names: FUN_007a4c40's search among the ends whose flag is not set
 * (0x7a5032, 0x7a50a3), however far: the end nearest to a point among the
 * segments whose index is not in `skipped`: the segment's index and which end
 * (1 the first, 0 the second); 0 when there is none, else 1 */
// NONMATCHING: 707 of 707 bytes, 137 of 170 instructions, 166 of 168 with registers masked (a mini, round
// 2684S). The floats and the order of the two choices (0x7a509b, 0x7a509f) are the base's. Left: the index
// is in ebp in the base (0x7a4fec), in eax here, and with it the registers of the inner loop
int FUN_007a4fa0(Target013d02c0 *target, float x, float y, float z, const int *skipped,
                 unsigned skippedCount, int *index, int *end) /* derived name */
{
    const unsigned count = target->segments.size();
    if (count == 0)
        return 0;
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
         * (0x7a5020 to 0x7a502c, 0x7a515b to 0x7a5167) */
        const Float4 first = segment.ends[0];
        const Float4 second = segment.ends[1];
        if (!segment.open[0]) {
            const float distance = distanceBetweenPoints(first.x, first.y, first.z, x, y, z);
            if (nearest > distance) {
                nearest = distance;
                found = i;
                foundEnd = 1;
            }
        }
        if (!segment.open[1]) {
            const float distance = distanceBetweenPoints(second.x, second.y, second.z, x, y, z);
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

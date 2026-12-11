/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include <float.h>
#include "tlg_libc.h"

#include "tlg_game_target013d02c0.h"

/* derived names: the open end nearest to a point among the segments whose
 * index is not in `skipped`, no farther than the target's range: the
 * segment's index and which end (1 the first, 0 the second); false when
 * there is none (FUN_013d02c0 passes the list and its count from a pair) */
// NONMATCHING: 20/217, 873 bytes for 857 (single unit, round 1729E, 4 compiles). The shape is the
// base's: the loop unswitched on the skipped count, the search, the two ends, the three tests
// joined without branches. Settled by bytes: the segments are an array read through at(int) with
// an unsigned counter (`movsxd rbx, ebp` at 0x7a4cc5; a plain pointer and an int counter widen
// it); the first end is read in place inside its test (x, y, z in that order at 0x7a4ced: a
// copy made before the test is sunk into it in the reverse order); the second end is copied
// before the first test (0x7a4cd0). Left: the float registers from the entry on (the point in
// xmm10 to xmm12 and the nearest in xmm6 in the base; xmm11 to xmm13 and xmm5 here), and the
// nearest test's operands (`vucomiss xmm6, xmm0; seta` in the base: an ordered less-than with
// its operands swapped; `vucomiss d, nearest; setb` here; `distance < nearest` and `nearest >
// distance` give the same bytes). Next: the IR of the three-way test (which compare is
// ordered) and why the second end's loads sit before the first test in the developers' form.
bool FUN_007a4c40(Target013d02c0 *target, const Float4 *point, const int *skipped,
                  unsigned skippedCount, int *index, int *end) /* derived name */
{
    const unsigned count = target->segments.size();
    if (count == 0)
        return false;
    const float x = point->x;
    const float y = point->y;
    const float z = point->z;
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
        if (segment.open[0]) {
            const float dx = segment.ends[0].x - x;
            const float dy = segment.ends[0].y - y;
            const float dz = segment.ends[0].z - z;
            const float distance = sqrtf(dx * dx + dy * dy + dz * dz);
            if (distance <= target->range && distance >= 0.0f && nearest > distance) {
                nearest = distance;
                found = i;
                foundEnd = 1;
            }
        }
        if (segment.open[1]) {
            const float dx = second.x - x;
            const float dy = second.y - y;
            const float dz = second.z - z;
            const float distance = sqrtf(dx * dx + dy * dy + dz * dz);
            if (distance <= target->range && distance >= 0.0f && nearest > distance) {
                nearest = distance;
                found = i;
                foundEnd = 0;
            }
        }
    }
    if (found == -1)
        return false;
    *index = found;
    *end = foundEnd;
    return true;
}

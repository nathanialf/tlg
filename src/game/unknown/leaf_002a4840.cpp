/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_segment002a4840.h"
#include "tlg_libc.h"
#include "tlg_math.h"

/* derived name: the point of the segment from `start` to `end` nearest to
 * `point`, written to `nearest` (an end itself where the point lies beyond
 * it, else the start moved along the segment's direction with the start's
 * fourth lane), and its distance from the point (61 call sites). */
// NONMATCHING: 50/91, 397 bytes for 394 (one compile): the base reads start's lane before
// end's (`vmovss xmm11, [rsi]; vmovss xmm8, [rdx]`, x, y, z in order) and sums the squared
// length as (y * y + x * x) + z * z, which is this unit's IR at both stages; the build's code
// has (x * x + z * z) + y * y, a regrouping made after the IR (the same regrouping is the
// base's own in the first dot product at 0x2a48dd and absent in the second in both), and
// `product + start` for the base's `start + product` at 0x2a494b.
// Round 1705E, measured: with unaligned Float4 pointees the two end copies are `vmovups` where the base
// has `vmovaps xmm0, [rsi]; vmovaps [rcx], xmm0` (0x2a48fc, 0x2a4931): the pointees are 16-byte aligned
// (46/91 with Float4). Round 1706E: one declaration, tlg_game_segment002a4840.h; 50/91 as before.
float FUN_002a4840(const Float4A &point, const Float4A &start, const Float4A &end,
                   Float4A *nearest) /* derived name */
{
    float x = end.x - start.x;
    float y = end.y - start.y;
    float z = end.z - start.z;
    const float lengthSquared = x * x + y * y + z * z;
    const float scale = lengthSquared - 1e-10f > 0.0f ? 1.0f / sqrtf(lengthSquared) : 0.0f;
    x *= scale;
    y *= scale;
    z *= scale;
    const float along = (point.x - start.x) * x + (point.y - start.y) * y + (point.z - start.z) * z;
    if (along < 0.0f) {
        *nearest = start;
    } else if ((end.x - point.x) * x + (end.y - point.y) * y + (end.z - point.z) * z < 0.0f) {
        *nearest = end;
    } else {
        *nearest = Float4A(start.x + along * x, start.y + along * y, start.z + along * z, start.w);
    }
    const float fromX = nearest->x - point.x;
    const float fromY = nearest->y - point.y;
    const float fromZ = nearest->z - point.z;
    return sqrtf(fromX * fromX + fromY * fromY + fromZ * fromZ);
}

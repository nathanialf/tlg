/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_libc.h"
#include "tlg_math.h"
#include "tlg_game_fade013d2490.h"
#include "tlg_game_object016d68e8.h"
#include "tlg_game_vector.h"

static inline float length(const Float4 &v) /* derived name */
{
    return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
}

/* derived names: the lengths of a two-bone limb and how far its end is to
 * reach: x the length of the upper bone's pose position (the target's entry
 * `upper`, +0x70), y the lower bone's, z the distance from the root joint's
 * position to the point, held half a millimetre under the two lengths'
 * sum; w zero. Written through out; the upper length
 * is left in the return register (xmm0 is kept to the end). FUN_00f51a70 is func_00f509e0.cpp's copy. */
float FUN_01213150(Float4A &out, const Float4 &point, int lower, int upper, int root,
                   Object016d68e8 *fade) /* derived name */
{
    FadeTarget013d2490 *target = fade->owner->target;
    const FadeTargetEntry013d2490 &upperEntry = target->entries[upper];
    const FadeTargetEntry013d2490 &lowerEntry = target->entries[lower];
    const Float4 lowerBone(reinterpret_cast<const Float4 &>(lowerEntry.unknown70));
    const Float4 upperBone(reinterpret_cast<const Float4 &>(upperEntry.unknown70));
    const Float4A &origin = joint(fade, root).unknown50.unknown0;
    const float upperLength = length(upperBone);
    const float lowerLength = length(lowerBone);
    const float x = point.x - origin.x;
    const float y = point.y - origin.y;
    const float z = point.z - origin.z;
    float reach = sqrtf(x * x + y * y + z * z);
    reinterpret_cast<Vec4 &>(out) = _mm_setzero_ps();
    const float sum = lowerLength + upperLength;
    out.x = upperLength;
    out.y = lowerLength;
    if (sum - reach < 0.0005f)
        reach = sum - 0.0005f;
    out.z = reach;
    return upperLength;
}

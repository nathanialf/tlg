/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cf260.h"
#include "tlg_game_ranges013989c0.h"
#include "tlg_libc.h"

/* derived name: three floats drawn, each within its extent of its centre:
 * the bounds first, then the three draws (randomBetween013989c0's form) */
static inline Float3 randomIn(const Float3 &centre, const Float3 &extent) /* derived name */
{
    Float3 low;
    low.x = centre.x - extent.x;
    low.y = centre.y - extent.y;
    low.z = centre.z - extent.z;
    Float3 high;
    high.x = centre.x + extent.x;
    high.y = centre.y + extent.y;
    high.z = centre.z + extent.z;
    float x = randomUnit013989c0();
    float y = randomUnit013989c0();
    float z = randomUnit013989c0();
    Float3 result;
    result.x = low.x + (high.x - low.x) * x;
    result.y = low.y + (high.y - low.y) * y;
    result.z = low.z + (high.z - low.z) * z;
    return result;
}

/* derived name: two pi over a cycle, 0 for a cycle within 1e-5 of 0 */
static inline float rateOf(float cycle) /* derived name */
{
    return (cycle > 1e-5f || cycle < -1e-5f) ? (1.0f / cycle) * (2.0f * 3.14159265f) : 0.0f;
}

/* derived name: one item given its swing from the level: the boot time
 * drawn within its range (at least 1e-5), the amplitude drawn and scaled by
 * the owner's float and the mean of the three floats at +0x100 of the
 * object at +0xc8, the cycle offset and the cycle drawn; the item's rate is
 * two pi over the cycle (not negative), and its cycle becomes a draw of it
 * for a random level (isRandom 1), else half the offset times it */
// NONMATCHING: 1394 bytes for 1402, 54/284 (round 1766B, 1 compile): the thirteen draws in the
// base's order, every constant (1 / RAND_MAX as 2^-30, 1e-5, 1 / 3, two pi, 0.5), the two
// maxima and the item's stores are the base's. LEFT: (1) the cycle offset: the base keeps the
// level's six floats as read across its three draws, doubles the draws (`vaddss xmm1, xmm1,
// xmm1` stored at 0xb3e85f..0xb3e889) and only forms centre - extent and the sums after the
// cycle's three draws (0xb3e9d6..0xb3ea5b); this build subtracts before the draws and finishes
// the offset before the cycle is drawn, as the base itself does for the amplitude and the cycle:
// the offset's bounds are not made before its draws in the base's source; (2) the amplitude's and
// the cycle's reads: the base reads the three extents, then the centres (0xb3e720), this build
// pair by pair.
void Object016cf260::FUN_00b3e690(Item01395e80 *item, const Level01395e80 *const &level)
{
    const float drawnTime = randomIn013989c0(level->bootTime.x, level->bootTime.y);
    const float bootTime = drawnTime < 1e-5f ? 1e-5f : drawnTime;
    const float scale =
        fabsf(unknownc8->scale[0] + unknownc8->scale[1] + unknownc8->scale[2]) / 3.0f;
    const Float3 amplitude = randomIn(level->amplitude, level->amplitudeRange);
    const float scaled = scale * unknownc4;
    item->amplitude.x = scaled * amplitude.x;
    item->amplitude.y = scaled * amplitude.y;
    item->amplitude.z = scaled * amplitude.z;
    item->bootTime = bootTime;

    const Float3 offset = randomIn(level->cycleOffset, level->cycleOffsetRange);
    const Float3 cycle = randomIn(level->cycle, level->cycleRange);
    const float rateX = rateOf(cycle.x);
    const float rateY = rateOf(cycle.y);
    const float rateZ = rateOf(cycle.z);
    item->cycleOffset = offset;
    item->unknown4c = 0.0f;
    item->cycle = cycle;
    item->unknown3c = 0.0f;
    if (level->isRandom == 1) {
        const float x = randomUnit013989c0();
        const float y = randomUnit013989c0();
        const float z = randomUnit013989c0();
        item->cycle.x = x * item->cycle.x;
        item->cycle.y = y * item->cycle.y;
        item->cycle.z = z * item->cycle.z;
    } else {
        item->cycle.x = offset.x * 0.5f * cycle.x;
        item->cycle.y = offset.y * 0.5f * cycle.y;
        item->cycle.z = offset.z * 0.5f * cycle.z;
    }
    item->rate.x = rateX < 0.0f ? 0.0f : rateX;
    item->rate.y = rateY < 0.0f ? 0.0f : rateY;
    item->rate.z = rateZ < 0.0f ? 0.0f : rateZ;
    item->unknown2c = 0.0f;
    item->unknown0 = Float4A(0.0f, 0.0f, 0.0f, 0.0f);
}

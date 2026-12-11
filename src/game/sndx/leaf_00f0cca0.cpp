/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_speakers00f0cdd0.h"
#include "tlg_types.h"

static const float kLevelStep = 1.0f / 16384.0f; /* derived name */
static const float kLevelLimit = 4.0f;           /* derived name */

static inline float smaller(float a, float b) /* derived name */
{
    return a < b ? a : b;
}

void FUN_00f0cdd0(Speakers00f0cdd0 *layout, u32 angle, float *levels, float *scales,
                  float gain); /* derived name */

/* derived name: a sound at `angle`, as wide as `spread` (0x4000 a point,
 * -0x4000 the point half a quarter on), added to the levels of the speakers:
 * between the two, one share at the angle and one half a quarter on, the
 * scales given to the nearer */
void FUN_00f0cca0(Speakers00f0cdd0 *layout, u32 angle, s32 spread, float *levels, float *scales,
                  float gain) /* derived name */
{
    if (spread == 0x4000) {
        FUN_00f0cdd0(layout, angle, levels, scales, gain);
    } else if (spread == -0x4000) {
        FUN_00f0cdd0(layout, angle + 0x800, levels, scales, gain);
    } else {
        const s32 far = (0x4000 - spread) >> 1;
        const float nearGain = quarterSine(0x4000 - far) * gain;
        const float farGain = quarterSine(far) * gain;
        float *const farScales = spread >= 0 ? 0 : scales;
        float *const nearScales = spread >= 0 ? scales : 0;
        FUN_00f0cdd0(layout, angle, levels, nearScales, nearGain);
        FUN_00f0cdd0(layout, angle + 0x800, levels, farScales, farGain);
    }
}

/* derived name: a sound at `angle` added to the levels of the two speakers
 * it stands between (each at most 4), their scales multiplied into
 * `scales` when it is given */
// NONMATCHING: 100/106, the same size: the first speaker's sine only. The base adds its two
// products as written (`vaddss xmm1, xmm1, xmm3`) and multiplies it by the level second
// (`vmulss xmm1, xmm1, xmm3`); the build swaps both (Reassociate's rank order: the chain from the
// division is seven deep and outranks the table's loads). The second speaker's sine is equal.
// Round 1711E (3 compiles), the unit's IR read: the first sine is `T * (part * 1/256)`, `p2 + p1`,
// `level * sum` (rewritten by Reassociate, the table's loads ranked above the part); the second is
// as written, `(part * 1/256) * T`, `p1 + p2`, `sum * level`, and the base has the as-written form
// in both. Excluded by bytes: the level read before the sine (`(a->level * kLevelStep) *
// quarterSine(...)`: the level's load moves above the table's, 38/107; the base loads it after,
// 0xf0cea1); quarterSine's clamp as a conditional expression (the same IR). Open: what ranks the
// first sine's part below its table loads here and not in the base (`0x4000 - along` is the
// two calls' only difference).
void FUN_00f0cdd0(Speakers00f0cdd0 *layout, u32 angle, float *levels, float *scales,
                  float gain) /* derived name */
{
    const s32 at = angle & 0x1fff;
    Speaker00f0cdd0 *a = &layout->speakers[0];
    Speaker00f0cdd0 *b = &layout->speakers[1];
    for (u32 i = 0; i < layout->count - 1; ++i) {
        if (a->angle <= at && at <= b->angle)
            break;
        ++a;
        ++b;
    }
    const s32 along = ((at - a->angle) << 14) / (b->angle - a->angle);
    const u32 first = a->channel;
    const u32 second = b->channel;
    const float firstGain = quarterSine(0x4000 - along) * (a->level * kLevelStep);
    const float secondGain = quarterSine(along) * (b->level * kLevelStep);
    levels[first] = smaller(firstGain * gain + levels[first], kLevelLimit);
    levels[second] = smaller(secondGain * gain + levels[second], kLevelLimit);
    if (scales) {
        scales[first] = a->scale * scales[first];
        scales[second] = b->scale * scales[second];
    }
}

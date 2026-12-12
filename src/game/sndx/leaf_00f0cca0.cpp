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
// NONMATCHING: 102/106, the same size, in the mini with sndx_sine.cpp (single-unit quarterSine
// stays a call): the limit's load only. Allocation gives it xmm3 after `vmulss xmm2, xmm2, xmm3`
// as the base (0xf0cf06); the build's post-RA pass renames it xmm4 and loads it before that
// multiply. Round 1792C: both sines equal with quarterSine out of line at the compile (the
// caller's Reassociate no longer ranks its products below the division's chain), 1 compile.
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

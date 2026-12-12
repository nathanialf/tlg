/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_speakers00f0cdd0.h"
#include "tlg_types.h"

static const float kLevelStep = 1.0f / 16384.0f; /* derived name */
static const float kLevelLimit = 4.0f;           /* derived name */

static inline float smaller(float a, float b) /* derived name */
{
    return a < b ? a : b;
}

/* derived name: a sound at `angle` added to the levels of the two speakers
 * it stands between (each at most 4): FUN_00f0cdd0's body with no gain and
 * no scales (called twice by FUN_00ece910, the second time with the layout
 * at +0x4f4 of a global object) */
// NONMATCHING: 73/90, 344 bytes for 340, in the mini with sndx_sine.cpp (round 1792C): both
// sines' products are in the base's order now (FUN_00f0cdd0's change); the table's address only:
// the base converts the second product's part (`vcvtsi2ss xmm2, xmm0, ebx`, 0xf05d80) before
// the `lea` and reuses rbx for the table, the build converts it after the first product and
// keeps the table in rbp (pre-RA schedule order). 0 compiles of its own.
void FUN_00f05cd0(Speakers00f0cdd0 *layout, u32 angle, float *levels) /* derived name */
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
    levels[first] = smaller(firstGain + levels[first], kLevelLimit);
    levels[second] = smaller(secondGain + levels[second], kLevelLimit);
}

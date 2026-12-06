/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_speakers00f0cdd0.h"
#include "tlg_types.h"

/* where a sound stands among the speakers */
struct Pan00f0c7f0 { /* derived name */
    u8 unknown0[0x28];
    u32 flags;         /* +0x28: bit 0 the depth panned apart from the width */
    float depthAngle;  /* +0x2c: a turn is 2 */
    float depthSpread; /* +0x30 */
    float angle;       /* +0x34: a turn is 2 */
    float spread;      /* +0x38 */
    u8 unknown3c[0xc];
    float spreadScale; /* +0x48 */
};

static const u32 kPanSplit = 1;     /* derived name */
static const u32 kSpeakerCount = 8; /* derived name */
static const u32 kSpeakerLow = 3;   /* derived name: the low-frequency channel, never panned */

void FUN_00f0c9f0(Pan00f0c7f0 *pan, u32 index, Speakers00f0cdd0 *layout, s32 angle, s32 offset,
                  s32 spread, float *levels); /* derived name */
void FUN_00f0cca0(Speakers00f0cdd0 *layout, u32 angle, s32 spread, float *levels, float *scales,
                  float gain); /* derived name */

static inline float clamp(float value, float low, float high) /* derived name */
{
    return value < low ? low : (value > high ? high : value);
}

/* a spread of -1 to 1 as the panning takes it (0x4000 is 1) */
static inline s32 panSpread(float spread) /* derived name */
{
    return (s32)(clamp(spread, -1.0f, 1.0f) * 16384.0f);
}

/* a turn of 2 as the panning takes it (0x2000 a turn) */
static inline s32 panAngle(float angle) /* derived name */
{
    return (s32)(4096.0f * angle);
}

/* derived name: the levels of the eight speakers for the sound `index` of
 * `pan`: one pass with both angles, or, when the depth is panned apart, the
 * width's pass multiplied by the depth's own levels */
// NONMATCHING: 66/108, the same size (506), three compiles: the frame, the
// blocks, every operation and the tail are the base's; the residual is the
// order inside the three runs of arithmetic before the calls (scheduling).
// The base converts the spread beside the angles, after its scaling (`vmulss
// 16384; vmulss [+0x34]; vmulss [+0x2c]; store; vcvttss2si` three times at
// 0xf0c862), the build converts it at once (`vmulss 16384; vcvttss2si eax`
// before the angles); before the second call the base clamps the spread,
// then takes the angle, then scales the spread. Lead, not compiled: the
// spread kept as a float (the clamped product) ahead of the angles and
// scaled and converted where the call takes it.
void FUN_00f0c7f0(Pan00f0c7f0 *pan, u32 index, Speakers00f0cdd0 *layout,
                  float *levels) /* derived name */
{
    if (!(pan->flags & kPanSplit)) {
        const s32 spread = panSpread(pan->depthSpread * (pan->spreadScale * pan->spread));
        const s32 angle = panAngle(pan->angle);
        const s32 depthAngle = panAngle(pan->depthAngle);
        FUN_00f0c9f0(pan, index, layout, angle, depthAngle, spread, levels);
    } else {
        const s32 spread = panSpread(pan->spreadScale * pan->spread);
        const s32 angle = panAngle(pan->angle);
        FUN_00f0c9f0(pan, index, layout, angle, 0, spread, levels);
        const s32 depthAngle = panAngle(pan->depthAngle);
        const s32 depthSpread = panSpread(pan->spreadScale * pan->depthSpread);
        float depth[kSpeakerCount];
        float scales[kSpeakerCount];
        for (u32 i = 0; i < kSpeakerCount; ++i)
            scales[i] = 1.0f;
        for (u32 i = 0; i < kSpeakerCount; ++i)
            depth[i] = 0.0f;
        FUN_00f0cca0(layout, depthAngle, depthSpread, depth, scales, 1.0f);
        for (u32 i = 0; i < kSpeakerCount; ++i) {
            if (i != kSpeakerLow)
                depth[i] = scales[i] * depth[i];
        }
        for (u32 i = 0; i < kSpeakerCount; ++i) {
            if (i != kSpeakerLow)
                levels[i] = depth[i] * levels[i];
        }
    }
}

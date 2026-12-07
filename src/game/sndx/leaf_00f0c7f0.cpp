/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_record05a8e170.h"
#include "tlg_sndx_speakers00f0cdd0.h"
#include "tlg_types.h"

/* derived names: a channel of a sound as FUN_00f0c9f0 places it, 8 bytes:
 * the sound's index, its channel among the eight, its angle (0x2000 a
 * turn) and, for the low-frequency channel, its level (0x4000 is 1) */
struct PanChannel00f0c9f0 { /* derived name */
    u8 sound;               /* +0x0 */
    u8 channel;             /* +0x1 */
    s16 angle;              /* +0x2 */
    u8 unknown4[0x2];
    s16 level; /* +0x6 */
};

/* derived names: the channels of a pan's sounds and their count */
struct PanChannels00f0c9f0 {      /* derived name */
    PanChannel00f0c9f0 *channels; /* +0x0 */
    u32 count;                    /* +0x8 */
};

/* where a sound stands among the speakers */
struct Pan00f0c7f0 { /* derived name */
    u32 output;      /* +0x0: the record's output it plays on; 16 and over the current one */
    float gain;      /* +0x4: the gain of the panned channels */
    float lowGain;   /* +0x8: the gain of the low-frequency channel */
    float low;       /* +0xc: the low-frequency level added to every sound's */
    /* +0x10: the volume of each of the first 16 sounds (128 is 1) */
    const u8 *volumes;
    /* +0x18 and +0x20: each of the first 16 sounds' group and the groups'
     * volumes (128 is 1) */
    const u8 *groups;
    const u8 *groupVolumes;
    u32 flags;         /* +0x28: bit 0 the depth panned apart from the width, bit 1 mirrored */
    float depthAngle;  /* +0x2c: a turn is 2 */
    float depthSpread; /* +0x30 */
    float angle;       /* +0x34: a turn is 2 */
    float spread;      /* +0x38 */
    float width;       /* +0x3c: 1 the channels at their own angles, 0 all at one */
    u8 unknown40[0x8];
    float spreadScale; /* +0x48 */
    u8 unknown4c[0x4];
    float front; /* +0x50: 1 all at the output's front, 0 all at its back */
    u8 unknown54[0x4];
    PanChannels00f0c9f0 *channels; /* +0x58 */
};

static const u32 kPanSplit = 1;     /* derived name */
static const u32 kPanMirrored = 2;  /* derived name */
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

/* derived name: the index of the record's output a pan plays on */
static inline s32 outputIndex(const Pan00f0c7f0 *pan,
                              const Record05a8e170 *record) /* derived name */
{
    return pan->output < 16 ? pan->output : record->outputMap[record->currentOutput];
}

/* derived name: the output of the record a pan plays on */
static inline Output05a8e170 *panOutput(const Pan00f0c7f0 *pan) /* derived name */
{
    const s32 index = outputIndex(pan, D_5a8e170);
    return &D_5a8e170->outputs[index];
}

/* derived name: the levels of the eight speakers for the sound `index` of
 * `pan`: through the front layout of its output, the back one, or both,
 * mixed by the pan's share at the front */
// NONMATCHING: 42/96, 363 bytes for 371 (3 compiles): the blocks, the mixed branch (the record
// held across both calls, the output's index read again) and the blend are the base's; the
// build hoists the mixed branch's first loads (the record, the pan's output) above the
// `front == 0` compare (`mov r13, [rip]; mov eax, [rbx]` before `vucomiss`), the base keeps
// each branch's loads after it (0xf0c4e4, 0xf0c537). Lead: which pass hoists (SimplifyCFG's
// HoistThenElseCodeToIf on identical leading loads or GVN's PRE), dumped on this unit.
void FUN_00f0c470(Pan00f0c7f0 *pan, u32 index, float *levels) /* derived name */
{
    if (pan->front == 1.0f) {
        FUN_00f0c7f0(pan, index, &panOutput(pan)->front, levels);
    } else if (pan->front == 0.0f) {
        FUN_00f0c7f0(pan, index, &panOutput(pan)->back, levels);
    } else {
        Record05a8e170 *const record = D_5a8e170;
        FUN_00f0c7f0(pan, index, &record->outputs[outputIndex(pan, record)].front, levels);
        float back[kSpeakerCount];
        FUN_00f0c7f0(pan, index, &record->outputs[outputIndex(pan, record)].back, back);
        const float front = pan->front;
        for (u32 i = 0; i < kSpeakerCount; ++i)
            levels[i] = front * levels[i] + (1.0f - front) * back[i];
    }
}

/* derived name: the levels of the eight speakers for the sound `index` of
 * `pan` at `angle`: every channel of that sound placed through the layout
 * at its own angle (mirrored when the pan says so, drawn together by the
 * width), the low-frequency channel added at its level; the gains scaled
 * by the sound's volume and its group's for the first 16 sounds */
// NONMATCHING: 833 bytes against 684 (2 compiles, the same in a mini with leaf_00f0cca0.cpp): the
// gains kept in memory and every test the base's; left: the frame (0x60 against 0x80), the width
// computed in the channels' branch where the base converts it once ahead of the loop (0xf0cb22), the
// index tested once where the base tests it again before the group's volume (0xf0caa7), each gain
// multiplied as volume * gain (the base gain * volume), and the closing scale scalar where the base
// multiplies the eight levels by the scales as one vector (0xf0cc75, the scales reloaded whole).
// Lead: the scales and the levels' scaling as one vector type in the source
void FUN_00f0c9f0(Pan00f0c7f0 *pan, u32 index, Speakers00f0cdd0 *layout, s32 angle, s32 offset,
                  s32 spread, float *levels) /* derived name */
{
    PanChannels00f0c9f0 *channels = pan->channels;
    float scales[kSpeakerCount];
    for (u32 i = 0; i < kSpeakerCount; ++i)
        levels[i] = 0.0f;
    for (u32 i = 0; i < kSpeakerCount; ++i)
        scales[i] = 1.0f;
    float gains[2] = {pan->gain, pan->lowGain};
    if (index < 16 && pan->volumes) {
        const float volume = pan->volumes[index] * (1.0f / 128.0f);
        for (u32 i = 0; i < 2; ++i)
            gains[i] *= volume;
    }
    if (index < 16 && pan->groupVolumes) {
        const float volume = pan->groupVolumes[pan->groups[index]] * (1.0f / 128.0f);
        for (u32 i = 0; i < 2; ++i)
            gains[i] *= volume;
    }
    for (u32 i = 0; i < channels->count; ++i) {
        const s32 width = (s32)(pan->width * 16384.0f);
        const PanChannel00f0c9f0 &channel = channels->channels[i];
        if (channel.sound != index)
            continue;
        if (channel.channel == kSpeakerLow) {
            levels[kSpeakerLow] += channel.level * (1.0f / 16384.0f) * gains[1];
            continue;
        }
        s32 place = layout->offsets[channel.channel] + angle + channel.angle;
        if (pan->flags & kPanMirrored)
            place = -place;
        if (width < 0x4000) {
            const s32 centre = (place + 0x7ff) & ~0xfff;
            place = ((place - centre) * width >> 14) + centre;
        }
        FUN_00f0cca0(layout, place + offset, spread, levels, scales, gains[0]);
    }
    levels[kSpeakerLow] += gains[1] * pan->low;
    for (u32 i = 0; i < kSpeakerCount; ++i)
        levels[i] = scales[i] * levels[i];
}

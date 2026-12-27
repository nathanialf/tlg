/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_record05a8e170.h"
#include "tlg_sndx_pan00f0c7f0.h"
#include "tlg_sndx_speakers00f0cdd0.h"
#include "tlg_types.h"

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
    return (s32)(spread * 16384.0f);
}

/* a turn of 2 as the panning takes it (0x2000 a turn) */
static inline s32 panAngle(float angle) /* derived name */
{
    return (s32)(4096.0f * angle);
}

/* derived name: the levels of the eight speakers for the sound `index` of
 * `pan`: one pass with both angles, or, when the depth is panned apart, the
 * width's pass multiplied by the depth's own levels */
// NONMATCHING: 96/108, the same size (506; round 2170C, one compile): the spread clamped first and
// converted in the call gives the base's first two calls. Left, the third call's run: the base takes the
// depth's angle after the clamp's minimum (0xf0c918, 0xf0c924) and converts it before the spread is
// scaled (0xf0c929, 0xf0c92d); here the angle's product stands before the clamp's compare. The angle
// taken in the third call's argument (round 2172C) is further off (89/108: the fills come first)
void FUN_00f0c7f0(Pan00f0c7f0 *pan, u32 index, Speakers00f0cdd0 *layout,
                  float *levels) /* derived name */
{
    if (!(pan->flags & kPanSplit)) {
        const float spread =
            clamp(pan->depthSpread * (pan->spreadScale * pan->spread), -1.0f, 1.0f);
        FUN_00f0c9f0(pan, index, layout, panAngle(pan->angle), panAngle(pan->depthAngle),
                     panSpread(spread), levels);
    } else {
        const float spread = clamp(pan->spreadScale * pan->spread, -1.0f, 1.0f);
        FUN_00f0c9f0(pan, index, layout, panAngle(pan->angle), 0, panSpread(spread), levels);
        const float depthSpread = clamp(pan->spreadScale * pan->depthSpread, -1.0f, 1.0f);
        const s32 depthAngle = panAngle(pan->depthAngle);
        float depth[kSpeakerCount];
        float scales[kSpeakerCount];
        for (u32 i = 0; i < kSpeakerCount; ++i)
            scales[i] = 1.0f;
        for (u32 i = 0; i < kSpeakerCount; ++i)
            depth[i] = 0.0f;
        FUN_00f0cca0(layout, depthAngle, panSpread(depthSpread), depth, scales, 1.0f);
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
 * mixed by the pan's share at the front. The back levels are declared first in
 * their block (the file is C): each branch reads the pan's output after the
 * `front == 0` compare (0xf0c4e4, 0xf0c537) */
void FUN_00f0c470(Pan00f0c7f0 *pan, u32 index, float *levels) /* derived name */
{
    if (pan->front == 1.0f) {
        FUN_00f0c7f0(pan, index, &panOutput(pan)->layouts[0], levels);
    } else if (pan->front == 0.0f) {
        FUN_00f0c7f0(pan, index, &panOutput(pan)->layouts[1], levels);
    } else {
        float back[kSpeakerCount];
        Record05a8e170 *const record = D_5a8e170;
        FUN_00f0c7f0(pan, index, &record->outputs[outputIndex(pan, record)].layouts[0], levels);
        FUN_00f0c7f0(pan, index, &record->outputs[outputIndex(pan, record)].layouts[1], back);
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

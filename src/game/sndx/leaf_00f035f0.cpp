/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_sndx_player.h"
#include "tlg_sndx_record05a8e170.h"
#include "tlg_sndx_speakers00f0cdd0.h"

extern const char D_15c4670[]; /* the message of lines 1231 and 1236 */
extern const char D_15c4690[]; /* the message of line 1243 */
extern const char D_15c46b6[]; /* the message of line 1266 */
extern const char D_15c46cf[]; /* the message of line 1273 */

/* derived name: the nine offsets a layout starts from */
extern const s16 D_1523900[9];

int FUN_00f03510(int code, int, int line, const char *format, ...); /* derived name */
void FUN_00ed1a40(void *buffer, const void *data, u64 size);        /* derived name */
void FUN_00ed4240(Speaker00f0cdd0 *entries, int first, int last);   /* derived name */

/* derived names: a speaker as the caller places it, 16 bytes */
struct SpeakerPlace00f035f0 { /* derived name */
    s32 speaker;              /* the layout's offset it sets: 0 to 8 without 3 */
    s32 channel;              /* +0x4: its place in a row of levels, -1 for none */
    f32 angle;                /* +0x8: in degrees, -360 to 360 */
    f32 level;                /* +0xc: -1 to 1 */
};

/* derived name: `degrees` in a layout's units, 0x1000 a turn */
static inline s32 layoutAngle(f32 degrees) /* derived name */
{
    return static_cast<s32>(degrees / 360.0f * 4096.0f);
}

/* derived name: whether a place stands at `angle` (0xf03850 and 0xf03890) */
static inline bool hasAngle(const SpeakerPlace00f035f0 *places, u32 count,
                            f32 angle) /* derived name */
{
    for (u32 i = 0; i < count; i++) {
        if (places[i].angle == angle)
            return true;
    }
    return false;
}

/* derived name: sets one of an output's two layouts from `count` places: each
 * speaker at its angle and, where no other place stands there, a turn on; then
 * sorted by angle, the last one repeated ahead of the first and the first one
 * behind the last */
// NONMATCHING: first text, 1186 of 1130 bytes, 267 of 247 instructions, 10 in place; the base calls
// FUN_00f03510 and checks the stack's guard behind it (0xf0364e), here it is jumped to
int FUN_00f035f0(u32 output, u32 side, const SpeakerPlace00f035f0 *places,
                 u32 count) /* derived name */
{
    if (output >= 16)
        return FUN_00f03510(-7, 0, 1231, D_15c4670, output);
    if (side >= 2)
        return FUN_00f03510(-7, 0, 1236, D_15c4670, output);
    if (count > 8)
        return FUN_00f03510(-7, 0, 1243, D_15c4690, count);

    Speakers00f0cdd0 *const layout = &D_5a8e170->outputs[output].front + side;
    FUN_00ed1a40(layout->offsets, D_1523900, sizeof(D_1523900));

    Speaker00f0cdd0 speakers[20];
    u32 made = 0;
    for (u32 i = 0; i < count; i++) {
        const SpeakerPlace00f035f0 &place = places[i];
        if (place.speaker >= sizeof(D_1523900) / sizeof(D_1523900[0]) || place.speaker == 3 ||
            place.channel < -1 || place.channel > 7)
            return FUN_00f03510(-7, 0, 1266, D_15c46b6);
        const f32 angle = place.angle;
        if (angle < -360.0f || angle > 360.0f)
            return FUN_00f03510(-7, 0, 1273, D_15c46cf, angle);

        s32 position;
        if (place.channel >= 0) {
            position = layoutAngle(angle);
            speakers[made].unknown0 = place.speaker;
            speakers[made].channel = place.channel;
            speakers[made].angle = position & 0x1fff;
            const f32 level = clampValue(place.level, -1.0f, 1.0f);
            const s16 size = static_cast<s16>((level < 0.0f ? -level : level) * 16384.0f);
            speakers[made].level = size;
            const s8 scale = place.level > 0.0f ? 1 : -1;
            speakers[made].scale = scale;
            made++;
            if ((angle >= 0.0f && !hasAngle(places, count, angle - 360.0f)) ||
                (angle < 0.0f && !hasAngle(places, count, angle + 360.0f))) {
                speakers[made].unknown0 = place.speaker;
                speakers[made].channel = place.channel;
                speakers[made].angle = layoutAngle(angle + 360.0f) & 0x1fff;
                speakers[made].level = size;
                speakers[made].scale = scale;
                made++;
            }
        } else {
            position = layoutAngle(angle);
        }
        layout->offsets[place.speaker] = position;
    }
    if (made)
        FUN_00ed4240(speakers, 0, made - 1);

    layout->speakers[0] = speakers[made - 1];
    layout->speakers[0].angle -= 0x2000;
    u32 set = 1;
    for (u32 i = 0; i < made; i++)
        layout->speakers[set++] = speakers[i];
    layout->speakers[set] = speakers[0];
    layout->speakers[set].angle += 0x2000;
    layout->count = set + 1;
    return 0;
}

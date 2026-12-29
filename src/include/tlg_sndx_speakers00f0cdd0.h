/* src/include/tlg_sndx_speakers00f0cdd0.h: the sound runtime's speaker
 * layout and the quarter sine its panning reads (game region, the sndx
 * runtime at 0xec18b0 to 0xf15220; docs/TARGETS.md). Every name here is
 * derived. */
#ifndef TLG_SNDX_SPEAKERS00F0CDD0_H
#define TLG_SNDX_SPEAKERS00F0CDD0_H

#include "tlg_types.h"

/* a speaker of the layout: where it stands on the circle (0x2000 a turn) */
struct Speaker00f0cdd0 { /* derived name */
    u8 unknown0;
    s8 channel; /* +0x1: its place in a row of levels */
    s8 scale;   /* +0x2 */
    u8 unknown3;
    s16 angle; /* +0x4 */
    s16 level; /* +0x6: 0x4000 is 1 */
};

struct Speakers00f0cdd0 {         /* derived name */
    Speaker00f0cdd0 speakers[20]; /* +0x0: in the order of their angles */
    u32 count;                    /* +0xa0 */
    /* +0xa4: each speaker's angle (0x2000 a turn), added to a sound's own by
     * FUN_00f0c9f0 (0xf0cb95: `movsx eax, word [rdi+rdx*2+0xa4]`); nine, set
     * by FUN_00f035f0 (18 bytes copied at 0xf036e4, a speaker past 8 refused
     * at 0xf0375d) */
    s16 offsets[9];
    u8 unknownb6[0x2];
};

/* 0xb8 bytes: an output holds two at +0x0 and +0xb8 (tlg_sndx_record05a8e170.h) */
static_assert(sizeof(Speakers00f0cdd0) == 0xb8, "a layout is 0xb8 bytes");

/* derived names: a speaker as the caller places it, 16 bytes */
struct SpeakerPlace00f035f0 { /* derived name */
    s32 speaker;              /* the layout's offset it sets: 0 to 8 without 3 */
    s32 channel;              /* +0x4: its place in a row of levels, -1 for none */
    f32 angle;                /* +0x8: in degrees, -360 to 360 */
    f32 level;                /* +0xc: -1 to 1 */
};

/* whether one of `count` places stands at `angle` (src/game/sndx/leaf_00ed4240.cpp) */
bool hasAngle(const SpeakerPlace00f035f0 *places, u32 count, f32 angle); /* derived name */
void sortSpeakers(Speaker00f0cdd0 *entries, u32 count);                  /* derived name */

/* the first quarter of a sine: 256 steps and its end */
extern const float D_1522a70[257];

static const u32 kQuarter = 0x4000; /* derived name */

/* the sine of `angle` (0x4000 a quarter turn), between the table's steps
 * (src/game/sndx/sndx_sine.cpp: no address of its own, the link inlines it) */
float quarterSine(u32 angle); /* derived name */

#endif

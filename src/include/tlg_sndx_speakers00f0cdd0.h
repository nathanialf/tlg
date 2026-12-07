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
    /* +0xa4: each of the eight channels' angle (0x2000 a turn), added to a
     * sound's own by FUN_00f0c9f0 (0xf0cb95: `movsx eax, word [rdi+rdx*2+0xa4]`) */
    s16 offsets[8];
    u8 unknownb4[0x4];
};

/* 0xb8 bytes: an output holds two at +0x0 and +0xb8 (tlg_sndx_record05a8e170.h) */
static_assert(sizeof(Speakers00f0cdd0) == 0xb8, "a layout is 0xb8 bytes");

/* the first quarter of a sine: 256 steps and its end */
extern const float D_1522a70[];

static const u32 kQuarter = 0x4000; /* derived name */

/* the sine of `angle` (0x4000 a quarter turn), between the table's steps */
inline float quarterSine(u32 angle) /* derived name */
{
    if (angle >= kQuarter - 1)
        angle = kQuarter - 1;
    const u8 part = angle;
    const u32 step = angle >> 6;
    return (0x100 - part) * (1.0f / 256.0f) * D_1522a70[step] +
           part * (1.0f / 256.0f) * D_1522a70[step + 1];
}

#endif

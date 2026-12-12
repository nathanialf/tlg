/* src/include/tlg_sndx_pan00f0c7f0.h: where a sound stands among the
 * speakers, as FUN_00f0c470 and FUN_00f0c7f0 read it and FUN_00ec9010 hands
 * it on (game region, the sndx runtime at 0xec18b0 to 0xf15220;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_SNDX_PAN00F0C7F0_H
#define TLG_SNDX_PAN00F0C7F0_H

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
    float unknown40;   /* +0x40: FUN_00ec9010 copies it to a voice's +0x84 */
    float unknown44;   /* +0x44: FUN_00ec9010 copies it to a voice's +0x7c */
    float spreadScale; /* +0x48 */
    u8 unknown4c[0x4];
    float front; /* +0x50: 1 all at the output's front, 0 all at its back */
    u8 unknown54[0x4];
    PanChannels00f0c9f0 *channels; /* +0x58 */
};

/* derived name: the levels of the eight speakers for the sound `index` of
 * `pan` (leaf_00f0c7f0.cpp) */
void FUN_00f0c470(Pan00f0c7f0 *pan, u32 index, float *levels);

#endif

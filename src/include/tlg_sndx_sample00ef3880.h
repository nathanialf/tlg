/* src/include/tlg_sndx_sample00ef3880.h: the sample FUN_00ef08f0 hands
 * FUN_00ef3880 to test its markers (game region, the sndx runtime at
 * 0xec18b0 to 0xf15220; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_SNDX_SAMPLE00EF3880_H
#define TLG_SNDX_SAMPLE00EF3880_H

#include "tlg_sndx_cursor00ef8a70.h"

/* derived names: what FUN_00ef08f0 hands FUN_00ef3880: a sample's loop and
 * length, and its markers: their count, and their offset in the bank's data
 * (0 for none) */
struct Sample00ef3880 { /* derived name */
    u8 unknown0[0xb0];
    u32 loopStart; /* +0xb0 */
    u32 loopEnd;   /* +0xb4 */
    u32 length;    /* +0xb8 */
    u8 unknownbc[0x10];
    u32 markerCount; /* +0xcc */
    u8 unknownd0[0x20];
    u64 markerOffset;         /* +0xf0 */
    const Bank00ef8a70 *bank; /* +0xf8 */
};

/* derived name: whether the samples from `from` up to `to` pass a marker at
 * `at`, heard `step` ahead (sample_passes00ef3880.cpp: inlined at the link
 * in FUN_00ef3880, twice) */
bool passesMarker(const Sample00ef3880 *sample, u32 at, u32 from, u32 to, int step);

#endif

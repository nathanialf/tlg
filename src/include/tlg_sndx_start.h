/* src/include/tlg_sndx_start.h: what a part's voices are started with
 * (FUN_00ec8cf0, called by FUN_00ee6440). Every name here is derived. */
#ifndef TLG_SNDX_START_H
#define TLG_SNDX_START_H

#include "tlg_types.h"

struct SndxInstance05a8e008;
struct SndxPart00f0b5d0;

/* derived names: four words of a start, cleared as one before three of them are set
 * (0xee64f0; FUN_00ef6640 does the same with three, 0xef7033) */
struct StartLevels00ec8cf0 { /* derived name */
    u32 unknown0;
    u32 unknown4;
    u32 unknown8;
    u32 unknownc;
};

/* derived names: what a part is started with: 1 at +0x0 for an object of
 * the 3D audio port, the waveform type (+0x4), the slot at *ids (the list
 * its voice goes on), a count that must not be 0 (+0x10), the channels
 * (+0x14: the value FUN_00ec8cf0 sends to the voice, the count of voices
 * FUN_00ec62a0 asks of each pool) and the part's source (+0x30) */
struct Start00ec8cf0 { /* derived name */
    u32 unknown0;      /* +0x0 */
    u32 waveform;      /* +0x4 */
    const u32 *ids;    /* +0x8 */
    u32 count;         /* +0x10 */
    u32 channels;      /* +0x14 */
    s32 unknown18;
    StartLevels00ec8cf0 levels;   /* +0x1c */
    SndxInstance05a8e008 *source; /* +0x30: the part's */
};

int FUN_00ec8cf0(SndxPart00f0b5d0 *part, const Start00ec8cf0 *start); /* derived name */

#endif

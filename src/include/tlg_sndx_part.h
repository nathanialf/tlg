/* src/include/tlg_sndx_part.h: the part of a sound object that 0xf0b5d0
 * stops (game region, the sndx runtime at 0xec18b0 to 0xf15220;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_SNDX_PART_H
#define TLG_SNDX_PART_H

#include "tlg_types.h"

struct SndxVoice00f0b5d0; /* derived name */

/* derived names: its voices, two arrays of 16 at +0x0 and +0x80, and their
 * counts at +0x100 and +0x101 (0 for stopped; 0xef6570 stops it when
 * either is set, 0xf0b830 walks both arrays by them) */
struct SndxPart00f0b5d0 { /* derived name */
    SndxVoice00f0b5d0 *voices[16];
    SndxVoice00f0b5d0 *others[16]; /* +0x80 */
    u8 state;                      /* +0x100: the count of voices */
    u8 pending;                    /* +0x101: the count of others */
};

void FUN_00f0b5d0(SndxPart00f0b5d0 *part, int unknown1); /* derived name; not traced */

#endif

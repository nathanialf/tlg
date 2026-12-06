/* src/include/tlg_sndx_part.h: the part of a sound object that 0xf0b5d0
 * stops (game region, the sndx runtime at 0xec18b0 to 0xf15220;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_SNDX_PART_H
#define TLG_SNDX_PART_H

#include "tlg_types.h"

struct SndxVoice00f0b5d0; /* derived name */

/* derived names: its voice, its state (0 for stopped) at +0x100 and a flag
 * at +0x101 (0xef6570 stops it when either is set) */
struct SndxPart00f0b5d0 { /* derived name */
    SndxVoice00f0b5d0 *voice;
    u8 unknown8[0xf8];
    u8 state;     /* +0x100 */
    bool pending; /* +0x101 */
};

void FUN_00f0b5d0(SndxPart00f0b5d0 *part, int unknown1); /* derived name; not traced */

#endif

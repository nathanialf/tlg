/* src/include/tlg_sndx_part.h: the part of a sound object that 0xf0b5d0
 * stops and 0xecc880 gives its nodes back for (game region, the sndx runtime
 * at 0xec18b0 to 0xf15220; docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_SNDX_PART_H
#define TLG_SNDX_PART_H

#include "tlg_types.h"

struct SndxVoice00f0b5d0; /* derived name */
struct Sound00edca40;     /* derived name: what the part plays (FUN_00edca40 reads its settings) */

/* derived names: what the part was started for (FUN_00ec8cf0 stores the
 * start's), its id in the reports of FUN_00ecc880 and FUN_00ecc640 */
struct Source00ecc880 { /* derived name */
    u32 id;             /* +0x0: the report's "instanceHandle" */
};

/* derived names: its voices, two arrays of 16 at +0x0 and +0x80, and their
 * counts at +0x100 and +0x101 (0 for stopped; 0xef6570 stops it when
 * either is set, 0xf0b830 walks both arrays by them); the nodes it holds in
 * eight places at +0x140 */
struct SndxPart00f0b5d0 { /* derived name */
    SndxVoice00f0b5d0 *voices[16];
    SndxVoice00f0b5d0 *others[16]; /* +0x80 */
    u8 state;                      /* +0x100: the count of voices */
    u8 pending;                    /* +0x101: the count of others */
    u8 unknown102;
    u8 mode; /* +0x103: the mode it was last stopped with */
    u8 unknown104[0x10];
    u8 order[16];  /* +0x114: the others an event is sent to, by index (FUN_00ec6590) */
    u8 orderCount; /* +0x124: how many of them */
    u8 unknown125[0x3];
    Source00ecc880 *source;    /* +0x128: named in the report, -7 when there is none */
    Sound00edca40 *unknown130; /* +0x130: the trace's "$%p" */
    u64 stopped;               /* +0x138: the runtime's +0x17c0 when stopped with mode 1 */
    u8 held[8];                /* +0x140: set while the place holds a node */
};

void FUN_00f0b5d0(SndxPart00f0b5d0 *part, int mode); /* derived name */
/* derived name: the part's place gives its node back (leaf_00eccf50.cpp) */
void FUN_00ecc880(SndxPart00f0b5d0 *part, u32 place, u32 index);

#endif

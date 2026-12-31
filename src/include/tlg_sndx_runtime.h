/* src/include/tlg_sndx_runtime.h: the sound runtime's state, the 0x4d00-byte
 * object the pointer at 0x5a8dfa0 holds (game region, the sndx runtime at
 * 0xec18b0 to 0xf15220; docs/TARGETS.md), as its users read it: its
 * shutdown (FUN_00ec6090), the voice events (leaf_00ec6590.cpp,
 * FUN_00ecc780), the start (FUN_00ec8cf0), the busses (leaf_00eccf50.cpp,
 * leaf_00ebf620.cpp), the patch (FUN_00ed1140), the count (FUN_00ebf0f0) and
 * the list removal (FUN_00ee63b0). Every name here is derived. */
#ifndef TLG_SNDX_RUNTIME_H
#define TLG_SNDX_RUNTIME_H

#include "tlg_sndx_busnode00eccf50.h"
#include "tlg_sndx_ngs2.h"
#include "tlg_sndx_record05a8e170.h"
#include "tlg_types.h"

struct SndxChannel05a8dfa0; /* derived name: a channel voice's 0xa8-byte record */
struct Pool00ec8cf0;        /* derived name: FUN_00f0ba00's pool of voices */
struct Racks00ebf6b0;       /* derived name (tlg_sndx_racks00ebf6b0.h) */

/* derived names: a mutex at +0x10, three pools of voices from +0x20 (the AT9
 * voices, the channel voices with their 0xa8-byte records at +0x40, and a
 * third whose voices are in the rack at +0x80; FUN_00ec62a0 makes them), the NGS2 system at +0x60 and
 * its racks at +0x68 to +0x80, the 128 nodes of the buss tree at +0xa8 (each
 * node's +0x90 the first of the voices on that buss) */
struct SndxRuntime05a8dfa0 { /* derived name */
    u8 unknown0[0x10];
    Mutex05a8e170 mutex;              /* +0x10 */
    Pool00ec8cf0 *at9Pool;            /* +0x20: the pool of the AT9 voices */
    SndxChannel05a8dfa0 *at9Channels; /* +0x28: their records, 0xa8 bytes each (FUN_00f02670) */
    u32 at9Voices;                    /* +0x30: its count */
    u8 unknown34[0x4];
    Pool00ec8cf0 *channelPool;     /* +0x38: the pool of the channel voices */
    SndxChannel05a8dfa0 *channels; /* +0x40: their records, 0xa8 bytes each */
    u32 channelVoices;             /* +0x48: their count */
    u8 unknown4c[0x4];
    Pool00ec8cf0 *pool; /* +0x50: a third pool, its voices in the rack at +0x80 */
    u32 voices;         /* +0x58: its count */
    u8 unknown5c[0x4];
    Ngs2Handle00ecc780 *system;       /* +0x60 */
    Ngs2Handle00ecc780 *rack68;       /* +0x68: a rack whose voice 0 FUN_00ed1740 patches in */
    Ngs2Handle00ecc780 *rack70;       /* +0x70: the rack whose voice 0 takes it */
    Ngs2Handle00ecc780 *voiceRack;    /* +0x78: the channel voices' rack */
    Ngs2Handle00ecc780 *submixerRack; /* +0x80: the submixer voices' rack (made last) */
    u8 unknown88[0x8];
    u32 count90; /* +0x90: rack68's voices from 1 on, the first group */
    u32 count94; /* +0x94: the second group, after the first */
    u8 unknown98[0x10];
    Node00eccf50 nodes[128]; /* +0xa8: node 0 is not given out */
    Racks00ebf6b0 *group;    /* +0x4ca8: the first slot's racks and entries (FUN_00ecccc0) */
    u64 unknown4cb0;         /* +0x4cb0: counted by FUN_00f02670's voice loop */
    u8 unknown4cb8[0x30];
    void (*hook4ce8)(); /* +0x4ce8: FUN_00ec3870 or none */
    u8 unknown4cf0[0x10];
};

static_assert(sizeof(SndxRuntime05a8dfa0) == 0x4d00, "FUN_00ec6090's clear");

extern SndxRuntime05a8dfa0 *D_5a8dfa0;

/* derived name: node `node` of the runtime without levels and without children, every level 1
 * (0xec0b36 in FUN_00ec09f0, 0xec1ec1 in FUN_00ec18b0) */
static inline void sndxClearLevels(u32 node) /* derived name */
{
    D_5a8dfa0->nodes[node].levelCount = 0;
    for (int i = 0; i < 8; ++i) {
        D_5a8dfa0->nodes[node].levels[i] = 1.0f;
        D_5a8dfa0->nodes[node].children[i] = 0;
    }
}

#endif

/* src/include/tlg_sndx_voice.h: a voice of the sndx runtime (game region,
 * 0xec18b0 to 0xf15220; docs/TARGETS.md), as the units that take, stop and
 * list voices read it: 0xf0b5d0 releases it, 0xec8cf0 takes it, 0xec6590
 * sends it events, 0xeccf50 finds it by its index, 0xed1140 tests its
 * object, 0xee63b0 walks the lists of +0xa8 and +0xb0. Every name here is
 * derived. */
#ifndef TLG_SNDX_VOICE_H
#define TLG_SNDX_VOICE_H

#include "tlg_sndx_part.h"
#include "tlg_types.h"

/* derived names: what a voice's +0x10 points to: a function at +0x20 called
 * with the voice and the mode of a stop (2 from FUN_00ec8cf0) */
struct VoiceOps00f0b830 { /* derived name */
    u8 unknown0[0x20];
    void (*unknown20)(SndxVoice00f0b5d0 *voice, int unknown1); /* +0x20 */
};

/* derived names: what every voice begins with, and all a channel voice is:
 * the runtime's records at +0x28 and +0x40 are these, 0xa8 bytes apart
 * (base 0xed1186: imul 0xa8), the part's voices begin with one (FUN_00ebf0f0
 * reads a part's +0x80 voice as one); its index in the voice rack at +0x8 */
struct SndxChannel05a8dfa0 { /* derived name */
    SndxPart00f0b5d0 *owner; /* +0x0: the part that has it, stopped when another takes it */
    u16 index;               /* +0x8: its place in the rack */
    u8 unknowna[0x6];
    const VoiceOps00f0b830 *ops; /* +0x10 */
    u32 groups;                  /* +0x18: the groups it is kept for, 0 for any (FUN_00f0c5f0) */
    /* +0x1c: 1 when taken, 2 playing (its function at +0x20 of the ops
     * called on a stop), 0x10 playing (FUN_00f02670), 0x20 paused, 0x80
     * released, 0x100 finished */
    u32 flags;
    u8 state;     /* +0x20: 0 free, 2 not to be taken (FUN_00f0c5f0) */
    u8 unknown21; /* +0x21: +0x22 when taken */
    u8 unknown22; /* +0x22 */
    u8 unknown23;
    s16 priority;  /* +0x24: +0x26 when taken; negative, never taken (FUN_00f0c5f0) */
    s16 unknown26; /* +0x26 */
    u32 unknown28; /* +0x28: +0x2c when taken */
    u32 unknown2c; /* +0x2c */
    u32 age;       /* +0x30: 0 when taken; the oldest of a priority is taken first */
    u8 unknown34[0x4];
    u64 decoded[2]; /* +0x38: the samples and the bytes its NGS2 state decoded, 0 when taken */
    u32 waveform;   /* +0x48: the start's waveform type (FUN_00ec62a0) */
    u8 unknown4c[0x20];
    f32 unknown6c; /* +0x6c: the gain of its 3D audio object (FUN_00ecc9a0) */
    f32 level;     /* +0x70: the level its places are patched with (FUN_00ed1140) */
    u8 unknown74[0x10];
    f32 unknown84;   /* +0x84: its object's spread, in turns (FUN_00ecc9a0) */
    f32 position[3]; /* +0x88: its object's position (FUN_00ecc9a0) */
    u8 unknown94[0x4];
    f32 peak;     /* +0x98: the NGS2 state's peak height (FUN_00f02670), 0 when taken */
    f32 envelope; /* +0x9c: its envelope height */
    u32 object;   /* +0xa0: its 3D audio object (sceAudio3dObjectReserve), -1 when it has none */
    u8 unknowna4[4];
};

static_assert(sizeof(SndxChannel05a8dfa0) == 0xa8, "the runtime's records, 0xa8 bytes apart");

/* derived names: a voice that is listed on a buss: the list it is on at
 * +0xa8, the next on that list at +0xb0 */
struct SndxVoice00f0b5d0 : SndxChannel05a8dfa0 { /* derived name */
    u32 slot;                                    /* +0xa8: the list it is on, 0 for none */
    u8 unknownac[4];
    SndxVoice00f0b5d0 *next; /* +0xb0 */
};

/* derived names: a pool of voices (the runtime's +0x20, +0x38 and +0x50):
 * its voices from the address at +0x8, `stride` bytes apart, where the
 * search for a free one starts (FUN_00f0c5f0) and the groups it keeps
 * voices for */
struct Pool00ec8cf0 { /* derived name */

    /* the voice at `index` (FUN_00f0c5f0, FUN_00f02670) */
    SndxVoice00f0b5d0 *voice(u32 index) const
    {
        return reinterpret_cast<SndxVoice00f0b5d0 *>(index * stride + voices);
    }

    u8 unknown0[0x8];
    u64 voices; /* +0x8: the first voice's address */
    u64 stride; /* +0x10: the bytes of one voice */
    u8 unknown18[0x4];
    u32 cursor; /* +0x1c: where the search for a free voice starts */
    u8 unknown20[0xc];
    u32 groups; /* +0x2c: the groups it keeps voices for */
};

#endif

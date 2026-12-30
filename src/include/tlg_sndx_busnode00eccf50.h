/* src/include/tlg_sndx_busnode00eccf50.h: a node of the sound runtime's tree
 * of busses and its submixer voice (game region, the sndx runtime at 0xec18b0
 * to 0xf15220; docs/TARGETS.md), the runtime's 128 nodes at +0xa8 (the
 * pointer at 0x5a8dfa0), as FUN_00eccf50 and FUN_00ec09f0 read them. Every
 * name here is derived. */
#ifndef TLG_SNDX_BUSNODE00ECCF50_H
#define TLG_SNDX_BUSNODE00ECCF50_H

#include "tlg_sndx_ngs2.h"
#include "tlg_types.h"

struct SndxVoice00f0b5d0; /* derived name */

/* derived names: a node of a tree of eight children, counted at +0x4c */
struct Node00eccf50 { /* derived name */
    u32 id;           /* +0x0: the report's "bussId" */
    u8 unknown4[0x4];
    Ngs2Handle00ecc780 *voice; /* +0x8: the voice FUN_00ecd060 patches to, when it has one */
    Ngs2Handle00ecc780 *rack;  /* +0x10: a rack whose voice 0 FUN_00ecccc0 gives the levels */
    u8 unknown18;              /* +0x18: set once the group's voices were sent event 0 */
    u8 unknown19;              /* +0x19 */
    u8 unknown1a;
    u8 levelCount;   /* +0x1b: the levels at +0x28 */
    float unknown1c; /* +0x1c: a patch's +0x50 in thousandths (0xec2a15) */
    float unknown20; /* +0x20: its +0x54 (0xec2a2e) */
    u32 unknown24;   /* +0x24: cleared by FUN_00ecccc0 */
    float levels[8]; /* +0x28: each sent to the rack's voice 0 as the block of id 2 */
    /* +0x48; volatile: the count of its users, which other threads change
     * (FUN_00ecc880 reads it again for its report after the test: 0xecc908,
     * 0xecc920) */
    volatile s32 users;
    /* +0x4c; volatile: the count other threads change (FUN_00ed1880 reads
     * it again for its report after the test: 0xed1971, 0xed1976) */
    volatile s32 references;
    Node00eccf50 *children[8]; /* +0x50 */
    /* +0x90: the first of the voices on this buss, in the rack at the
     * runtime's +0x80, each the next's link at its +0xb0 (FUN_00ec8cf0,
     * FUN_00ee63b0); its submixer's voice (FUN_00eccf50) */
    SndxVoice00f0b5d0 *voices;

    /* derived name: the node without a voice, a rack or references (0xec0b10 in FUN_00ec09f0,
     * 0xec1e9b in FUN_00ec18b0). The count is changed by `lock cmpxchg` (0xed1965) and emptied by
     * an ordered store: the runtime's pointer is read again behind it (0xec0b2f, 0xec1eba) */
    void reset()
    {
        id = 0;
        voice = 0;
        rack = 0;
        __atomic_store_n(&references, 0, __ATOMIC_RELEASE);
    }

    /* derived name: no levels and no children, every level 1; the runtime is read again ahead of
     * it (0xec0b2f in FUN_00ec09f0, 0xec1eba in FUN_00ec18b0) */
    void clearLevels()
    {
        levelCount = 0;
        for (int i = 0; i < 8; ++i) {
            children[i] = 0;
            levels[i] = 1.0f;
        }
    }
};

static_assert(sizeof(Node00eccf50) == 0x98, "FUN_00ec09f0's stride");

#endif

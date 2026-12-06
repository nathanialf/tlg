/* src/include/tlg_sndx_settings05a8e0e0.h: the sound runtime's block at
 * 0x5a8e0e0 (game region, the sndx runtime at 0xec18b0 to 0xf15220;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_SNDX_SETTINGS05A8E0E0_H
#define TLG_SNDX_SETTINGS05A8E0E0_H

#include "tlg_sce_kernel.h"
#include "tlg_types.h"

/* derived name: a queued request, 40 bytes (FUN_00f02560's `lea rax, [rax +
 * rax*4]` over 8) */
struct Request00f02560 { /* derived name */
    void *target;
    int kind;
    void *unknown10;
    void *unknown18;
    void *unknown20;
};

/* derived name: a link of a ring, the ring's head one of them; a link alone
 * points at itself */
struct Link05a8e0e0 { /* derived name */
    Link05a8e0e0 *next;
    Link05a8e0e0 *prev; /* +0x8 */
};

struct Settings05a8e0e0 { /* derived name */
    s32 lock; /* +0x0: a spin lock, held while a slot of a pool is given back (FUN_00f004c0) */
    u8 unknown4[0x90];
    /* +0x94: a count of readers (tlg_sndx_lock.h), one given back by
     * FUN_00f02010 after the slot is on the free ring */
    s32 readers94;
    SceKernelEventFlag requestsQueued; /* +0x98: set (bit 1) after a request is queued */
    u8 unknownA0[0x60];
    Request00f02560 *requests; /* +0x100: a ring */
    u32 requestCapacity;       /* +0x108 */
    u32 nextRequest;           /* +0x10c: the slot the next request takes */
    u8 unknown110[0x4];
    s32 requestCount; /* +0x114: raised by an exchange loop */
    s32 freeLock;     /* +0x118: a spin lock held while the free ring changes */
    u8 unknown11c[0x24];
    Link05a8e0e0 freeRing; /* +0x140: the ring FUN_00f02010 puts a slot on, after its head */
    u8 unknown150[0x10];
    u32 markRingSize; /* +0x160: the size of a stream's ring of marks (FUN_00f00950) */
    u32 ringSize;     /* +0x164: the size of a player's ring (FUN_00f01a70) */
    u8 unknown168[0x30];
    s32 unknown198; /* +0x198: FUN_00f01930 closes a stream's block early only when set */
};

extern Settings05a8e0e0 *D_5a8e0e0;

#endif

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

struct Settings05a8e0e0 { /* derived name */
    s32 lock; /* +0x0: a spin lock, held while a slot of a pool is given back (FUN_00f004c0) */
    u8 unknown4[0x94];
    SceKernelEventFlag requestsQueued; /* +0x98: set (bit 1) after a request is queued */
    u8 unknownA0[0x60];
    Request00f02560 *requests; /* +0x100: a ring */
    u32 requestCapacity;       /* +0x108 */
    u32 nextRequest;           /* +0x10c: the slot the next request takes */
    u8 unknown110[0x4];
    s32 requestCount; /* +0x114: raised by an exchange loop */
    u8 unknown118[0x4c];
    u32 ringSize; /* +0x164: the size of a player's ring (FUN_00f01a70) */
    u8 unknown168[0x30];
    s32 unknown198; /* +0x198: FUN_00f01930 closes a stream's block early only when set */
};

extern Settings05a8e0e0 *D_5a8e0e0;

#endif

/* src/include/tlg_sndx_settings05a8e0e0.h: the sound runtime's block at
 * 0x5a8e0e0 (game region, the sndx runtime at 0xec18b0 to 0xf15220;
 * docs/TARGETS.md). Every name here is derived. */
#ifndef TLG_SNDX_SETTINGS05A8E0E0_H
#define TLG_SNDX_SETTINGS05A8E0E0_H

#include "tlg_sce_kernel.h"
#include "tlg_sndx_thread.h"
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
 * points at itself. Its third word is what the link belongs to, null in a
 * ring's head: FUN_00f021a0 takes the free ring's last slot as `[[ring+8]+0x10]`
 * (0xf022b8) and finds none when that is null */
struct Link05a8e0e0 { /* derived name */
    Link05a8e0e0 *next;
    Link05a8e0e0 *prev; /* +0x8 */
    void *owner;        /* +0x10; derived name */
};

/* derived name: a link taken off its ring, alone again; one alone is left */
inline void ringRemove(Link05a8e0e0 *link) /* derived name */
{
    Link05a8e0e0 *next = link->next;
    if (next != link) {
        next->prev = link->prev;
        link->prev->next = next;
        link->prev = link;
        link->next = link;
    }
}

/* derived name: a link put in a ring, after its head */
inline void ringInsert(Link05a8e0e0 *ring, Link05a8e0e0 *link) /* derived name */
{
    link->next = ring->next;
    link->prev = ring;
    link->next->prev = link;
    link->prev->next = link;
}

struct Settings05a8e0e0 { /* derived name */
    s32 lock; /* +0x0: a spin lock, held while a slot of a pool is given back (FUN_00f004c0) */
    u8 unknown4[0x4];
    Link05a8e0e0 poolRing; /* +0x8: the pools of slots, walked from the last (FUN_00ef6640) */
    u8 unknown20[0x34];
    s32 streamLock; /* +0x54: a spin lock held while the stream ring changes (FUN_00f00600) */
    u8 unknown58[0x18];
    Link05a8e0e0 streamRing; /* +0x70: a stream given back goes after its head (FUN_00f00600) */
    u8 unknown88[0xc];
    /* +0x94: a count of readers (tlg_sndx_lock.h), one given back by
     * FUN_00f02010 after the slot is on the free ring */
    s32 readers94;
    SceKernelEventFlag requestsQueued; /* +0x98: set (bit 1) after a request is queued */
    u8 unknownA0[0x10];
    Thread05a8e0f8 worker; /* +0xb0: the thread that serves the requests (FUN_00f00fd0 stops it) */
    Request00f02560 *requests; /* +0x100: a ring */
    u32 requestCapacity;       /* +0x108 */
    u32 nextRequest;           /* +0x10c: the slot the next request takes */
    u32 currentRequest;        /* +0x110: the slot of the next request served (FUN_00f01e00) */
    s32 requestCount;          /* +0x114: raised by an exchange loop */
    s32 freeLock;              /* +0x118: a spin lock held while the free ring changes */
    u8 unknown11c[0xc];
    /* +0x128: the ring a slot FUN_00f021a0 hands out goes on, after its head */
    Link05a8e0e0 usedRing; /* derived name */
    Link05a8e0e0 freeRing; /* +0x140: the ring FUN_00f02010 puts a slot on, after its head */
    u8 unknown158[0x8];
    u32 markRingSize; /* +0x160: the size of a stream's ring of marks (FUN_00f00950) */
    u32 ringSize;     /* +0x164: the size of a player's ring (FUN_00f01a70) */
    /* +0x168 to +0x178: the callbacks the request thread (FUN_00f01e00) runs
     * for a request of kind 0, 1 and 2, each with the owner's id (-1 with
     * none) and the target's two words, the first and the third returning
     * the target's result */
    int (*request0)(int id, void *unknown28, u64 *unknown30);                           /* +0x168 */
    void (*request1)(int id, void *unknown28, u64 unknown30);                           /* +0x170 */
    int (*request2)(int id, void *unknown28, u64 unknown30, void *a, void *b, void *c); /* +0x178 */
    u8 unknown180[0x18];
    s32 unknown198; /* +0x198: FUN_00f01930 closes a stream's block early only when set */
};

extern Settings05a8e0e0 *D_5a8e0e0;

/* derived names: the runtime file's error report (leaf_00f01190.cpp): `code`
 * handed back */
int FUN_00f01190(int code, int, int line, const char *format, ...);

/* derived name: the request thread stopped and the runtime's request block
 * closed (leaf_00f00fd0.cpp): 0, or the report's code when the block is busy */
int FUN_00f00fd0();

#endif

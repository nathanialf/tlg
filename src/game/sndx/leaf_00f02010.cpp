/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_lock.h"
#include "tlg_sndx_settings05a8e0e0.h"
#include "tlg_sndx_thread.h"
#include "tlg_types.h"

/* derived names: the owner a holder names, its id first */
struct Owner00f01e00 { /* derived name */
    int id;
};

/* derived names: what a slot holds at +0x20, its owner at +0x8 and its count
 * of readers at +0x14 */
struct Holder00f02010 { /* derived name */
    u8 unknown0[0x8];
    Owner00f01e00 *owner; /* +0x8 */
    u8 unknown10[0x4];
    s32 readers; /* +0x14 */
};

/* derived names: a slot of the runtime's pool, its link first; the target
 * of a request (FUN_00f02560), its result at +0x18 */
struct Slot00f02010 { /* derived name */
    Link05a8e0e0 link;
    u8 unknown10[0x8];
    int result;             /* +0x18 */
    Holder00f02010 *holder; /* +0x20 */
    void *unknown28;        /* +0x28 */
    u64 unknown30;          /* +0x30 */
};

/* derived name: a link taken off its ring, alone again; one alone is left */
static inline void ringRemove(Link05a8e0e0 *link) /* derived name */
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
static inline void ringInsert(Link05a8e0e0 *ring, Link05a8e0e0 *link) /* derived name */
{
    link->next = ring->next;
    link->prev = ring;
    link->next->prev = link;
    link->prev->next = link;
}

/* derived name: a slot given back (callers FUN_00f01e00 and FUN_00f021a0):
 * its holder's reader let go, the slot moved onto the runtime's free ring
 * under the ring's lock, and the runtime's reader let go */
void FUN_00f02010(Slot00f02010 *slot) /* derived name */
{
    if (Holder00f02010 *holder = slot->holder)
        sndxReadUnlock(&holder->readers);
    sndxSpinLock(&D_5a8e0e0->freeLock);
    ringRemove(&slot->link);
    Settings05a8e0e0 *settings = D_5a8e0e0;
    ringInsert(&settings->freeRing, &slot->link);
    sndxSpinUnlock(&settings->freeLock);
    sndxReadUnlock(&settings->readers94);
}

/* derived name: the request thread's body: until the thread is told to
 * quit, it waits for the runtime's flag of queued requests, then serves
 * every queued request in turn through the runtime's callback for its kind
 * (a slot of kind 1 given back after its callback; -65 without a callback
 * of kind 2), each request's place given back by an exchange loop */
// NONMATCHING: single-unit 90/123, 494 bytes against 510: every block is the base's but the kind's dispatch: the
// base tests 2 (je), then 1 (jne, case 1 falling through), then 0 last (`test ecx, ecx; jne`), the build 0, 1, 2
// (the if chain becomes one switch; SelectionDAGBuilder lowerWorkItem orders three clusters by weight, equal
// here, so by value); the case bodies' places and the padding follow (round 1138B)
// a switch with its cases written 2, 1, 0 compiles to the same 90/123 (round 1144B)
int FUN_00f01e00(Thread05a8e0f8 *thread) /* derived name */
{
    /* volatile: the count FUN_00f02560 raises, as read (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the value to exchange it for (see above) */
    volatile s32 next;
    while (!thread->quit) {
        sceKernelWaitEventFlag(D_5a8e0e0->requestsQueued, 1, 0x11, 0, 0);
        while (D_5a8e0e0->requestCount != 0) {
            const Request00f02560 &request = D_5a8e0e0->requests[D_5a8e0e0->currentRequest];
            Slot00f02010 *slot = static_cast<Slot00f02010 *>(request.target);
            if (request.kind == 2) {
                if (D_5a8e0e0->request2) {
                    const int id = slot->holder ? slot->holder->owner->id : -1;
                    slot->result =
                        D_5a8e0e0->request2(id, slot->unknown28, slot->unknown30, request.unknown10,
                                            request.unknown18, request.unknown20);
                } else {
                    slot->result = -65;
                }
            } else if (request.kind == 1) {
                if (D_5a8e0e0->request1) {
                    const int id = slot->holder ? slot->holder->owner->id : -1;
                    D_5a8e0e0->request1(id, slot->unknown28, slot->unknown30);
                }
                FUN_00f02010(slot);
            } else if (request.kind == 0) {
                if (D_5a8e0e0->request0) {
                    const int id = slot->holder ? slot->holder->owner->id : -1;
                    slot->result = D_5a8e0e0->request0(id, slot->unknown28, &slot->unknown30);
                } else {
                    slot->result = 0;
                }
            }
            Settings05a8e0e0 *settings = D_5a8e0e0;
            settings->currentRequest = (settings->currentRequest + 1) % settings->requestCapacity;
            s32 *count = &settings->requestCount;
            do {
                current = *count;
                next = current - 1;
            } while (sndxCompareAndSwap(count, current, next) != current);
        }
    }
    return 0;
}

/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_block05a8e0d8.h"
#include "tlg_sndx_lock.h"
#include "tlg_sndx_settings05a8e0e0.h"
#include "tlg_sndx_thread.h"
#include "tlg_types.h"

/* derived names: a slot of the runtime's pool, its link first; the target
 * of a request (FUN_00f02560), its result at +0x18 */
struct Slot00f02010 { /* derived name */
    Link05a8e0e0 link;
    int result; /* +0x18 */
    /* +0x20: the resource's object it was handed out for (FUN_00efab60's,
     * FUN_00f021a0), its entry's id what the callbacks are given */
    Object00efb0a0 *holder;
    void *unknown28; /* +0x28 */
    u64 unknown30;   /* +0x30 */
};

/* derived name: a slot given back (callers FUN_00f01e00 and FUN_00f021a0):
 * its holder's reader let go, the slot moved onto the runtime's free ring
 * under the ring's lock, and the runtime's reader let go */
void FUN_00f02010(Slot00f02010 *slot) /* derived name */
{
    sndxObjectRelease(slot->holder);
    sndxSpinLock(&D_5a8e0e0->freeLock);
    ringRemove(&slot->link);
    Settings05a8e0e0 *settings = D_5a8e0e0;
    ringInsert(&settings->freeRing, &slot->link);
    sndxSpinUnlock(&settings->freeLock);
    sndxReadUnlock(&settings->readers94);
}

int FUN_00efab60(u32 id, Object00efb0a0 **object);                   /* derived name */
int FUN_00f02560(void *target, int kind, void *a, void *b, void *c); /* derived name */

/* derived name: a slot handed out (an entry of the runtime's table at
 * 0x16bec78): with the runtime's reader taken (-3 while it is closed), the
 * free ring's last slot taken off under the ring's lock (-4 with none), the
 * object of the resource `id` names given to it when `id` is not negative,
 * its words set and the slot put on the ring of slots handed out; then a
 * request of kind 0 queued for it, and the slot written to `out` (-1 there
 * until then). On a failure the object and the reader are let go and a slot
 * already taken is given back */
// NONMATCHING: 895 bytes for 874 single-unit (round 1878S, three compiles): the frame (holder at
// -0x40 before the loop's two words), the rings, the locks and the queued request are the base's.
// Left: (1) the read loop's head loads D_5a8e0e0 again on each pass where the base reuses the
// pointer the exchange loaded (rbx from 0xf0220e at the head 0xf021f0); (2) the slot's null test
// after the free ring's unlock: the build threads it, a second copy of the unlock loop with -4
// for the null slot, where the base sets -4 and tests the slot once after the shared unlock
// (0xf0230b); (3) the request's result kept in r15 beside a zero in ebx, the base's in ebx and
// zeroed after the test (0xf024cf)
int FUN_00f021a0(int id, void *unknown28, Slot00f02010 **out) /* derived name */
{
    Object00efb0a0 *holder = 0;
    /* volatile: the count other threads change, as read (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the value to exchange it for (see above) */
    volatile s32 next;
    Slot00f02010 *slot = 0;
    Settings05a8e0e0 *settings;
    Link05a8e0e0 *ring;
    int result;
    *out = reinterpret_cast<Slot00f02010 *>(-1);
    do {
        const s32 count = D_5a8e0e0->readers94;
        current = count;
        result = -3;
        if (count < 0)
            goto done;
        next = current + 1;
    } while (sndxCompareAndSwap(&D_5a8e0e0->readers94, current, next) != current);
    sndxSpinLock(&D_5a8e0e0->freeLock);
    settings = D_5a8e0e0;
    slot = static_cast<Slot00f02010 *>(settings->freeRing.prev->owner);
    if (slot)
        ringRemove(&slot->link);
    sndxSpinUnlock(&settings->freeLock);
    result = -4;
    if (!slot)
        goto failed;
    if (id >= 0) {
        result = FUN_00efab60(id, &holder);
        if (result < 0)
            goto failed;
    }
    slot->holder = holder;
    slot->unknown28 = unknown28;
    slot->unknown30 = ~0ull;
    slot->result = 0;
    sndxSpinLock(&D_5a8e0e0->freeLock);
    settings = D_5a8e0e0;
    ring = &settings->usedRing;
    ringRemove(&slot->link);
    ringInsert(ring, &slot->link);
    sndxSpinUnlock(&settings->freeLock);
    result = 0;
    goto done;
failed:
    sndxObjectRelease(holder);
    sndxReadUnlock(&D_5a8e0e0->readers94);
    slot = 0;
done:
    if (result >= 0)
        result = FUN_00f02560(slot, 0, 0, 0, 0);
    if (result >= 0) {
        result = 0;
        *out = slot;
    } else if (slot) {
        FUN_00f02010(slot);
    }
    return result;
}

/* derived name: the request thread's body: until the thread is told to
 * quit, it waits for the runtime's flag of queued requests, then serves
 * every queued request in turn through the runtime's callback for its kind
 * (a slot of kind 1 given back after its callback; -65 without a callback
 * of kind 2), each request's place given back by an exchange loop */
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
            if (request.kind == 0) {
                if (D_5a8e0e0->request0) {
                    const int id = slot->holder ? slot->holder->handle->id : -1;
                    slot->result = D_5a8e0e0->request0(id, slot->unknown28, &slot->unknown30);
                } else {
                    slot->result = 0;
                }
            } else if (request.kind == 1) {
                if (D_5a8e0e0->request1) {
                    const int id = slot->holder ? slot->holder->handle->id : -1;
                    D_5a8e0e0->request1(id, slot->unknown28, slot->unknown30);
                }
                FUN_00f02010(slot);
            } else if (request.kind == 2) {
                if (D_5a8e0e0->request2) {
                    const int id = slot->holder ? slot->holder->handle->id : -1;
                    slot->result =
                        D_5a8e0e0->request2(id, slot->unknown28, slot->unknown30, request.unknown10,
                                            request.unknown18, request.unknown20);
                } else {
                    slot->result = -65;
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

/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_lock.h"
#include "tlg_sndx_settings05a8e0e0.h"
#include "tlg_types.h"

/* derived name: what a request is queued for; it is marked queued at +0x18 */
struct Target00f02560 { /* derived name */
    u8 unknown0[0x18];
    int queued; /* +0x18 */
};

/* derived name: queues a request (the target, its kind and three words) in
 * the runtime's ring while the count is below the ring's capacity, marks
 * the target, steps the next slot, raises the count by an exchange loop and
 * sets the event flag; -67 when the ring is full, else 0 (callers
 * FUN_00f02510 and FUN_00f02530) */
int FUN_00f02560(void *target, int kind, void *a, void *b, void *c) /* derived name */
{
    /* volatile: the count the thread that takes the requests lowers, as read
     * (the frame slots at rbp-0x1c and rbp-0x20, as tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the value to exchange it for (see above) */
    volatile s32 next;
    if (D_5a8e0e0->requestCapacity <= D_5a8e0e0->requestCount)
        return -67;
    Request00f02560 *request = &D_5a8e0e0->requests[D_5a8e0e0->nextRequest];
    request->target = target;
    request->kind = kind;
    request->unknown10 = a;
    request->unknown18 = b;
    request->unknown20 = c;
    static_cast<Target00f02560 *>(target)->queued = 1;
    Settings05a8e0e0 *settings = D_5a8e0e0;
    settings->nextRequest = (settings->nextRequest + 1) % settings->requestCapacity;
    s32 *count = &settings->requestCount;
    do {
        current = *count;
        next = current + 1;
    } while (sndxCompareAndSwap(count, current, next) != current);
    sceKernelSetEventFlag(D_5a8e0e0->requestsQueued, 1);
    return 0;
}

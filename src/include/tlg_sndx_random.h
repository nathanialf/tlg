/* src/include/tlg_sndx_random.h: the sound runtime's random step (game
 * region, the sndx runtime at 0xec18b0 to 0xf15220; docs/TARGETS.md). Every
 * name here is derived. */
#ifndef TLG_SNDX_RANDOM_H
#define TLG_SNDX_RANDOM_H

#include "tlg_types.h"
#include "tlg_sndx_lock.h"
#include "tlg_sndx_record05a8e170.h"

/* derived name: the runtime's next random number: its seed stepped
 * (x * 1664525 + 1) by an exchange loop. The value read and the one written
 * are volatile as in sndxStepCallers: the seed is stepped by every thread
 * that draws, and each site keeps both in the frame (0xede3f2, 0xede3fe) */
static inline u32 sndxRandom() /* derived name */
{
    s32 *seed = &D_5a8e170->seed;
    /* volatile: the seed other threads step, as read (see above) */
    volatile s32 current;
    /* volatile: the value to exchange it for (see above) */
    volatile s32 next;
    do {
        current = *seed;
        next = current * 1664525 + 1;
    } while (sndxCompareAndSwap(seed, current, next) != current);
    return next;
}

#endif

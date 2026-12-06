/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_sndx_lock.h"
#include "tlg_sndx_trace.h"
#include "tlg_types.h"

/* derived name: the game's frame state (tlg_game_speed.h), here only the
 * frame's time step at +0x190 */
struct Object05938c40 { /* derived name */
    u8 unknown0[0x190];
    float step; /* +0x190 */ /* derived name */
};

extern Object05938c40 *D_5938c40;

int FUN_00f02670(float step); /* derived name */

static const u32 kTraceSystem = 0x200; /* derived name: the update's trace bit */

/* volatile: no code of the executable stores to it (as leaf_00ed7980.cpp's D_5a8e0c4) */
extern volatile s32 D_5a8e0b8; /* derived name */

extern const char D_15c444a[]; /* "sceSndxUpdate" */
extern const char D_15c4458[]; /* "F" */

/* derived name: the runtime advanced by `step` under the API lock (-3 when
 * the runtime is not running, or stopped while it ran) */
static inline int sndxUpdateLocked(float step) /* derived name */
{
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 current;
    /* volatile: the API lock's slots (tlg_sndx_lock.h) */
    volatile s32 next;
    if (sndxEnter(current, next) != 0)
        return -3;
    const int result = FUN_00f02670(step);
    if (sndxLeave(current, next) != 0)
        return -3;
    return result;
}

/* sceSndxUpdate (the name it traces): the runtime advanced by the frame's
 * time step */
void FUN_00ebdda0() /* derived name */
{
    const float step = D_5938c40->step;
    const int result = sndxUpdateLocked(step);
    if ((D_179efa0 & kTraceSystem) || D_5a8e0b8 != 0)
        FUN_00ef9ba0(0, kTraceSystem, __builtin_return_address(1), result, D_15c444a, D_15c4458,
                     step);
}

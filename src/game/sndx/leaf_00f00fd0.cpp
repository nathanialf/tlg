/* src/game/sndx/: functions inside the sndx sound runtime (0xec18b0 to 0xf15220; its assert strings name sndx_buss_fx.c, sndx_player_sequence.c and sndx_audioout_orbis.c), built without -ffast-math (config/flags.base.txt); matched before their translation unit is known. */
#include "tlg_game_memory.h"
#include "tlg_sndx_lock.h"
#include "tlg_sndx_settings05a8e0e0.h"
#include "tlg_types.h"

extern const char D_15c40b8[]; /* the message of line 1102 */
extern const char D_15c42bf[]; /* the message of line 1104 */

/* derived names: the request block closed (FUN_00f00480 before it frees the
 * block): its count of readers taken from 0 to -3, the request thread asked
 * to quit, woken and stopped, the event flag deleted and cleared, and the
 * count left at -1. A count that was not 0: -1 (closed already) gives 0, -2
 * and -3 are reported (lines 1102 and 1104), anything else gives -1. */
int FUN_00f00fd0()
{
    /* volatile: the count as the exchange found it, kept in the frame and
     * read again for the cases (tlg_sndx_lock.h's API slots) */
    volatile s32 state;
    const s32 found = sndxCompareAndSwap(&D_5a8e0e0->readers94, 0, -3);
    state = found;
    if (found != 0) {
        switch (state) {
        case -2:
            return FUN_00f01190(-6, 0, 1102, D_15c40b8);
        case -3:
            return FUN_00f01190(-6, 0, 1104, D_15c42bf);
        case -1:
            return 0;
        }
        return -1;
    }
    D_5a8e0e0->worker.quit = 1;
    sceKernelSetEventFlag(D_5a8e0e0->requestsQueued, 1);
    D_5a8e0e0->worker.stop();
    SceKernelEventFlag *flag = &D_5a8e0e0->requestsQueued;
    sceKernelDeleteEventFlag(*flag);
    clearMemory(flag, sizeof(*flag));
    sndxCompareAndSwap(&D_5a8e0e0->readers94, -3, -1);
    return 0;
}

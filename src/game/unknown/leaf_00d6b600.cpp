/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c81c0.h"
#include "tlg_game_creation.h"

/* derived name: a short wait (Lock059458a4::lock's: a 100000 ns timer on the
 * thread's queue and a wait for its event, or a sleep of one microsecond),
 * with the timeout set before the time (`mov dword [rbp-0x44], 1` before
 * the time's copy at 0xd6b690, where leaf_00d687e0.cpp's waitBriefly copies
 * the time first) */
static inline void pause() /* derived name */
{
    SceKernelTimespec time;
    SceKernelUseconds timeout = 1;
    time.tv_sec = 0;
    time.tv_nsec = 100000;
    SceKernelEqueue queue = D_16dc0a8;
    if (sceKernelAddHRTimerEvent(queue, 0, &time, 0) == 0) {
        SceKernelEvent event;
        int count = 0;
        sceKernelWaitEqueue(queue, &event, 1, &count, &timeout);
    } else {
        sceKernelUsleep(1);
    }
}

void Object016c81c0::enter()
{
    mode = 3;
    D_16dc0b8 = this;
    if (!(flags84 & 2))
        return;
    if (mode == 3) {
        while (waiter.count > 1)
            pause();
    } else {
        FUN_013baf50(&waiter);
    }
}

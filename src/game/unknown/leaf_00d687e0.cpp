/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c81c0.h"
#include "tlg_game_creation.h"
#include "tlg_game_debug_task.h"

/* derived name: a short wait while another thread holds on: a 100000 ns
 * timer on the thread's queue and a wait for its event, or, where the timer
 * cannot be armed, a sleep of one microsecond (Lock059458a4::lock's wait) */
static inline void waitBriefly() /* derived name */
{
    SceKernelTimespec time;
    time.tv_sec = 0;
    time.tv_nsec = 100000;
    SceKernelUseconds timeout = 1;
    SceKernelEqueue queue = D_16dc0a8;
    if (sceKernelAddHRTimerEvent(queue, 0, &time, 0) == 0) {
        SceKernelEvent event;
        int count = 0;
        sceKernelWaitEqueue(queue, &event, 1, &count, &timeout);
    } else {
        sceKernelUsleep(1);
    }
}

/* 0xd687e0: in mode 3 a spin until one count is left, else the wait for the
 * count to reach zero (FUN_013baf50); then the members released last first,
 * the waiter's condition variable and mutex among them (its destructor;
 * render/ps4/util's reports, lines 119 and 126), and the base's destructor
 * in line */
Object016c81c0::~Object016c81c0()
{
    if (mode == 3) {
        /* other threads take the count down while this spins (`mov eax,
         * [rbx+0x78]; cmp eax, 2`) */
        while (waiter.count > 1)
            waitBriefly();
    } else {
        FUN_013baf50(&waiter);
    }
}

/* 0xd68470: the base made, the arrays empty, the waiter's count at zero and
 * its condition variable and mutex made; then the name, colour, group and id
 * handed to the debug registration, empty in the retail build
 * (tlg_game_debug_task.h: the callers' moves at 0x1b73a4, 0xc3a4b4 and
 * 0x8e2044 are its trace). */
Object016c81c0::Object016c81c0(const Name &name, u32 colour, int group, int id)
    : Object016b9108(name), mode(4), flags84(), unknown88(), next()
{
    waiter.create();
    debugRegisterTask(name, colour, group, id);
}

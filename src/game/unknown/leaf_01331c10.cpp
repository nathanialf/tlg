/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_creation.h"
#include "tlg_game_readlock.h"

/* derived name: a short wait (Lock059458a4::lock's: a 100000 ns timer on the
 * thread's queue and a wait for its event, or a sleep of one microsecond),
 * the timeout set before the time (`mov dword [rbp-0x44], 1` before the
 * time's copy at 0x1331c75, as leaf_00d6b600.cpp's pause) */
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

/* derived names: a reader's place taken: the count of readers (the low 16
 * bits) raised by one by compare-and-swap, which fails while a writer holds
 * the lock (0x10000 in the word); each failure waits a moment and tries
 * again */
void FUN_01331c10(ReadLock01331c10 *lock)
{
    for (;;) {
        /* NONMATCHING: the base reads the word whole (`mov eax, [rbx];
         * movzx ecx, ax` at 0x1331c32). A plain int is narrowed to `movzx
         * ecx, word [rbx]`; the count volatile (tried, round 1229S) gives
         * `mov r12d, 0xffff` before the loop and `mov ecx, [rbx]; and ecx,
         * r12d` in it (a volatile load is foldable where an atomic one is
         * not, cookbook 5365); only a relaxed atomic load gave the bytes. */
        const int readers = lock->count & 0xffff;
        if (compareAndSwap(&lock->count, readers, readers + 1) == readers)
            return;
        pause();
    }
}

/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c8208.h"

// NONMATCHING: the loop's shape (whole module, 445 bytes against 226): the base keeps one walk of
// the pending list, the previous task tested on each removal (`test r8, r8` at 0xd6bd4e) and the
// waits walked by a pointer and a byte count (`shl rsi, 3; add rcx, 8; add rsi, -8`); this build
// threads the first task apart (the walk duplicated for a null previous) and indexes the waits
void Object016c8208::collectFinished()
{
    Object016c81c0 *previous = 0;
    Object016c81c0 *task = pending.first;
    while (task) {
        Object016c81c0 *next = task->next;
        if (task->waitsFinished()) {
            pending.remove(previous, task);
            finished.append(task);
        } else {
            previous = task;
        }
        task = next;
    }
    if (!finished.first && waits)
        sceKernelWaitSema(sema, 1, 0);
    else
        scePthreadYield();
}

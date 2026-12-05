/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c8208.h"

// NONMATCHING: the loop's shape (whole module, 445 bytes against 226): the base keeps one walk of
// the pending list, the previous batch tested on each removal (`test r8, r8` at 0xd6bd4e) and the
// jobs walked by a pointer and a byte count (`shl rsi, 3; add rcx, 8; add rsi, -8`); this build
// threads the first batch apart (the walk duplicated for a null previous) and indexes the jobs
void Object016c8208::collectFinished()
{
    Batch00d6bce0 *previous = 0;
    Batch00d6bce0 *batch = pending.first;
    while (batch) {
        Batch00d6bce0 *next = batch->next;
        if (batch->finished()) {
            pending.remove(previous, batch);
            finished.append(batch);
        } else {
            previous = batch;
        }
        batch = next;
    }
    if (!finished.first && waits)
        sceKernelWaitSema(sema, 1, 0);
    else
        scePthreadYield();
}

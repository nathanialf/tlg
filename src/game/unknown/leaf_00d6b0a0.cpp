/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b9d90.h"

/* derived names: the object the pointer at 0x5938c40 holds, seen from
 * here: the int at +0xf38, 1 when nothing is loaded (FUN_00d457d0) */
struct Object05938c40 { /* derived name */
    u8 unknown0[0xf38];
    int unknownf38; /* +0xf38 */
};

extern Object05938c40 *D_5938c40;

/* slot 8 of the vtable at 0x16b9d90: from the last thread made to the
 * first, while the object at 0x5938c40 is there and its +0xf38 is not 1,
 * the thread's start waited for (up to 30 waits of 100 ms each, 0xd6b140
 * to 0xd6b1c2, until its function has returned), taken out of the array
 * (the last one moved into its place) and deleted; then the array, the
 * queues at +0xd0 and +0xb8 (emptied under their locks, then their blocks
 * given back), the entries and the values emptied, last member first, and
 * the pointer at 0x5989c08 cleared. The start is freed with no null test
 * (0xd6b207: `mov rdi, r15; call operator delete`, no `test`). The
 * entries are emptied by their array's own clear(size), out of line
 * (0xd6b558: `call FUN_013bb300`). */
void Object016b9d90::slot8()
{
    for (int i = threads.size(); i > 0; --i) {
        if (D_5938c40 && D_5938c40->unknownf38 != 1) {
            int index = i - 1;
            ThreadStart00d6db10 *start = threads.at(index);
            if (start->finished == 0) {
                for (unsigned tries = 0; tries < 30; ++tries) {
                    SceKernelTimespec time;
                    time.tv_sec = 0;
                    time.tv_nsec = 100000000;
                    SceKernelUseconds timeout = 100000;
                    SceKernelEqueue queue = D_16dc0a8;
                    if (sceKernelAddHRTimerEvent(queue, 0, &time, 0) == 0) {
                        SceKernelEvent event;
                        int count = 0;
                        sceKernelWaitEqueue(queue, &event, 1, &count, &timeout);
                    } else {
                        sceKernelUsleep(100000);
                    }
                    if (start->finished != 0)
                        break;
                }
            }
            threads.removeSwap(index);
            operator delete(start);
        }
    }
    threads.clear();
    queued0.clear();
    releaseBlock(queued0.block);
    queued0.block = 0;
    queued0.capacity = 0;
    queued0.read = 0;
    queued0.write = 0;
    queueb8.clear();
    releaseBlock(queueb8.block);
    queueb8.block = 0;
    queueb8.capacity = 0;
    queueb8.read = 0;
    queueb8.write = 0;
    entriesa0.clear(0);
    values88.clear();
    D_5989c08 = 0;
}

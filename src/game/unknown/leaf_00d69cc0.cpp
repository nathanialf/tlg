/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c8208.h"

extern "C" {
/* the calling thread's cores and priority (NIDs bt3CTBKmGyI and
 * W0Hpm2X0uPE, verified by tools/nid_names.py) */
int scePthreadSetaffinity(pthread_t thread, unsigned long mask);
int scePthreadSetprio(pthread_t thread, int priority);
}

/* derived names: the object the pointer at 0x5938c40 holds, seen from
 * here: the int at +0xf38, 1 when nothing is loaded (FUN_00d457d0) */
struct Object05938c40 { /* derived name */
    u8 unknown0[0xf38];
    int unknownf38; /* +0xf38 */
};

extern Object05938c40 *D_5938c40;

/* the calling thread's int at 0x16dc0b0 (leaf_00d6a930.cpp) */
extern __thread int D_16dc0b0;

/* slot 5 of the vtables at 0x16c8208 and 0x16b9d90: none when the manager
 * at 0x5989c08 is there already; the calling thread's event queue made
 * ("ThreadSleep"), the thread pinned to cores 0 to 3 at priority 0x226 and
 * kept at +0xe8; the values and the entries made for `size` rounded up to
 * a power of two, at least 16 (the entries' emptying out of line, 0xd69e53),
 * the six rings with a block of as many, the two semaphores, then seven
 * workers started, each one started counted at +0x128 (`cmp eax, 1; sbb
 * [rbx+0x128], -1`); each value and entry put in its ring, the entry given
 * its index; the flag 1 set when the object at 0x5938c40 has nothing loaded,
 * the manager kept at 0x5989c08 and the thread's int at 0x16dc0b0 made -1.
 * 1 when made, 0 at the first step that fails. */
// NONMATCHING: mini with leaf_00d6b0a0, leaf_0139e0d0, leaf_013bb300 and leaf_00ebf3f0 124/724
// (round 1846C). Every step is the base's, both emptyings of the entries calls to FUN_013bb300
// (0xd69e53, 0xd69ef7) and the value's four stores in the base's order (0xd69e1f to 0xd69e35), but
// the registers: the result in r15 (cleared at entry and at 0xd6a49b in the base, ecx here), the
// array pointer of the entries' loop spilled at [rbp-0x80] (here [rbp-0x78]) and the count at
// [rbp-0x88], `mov r15, r13` around the loop at 0xd69e7x: the wait loop's register class.
int Object016c8208::slot5(unsigned size)
{
    if (D_5989c08)
        return 0;
    sceKernelCreateEqueue(&D_16dc0a8, "ThreadSleep");
    scePthreadSetaffinity(scePthreadSelf(), 0xf);
    scePthreadSetprio(scePthreadSelf(), 0x226);
    mainThread = scePthreadSelf();
    unsigned count = powerOfTwoAtLeast(size);
    count = count > 16 ? count : 16;
    values88.resize(count);
    entriesa0.setSize(count);
    if (!queueb8.allocate(count) || !queued0.allocate(count) || !queue148.allocate(count) ||
        !queue160.allocate(count) || !queue178.allocate(count) || !queue190.allocate(count))
        return 0;
    if (sema != 0 || sceKernelCreateSema(&sema, "sema", 0, 0, 1, 0) != 0)
        return 0;
    if (sema1a8 != 0 || sceKernelCreateSema(&sema1a8, "sema", 0, 0, 0x7fffffff, 0) != 0)
        return 0;
    workerThreads = new Worker00d003b0[7];
    for (int i = 0; i < 7; ++i)
        signals += startWorker(&workerThreads[i]) != 0;
    for (int i = 0; i < count; ++i) {
        queueb8.push(&values88.at(i));
        entriesa0.at(i).index = (u16)i;
        entriesa0.at(i).unknown1c = 1;
        queued0.push(&entriesa0.at(i));
    }
    if (D_5938c40->unknownf38 == 1)
        flags |= 1;
    D_5989c08 = this;
    D_16dc0b0 = -1;
    return 1;
}

/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_array01343a80.h"
#include "tlg_game_namebuckets.h"
#include "tlg_game_node.h"

/* derived names: FUN_00c15880 is this file's static initializer (the file
 * includes no vector header). A queue of 8-byte values: a ring of 65536 at
 * 0x58b7510 indexed by two counts after it under a lock (FUN_00c14bc0 takes the lock
 * at 0x5937518, tests tail - head against 0xffff and stores at the tail's
 * low 16 bits), and an array under its own lock for the values the ring
 * cannot take (0x5937520, a block of 8-byte elements). The array is
 * registered with its destructor (0x1370420). */
struct Queue00c15880 /* derived name */
{
    Queue00c15880() : head(0), tail(0), locked(0) {}

    /* +0x0: the values, at the low 16 bits of a count */
    void *values[65536];

    /* +0x0, +0x4: the counts of values taken and put; volatile: the thread
     * that empties the queue moves the head up to the tail one at a time
     * (FUN_00c14ed0: `inc dword [0x5937510]` in a loop that reads both
     * again at each pass), and FUN_00c14bc0 reads the tail again after the
     * test of the room left */
    volatile unsigned head; /* +0x80000 */
    volatile unsigned tail;
    /* +0x8: 1 while a thread holds the queue, taken and given back by
     * compare and swap with Lock059458a4's wait (FUN_00c14bc0); volatile:
     * other threads take it and give it back (+0x80008) */
    volatile int locked;
};

Queue00c15880 D_58b7510;
Array01343a80<void *> D_5937520;

/* derived name: the later release: a counted object whose last reference
 * was dropped on a thread that may not destroy it is held once more and
 * queued, in the ring while it has room, else in the array */
// NONMATCHING: the creation lock's wait loop (docs/DECISIONS.md D88): the base copies the exchange's
// flags (`pushfq; pop rax; push rax; popfq`) after each of the four `lock cmpxchg` with 0 expected;
// and the object's spill (`mov [rbp-0x88], rdi`) comes before the lock's two constants in the base,
// after them here (round 612C; every other instruction equal in the whole module)
void FUN_00c14bc0(Counted00c14bc0 *object)
{
    addReference(object);
    while (compareAndSwap(&D_58b7510.locked, 0, 1) != 0)
        waitForLock();
    if (int(D_58b7510.tail - D_58b7510.head) < 0x10000) {
        D_58b7510.values[u16(D_58b7510.tail++)] = object;
        compareAndSwap(&D_58b7510.locked, 1, 0);
        return;
    }
    compareAndSwap(&D_58b7510.locked, 1, 0);
    D_5937520.lock.lock();
    D_5937520.push(object);
    D_5937520.lock.unlock();
}

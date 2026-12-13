/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_creation.h"

/* derived names: a queue of 0x8010 bytes: a buffer of 0x8000 bytes (not
 * traced), the read and write counts after it and its lock (FUN_013b7c50:
 * +0x8038, +0x803c and +0x8040 of the first, +0x10048, +0x1004c and +0x10050
 * of the second) */
struct Queue013b7c50 { /* derived name */

    /* what is queued, under the lock: the write count less the read count */
    int pending()
    {
        lock.lock();
        const int count = write - read;
        lock.unlock();
        return count;
    }

    u8 buffer[0x8000];
    int read;          /* +0x8000 */
    int write;         /* +0x8004 */
    Lock059458a4 lock; /* +0x8008 */
    u8 unknown800c[0x4];
};

/* derived names: the object at +0xf8 of the one FUN_013a3080 works on, as
 * far as FUN_013b7c50 reads it: its two queues at +0x38 and +0x8048 */
struct Object013b7c50 { /* derived name */
    u8 unknown0[0x38];
    Queue013b7c50 first;  /* +0x38 */
    Queue013b7c50 second; /* +0x8048 */
};

/* derived name: what both queues hold together; FUN_013a3080 calls it
 * when the int at +0x30 is zero and stores whether it is not zero
 * (0x13a3629). Class and method unknown. */
// NONMATCHING: 127/132, 527 bytes (the base's size): (1) the first queue's two counts are loaded read first here,
// write first in the base (0x13b7d2e): instruction selection's order (the IR loads write first; a probe loading
// read first in the IR kept it and only swapped the second queue's add and sub at the end); (2) the object's spill
// `mov [rbp-0x88], r14` after `lea r12, [r14+0x10050]` here, before it in the base (0x13b7d5c). Round 1852S.
int FUN_013b7c50(Object013b7c50 *object) /* derived name */
{
    return object->first.pending() + object->second.pending();
}

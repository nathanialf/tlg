/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object01388080.h"

/* derived name: the object a handle points at, as far as its name at +0xc */
struct Named002d8930 { /* derived name */
    u8 unknown0[0xc];
    Name name; /* +0xc */
};

/* FUN_002d8930: a command of kind 14 queued under the queue's lock with the
 * handle's name, the target and the value (0x2d89d7 to 0x2d8a28); 0 for a
 * null target or an empty handle, 1 once queued or dropped (an int: `xor
 * ebx, ebx`, `mov ebx, 1`, `mov eax, ebx`); the queue is read before the
 * name is copied (0x2d895b) (derived name)
 * NONMATCHING (round 609C): the base keeps the value in r14 from the entry
 * and the lock's address in a stack slot, this build the reverse; at the
 * lock (0x2d8a19) stock 3.7.1 takes `mov esi, r15d` before the store at
 * 0x2d89f9 where the base stores first. */
int FUN_002d8930(Named002d8930 **handle, void *target, int value) /* derived name */
{
    int queued = 0;
    if (target && *handle) {
        CommandQueue05938c40 *queue = D_5938c40->queue;
        Name name;
        name = (*handle)->name;
        queue->lock.lock();
        const u32 end = queue->used + ((sizeof(Object0134a7c0) + 15) & ~15);
        if (end < queue->capacity) {
            new (queue->block + queue->used)
                Object0134a7c0(CommandHeader01388080(14, sizeof(Object0134a7c0)), name, target,
                               Object0134a7c0::Pair{0, value});
            queue->used = end;
        }
        queue->lock.unlock();
        queued = 1;
    }
    return queued;
}

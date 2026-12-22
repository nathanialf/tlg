/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016bdb18.h"
#include "tlg_game_object016c7cb8.h"

/* derived names: the next item of the queue, under the ring's lock: the
 * slot at the counter read (masked by the capacity less one, the counter
 * stored one up) put in the item, then released; 1 when there was one, 0
 * when the counters meet */
int FUN_0134d990(Object016bdb18 *queue, Ref00503fb0<Object016a7620> *item)
{
    RefRing00e5b150 &ring = queue->queued10;
    ring.lock.lock();
    int taken = 0;
    if (ring.read != ring.written) {
        const int index = ring.read++ & (ring.capacity - 1);
        *item = ring.slots[index];
        ring.slots[index].release();
        taken = 1;
    }
    ring.lock.unlock();
    return taken;
}

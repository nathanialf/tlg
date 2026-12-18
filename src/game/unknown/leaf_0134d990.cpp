/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016bdb18.h"
#include "tlg_game_object016c7cb8.h"

/* derived names: the next item of the queue, under the ring's lock: the
 * slot at the counter read (masked by the capacity less one, the counter
 * stored one up) put in the item, then released; 1 when there was one, 0
 * when the counters meet */
// NONMATCHING: the base assigns the slot to the item as one reference to another (the slot read
// again at each pass of the exchange, 0x134dab4: Ref00503fb0's operator=), which needs the item and
// the slot of one type or a converting assignment: the callers' item is a reference to
// Object016b9108 (FUN_00ab9730's loop loads it as one, apart from its release's load: the base keeps
// the two loads, 0xab9780 and 0xab97a0) and the ring's slots references to the counted base
// (tlg_game_object016bdb18.h, 137 rowed includers; FUN_01341190's items are messages). Here set()
// reads the slot once. Lead: Ref00503fb0's converting assignment (tlg_game_node.h).
int FUN_0134d990(Object016bdb18 *queue, Ref00503fb0<Object016b9108> *item)
{
    RefRing00e5b150 &ring = queue->queued10;
    ring.lock.lock();
    int taken = 0;
    if (ring.read != ring.written) {
        const int index = ring.read++ & (ring.capacity - 1);
        item->set(static_cast<Object016b9108 *>(ring.slots[index].get()));
        ring.slots[index].release();
        taken = 1;
    }
    ring.lock.unlock();
    return taken;
}

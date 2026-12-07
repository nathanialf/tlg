/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016bdb18.h"

/* derived name: every message queued in the receiver's ring released, from
 * the counter read up to the one written, under the ring's lock; the ring
 * left empty (0x1367fa0 to 0x136816b: the counter read again at the top of
 * each pass and stored one up before the slot is masked by the capacity) */
// NONMATCHING: every instruction the base's but the region-wide `pushfq; pop rax; push rax; popfq` after the lock's two `lock cmpxchg` (D88, tlg_game_node.h's OPEN; 480 bytes against 496)
void FUN_01367fa0(Object016bdb18 *receiver)
{
    RefRing00e5b150 &ring = receiver->queued10;
    ring.lock.lock();
    while (ring.read != ring.written) {
        int index = ring.read++;
        ring.slots[(ring.capacity - 1) & index].release();
    }
    ring.read = 0;
    ring.written = 0;
    ring.lock.unlock();
}

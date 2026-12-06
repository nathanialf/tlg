/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016bdb18.h"

/* FUN_00e5b150, the complete destructor: every reference still queued
 * dropped in turn under the ring's lock and the counters cleared (0xe5b189
 * to 0xe5b325: the counter read is stepped before the slot is read, the slot
 * index signed, `dec ecx; and ecx, eax; movsxd rax, ecx`), the ring given
 * back, then the members. FUN_00e5b630, the deleting destructor, calls
 * it and frees the object.
 * NONMATCHING FUN_00e5b150: the ring lock's wait loop: the base copies the
 * exchange's flags (`pushfq; pop rax; push rax; popfq`) before the branch; no
 * source form gives it (docs/DECISIONS.md D88). */
Object016bdb18::~Object016bdb18()
{
    queued10.lock.lock();
    while (queued10.read != queued10.written) {
        int index = queued10.read++;
        queued10.slots[(queued10.capacity - 1) & index].release();
    }
    queued10.read = 0;
    queued10.written = 0;
    queued10.lock.unlock();
    queued10.reset();
}

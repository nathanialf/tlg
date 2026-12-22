/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016bdb18.h"

/* FUN_00e5b150, the complete destructor: every reference still queued
 * dropped in turn under the ring's lock and the counters cleared (0xe5b189
 * to 0xe5b325: the counter read is stepped before the slot is read, the slot
 * index signed, `dec ecx; and ecx, eax; movsxd rax, ecx`), the ring given
 * back, then the members. FUN_00e5b630, the deleting destructor, calls
 * it and frees the object.
 * NONMATCHING FUN_00e5b150: 83/314 by position, 1259 bytes for 1248 (mini,
 * round 2152C; the lock's flag copies are in place). Read in
 * round 2154C: registers in the first loop and what follows from them, one
 * cause with FUN_01367fa0 and FUN_00b527b0 (leaf_00b527b0.cpp), a question
 * for the compiler. Refuted by compiles: the drain as an `inline` member of the
 * ring (it costs more than 325 and stays a call in both of its users,
 * FUN_01367fa0 the other), and the body in an inline tearDown() (the small
 * destructor goes into the deleting one, so the member has two callers). */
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

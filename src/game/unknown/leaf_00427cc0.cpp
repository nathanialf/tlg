/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a98a8.h"

/* derived name: the destructor has no body of its own: the records torn
 * down from the last (each its three names, then its set of five names out
 * of line), then Object016c78d0's destructor as a tail jump. The complete
 * destructor 0x427cc0 is aliased to the base-object one; the deleting one
 * 0x427e60 calls it. */
Object016a98a8::~Object016a98a8() {}

/* derived name: slot 12: the lock at +0x4c taken, waiting while another
 * thread holds it, and given back at once */
// NONMATCHING: D88's class only (docs/DECISIONS.md D88): the base copies the flags after each
// exchange of the lock's loop (`pushfq; pop rax; push rax; popfq`, 0x4290bd and 0x429166, with the
// lock's `lea r14, [rdi + 0x4c]` between the first pair); the build branches on the exchange at
// once (265 bytes for 269 single-unit, where the thread's queue is also read through a call: the
// module reads fs:[0] as the base). Every other instruction is the base's. Round 1666E, 1 compile.
void Object016a98a8::slot12()
{
    lock4c.lock();
    lock4c.unlock();
}

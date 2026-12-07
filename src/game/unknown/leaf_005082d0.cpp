/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_counted057c9390.h"

/* derived name: the reference appended to the holder's array under its
 * lock. The link sees that it only reads the reference (FUN_00509d60
 * copies it): FUN_004f4b80 releases the temporary it passes without
 * reading it again after the call (0x4f4c20), which needs this body in the
 * module (measured in a mini of the three units). Five call sites:
 * FUN_004d1bc0 and FUN_013325c0 twice each, FUN_004f4b80 once. */
// NONMATCHING: the lock's wait loop: the base copies the exchange's flags across `pushfq; pop rax;
// push rax; popfq` (tlg_game_node.h's compareAndSwap, OPEN); the rest not compared
void FUN_005082d0(Object016aad50 *holder, const Ref00503fb0<Counted00c14bc0> &value)
{
    holder->lock130.lock();
    FUN_00509d60(&holder->held138, value);
    holder->lock130.unlock();
}

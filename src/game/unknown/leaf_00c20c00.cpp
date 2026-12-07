/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00c20c00.h"

/* derived name: appends a reference to the object to the holder's array
 * under the array's lock: the lock taken (`xor eax, eax; lock cmpxchg
 * [r15+0x2c], r14d` at 0xc20c31, the creation lock's wait), the reference, held
 * for the call, appended by FUN_00c238c0, the lock given back. */
// NONMATCHING: 112 of 118 equal under the link at 175 (D85: the call kept) with the count raised by a
// relaxed add (tlg_game_node.h): the release's count compared at `[r14+8]` where the base reuses the
// raise's address (`cmp [rbx], 0xdeadc0de`): two GEPs of the count survive the link (the reference's
// reload folded by the link's one GVN, the phi left for InstCombine), so the near `je` and the loop's
// padding follow. The append in this unit is inlined at stage 1 (225), so it is not one unit.
void FUN_00c20c00(Object00c20c00 *holder, Counted00c238c0 *object)
{
    holder->array18.lock.lock();
    FUN_00c238c0(&holder->array18, Ref00503fb0<Counted00c238c0>(object));
    holder->array18.lock.unlock();
}

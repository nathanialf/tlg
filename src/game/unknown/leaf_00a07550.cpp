/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object00a073a0.h"

/* the holder's array at +0x28 (tlg_game_object00a073a0.h) takes the
 * objects; its append over their class, FUN_00a07850, is the layer's push(),
 * placed right after this user (the base's calls 0xa0765a and 0xa076c1 here
 * and 0x133fdc6 in FUN_0133fcb0 are its only references) */

/* derived name: appends a reference to the object to the holder's array
 * under the array's lock: the lock taken (`xor eax, eax; lock cmpxchg
 * [r15+0x3c], r14d` at 0xa07581, the creation lock's wait), the reference, held
 * for the call, appended, the lock given back. */
/* OPEN (FINISHING rule 6): its callers declare it under another signature; with one signature
 * the link inlines it into 0 rowed callers where the base calls it (round 513D: cost 415 at the
 * link, over its threshold of 175: one signature changes no row) */
void FUN_00a07550(Object00a073a0 *holder, Value00a07710 *object)
{
    holder->unknown28.lock.lock();
    holder->unknown28.push(Ref00503fb0<Object016b9108>(object));
    holder->unknown28.lock.unlock();
}

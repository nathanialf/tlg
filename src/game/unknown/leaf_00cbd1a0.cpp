/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object05945a38.h"

/* derived names: when `keep` is set, a reference to the object appended to
 * the calling thread's list (D_16dc0a0) under the list's lock; the
 * thread-local is read again for the append and for the unlock (0xcbd29c,
 * 0xcbd34d). Object016b9108's constructor calls it, on a thread whose flag
 * D_16dc098 is set, with the registry's word at +0x1024. */
// NONMATCHING: every instruction as the base but D88's pushfq after the lock's two exchanges (0xcbd1ef, 0xcbd296)
void FUN_00cbd1a0(int keep, Object016b9108 *object) /* derived name */
{
    if (keep) {
        D_16dc0a0->lock.lock();
        D_16dc0a0->add(Ref00503fb0<Object016b9108>(object));
        D_16dc0a0->lock.unlock();
    }
}

/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object05945a38.h"

/* derived names: the references the calling thread's list has gained since it
 * held `mark` of them: under the list's lock each object is given the flag 4
 * at +0x16 (any thread may use it from then on, tlg_game_node.h) and appended
 * to the registry's list at +0x201040 under that list's lock, then the
 * thread's list is cut back to the mark. The thread-local is read again
 * behind each lock and append (0xcbd48e, 0xcbd5c1, 0xcbd6c0). Its callers are
 * FUN_00d43f90 and FUN_00e95140, on a thread whose flag D_16dc098 is set. */
void FUN_00cbd3a0(Object05945a38 *owner, unsigned mark) /* derived name */
{
    D_16dc0a0->lock.lock();
    const int count = D_16dc0a0->size();
    for (int i = mark; i < count; ++i) {
        const Ref00503fb0<Object016b9108> &object = D_16dc0a0->at(i);
        object.get()->flags16 |= 4;
        owner->released.lock.lock();
        owner->released.add(object);
        owner->released.lock.unlock();
    }
    D_16dc0a0->truncate(mark);
    D_16dc0a0->lock.unlock();
}

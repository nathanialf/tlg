/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016ba058.h"
#include "tlg_game_task00c3e720.h"

/* "RagdollStartTask"'s slot 5: under the lock of the holder of the
 * RagdollExt objects, from the last to the first, each object only the
 * holder still references and whose bit 1 of +0x16 is set taken out of
 * the array; the lock let go, the game's step time read, then under the
 * lock again the objects ordered by priority (qsort with FUN_00d1df80, when
 * there are two or more) and each object that steps and is not held back
 * by bit 0 of its flags handed its node and the step time through slot 9 */
void Object016d0bb0::slot5()
{
    Object00d1da80 *holder = D_5938c40->holderc0;
    holder->array8.lock.lock();
    for (int i = holder->array8.size() - 1; i >= 0; --i) {
        Object016ba058 *object = holder->array8.at(i);
        if (object->references == 1 && (object->flags16 & 2))
            holder->array8.removeAt(i);
    }
    holder->array8.lock.unlock();

    const float elapsed = D_5938c40->unknown19c;
    holder->array8.lock.lock();
    holder->sortByPriority();
    for (unsigned i = 0; i < holder->array8.size(); ++i) {
        Object016ba058 *object = holder->array8.at(i);
        if (!(object->unknown44 & 1) && object->steps(elapsed))
            object->FUN_00d15940(object->node, elapsed);
    }
    holder->array8.lock.unlock();
}

/* "RagdollPrePhysicsTask"'s slot 5: under the lock of the holder of the
 * RagdollExt objects (+0xc0 of the game object), each object that steps
 * and is not held back by bit 1 of its flags handed its node and the game's
 * step time (+0x19c, read before the lock) through slot 10, while the step
 * is not near zero (its absolute value taken once, 0x13a5133, and compared
 * for each object); the count read again after each call */
void Object016d0bf8::slot5()
{
    const float elapsed = D_5938c40->unknown19c;
    Object00d1da80 *holder = D_5938c40->holderc0;
    holder->array8.lock.lock();
    for (unsigned i = 0; i < holder->array8.size(); ++i) {
        Object016ba058 *object = holder->array8.at(i);
        if (!(object->unknown44 & 2) && object->steps(elapsed))
            object->FUN_00d15950(object->node, elapsed);
    }
    holder->array8.lock.unlock();
}

/* "RagdollPostPhysicsTask"'s slot 5: the same walk through slot 11, an
 * object held back by bit 2 of its flags or by its int at +0x3c */
void Object016d0c40::slot5()
{
    const float elapsed = D_5938c40->unknown19c;
    Object00d1da80 *holder = D_5938c40->holderc0;
    holder->array8.lock.lock();
    for (unsigned i = 0; i < holder->array8.size(); ++i) {
        Object016ba058 *object = holder->array8.at(i);
        if (!(object->unknown44 & 4) && !object->unknown3c && object->steps(elapsed))
            object->FUN_00d15960(object->node, elapsed);
    }
    holder->array8.lock.unlock();
}

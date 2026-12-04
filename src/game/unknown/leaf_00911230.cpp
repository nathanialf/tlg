/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
/* NONMATCHING FUN_00911230: the append under the lock, written with contains() and push() it was 4/112 in the module and its out-of-line push() over Object016b9108 references took FUN_00b16e40's body (that row became a jump), so it stays on addUnique(); the residual is not worked. */
#include "tlg_types.h"
#include "tlg_sce_kernel.h"
#include "tlg_game_array.h"
#include "tlg_game_node.h"

/* derived names: the lock of the owner's list: its mutex and a word set
 * while it is held (as leaf_00cb5f90.cpp's) */
struct Lock00911230 { /* derived name */

    void lock() /* derived name */
    {
        scePthreadMutexLock(&mutex);
        busy = 1;
    }

    void unlock() /* derived name */
    {
        busy = 0;
        scePthreadMutexUnlock(&mutex);
    }

    pthread_mutex_t mutex; /* +0x0 */
    int busy;              /* +0x8 */
};

/* derived names: the owner: a list of counted references at +0xb0 and its
 * lock at +0x118; the class is not traced */
struct Owner00911230 { /* derived name */
    u8 unknown0[0xb0];
    Array05943280<Ref00503fb0<Object016b9108>> objects; /* +0xb0 */
    u8 unknownc8[0x50];
    Lock00911230 *lock; /* +0x118 */
};

/* derived name: the object added to the owner's list unless it is there
 * already, under the list's lock (a temporary counted reference held for the add;
 * the lock read again for the unlock, 0x9113d2) */
void FUN_00911230(Owner00911230 *owner, Object016b9108 *object) /* derived name */
{
    owner->lock->lock();
    owner->objects.addUnique(Ref00503fb0<Object016b9108>(object));
    owner->lock->unlock();
}

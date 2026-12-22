/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c8208.h"

/* derived name: the task put with the manager's tasks under their lock,
 * unless it is one already, and its bit 31 of +0x84 set before the lock is
 * given back (removeLeaving() clears it) */
void Object016c8208::addTask(Object016c81c0 *task)
{
    references28.lock.lock();
    references28.addUnique(Ref00503fb0<Object016c81c0>(task));
    task->flags84 |= 0x80000000;
    references28.lock.unlock();
}

/* derived name: the task put with the ones waiting to leave under their
 * lock, unless the manager has no task (removeLeaving() takes them out) */
void Object016c8208::removeTask(Object016c81c0 *task)
{
    if (references28.size() == 0)
        return;
    references40.lock.lock();
    references40.addUnique(Ref00503fb0<Object016c81c0>(task));
    references40.lock.unlock();
}

/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c8208.h"

/* derived name: every task of the array at +0x40 (the ones waiting to
 * leave) taken out of the tasks at +0x28, its bit 31 of +0x84 (set while it
 * is one of them) cleared, then the waiting ones dropped (called by
 * FUN_00d6a9a0, FUN_00d6c0a0 and FUN_00d6c750) */
void Object016c8208::removeLeaving()
{
    for (unsigned i = 0; i < references40.size(); ++i) {
        Object016c81c0 *task = static_cast<Object016c81c0 *>(references40.at(i).get());
        int index = references28.indexOf(Ref00503fb0<Object016b9108>(task));
        if (index >= 0) {
            task->flags84 &= 0x7fffffff;
            references28.removeAt(index);
        }
    }
    references40.removeAll();
}

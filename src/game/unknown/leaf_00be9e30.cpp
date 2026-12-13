/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b7b58.h"

/* derived name: the complete destructor FUN_00be9e30: the array at +0x48
 * has its references released (its block kept) and the shared reference
 * is emptied by compare-and-swap, then the members and the base are torn
 * down. FUN_00bea1d0, slot 1, is the deleting one. The destructor is the
 * class's key function, so this file emits the vtable. */
Object016b7b58::~Object016b7b58()
{
    array48.removeAll();
    shared28.clear();
}

/* derived names: slot 5: with the shared object at +0x28 set, the cache's
 * object of this one's name (made when there is none) marked 1 when it was
 * 0 (the shared object's own then marked 0), slot 5 run over the array at
 * +0x30 and the shared object, and the mark set to the shared object's
 * mark again (1 without one); FUN_00c1b410 before and FUN_00c1b520 after,
 * given no state */
void Object016b7b58::slot5(Holder00c19e60 *context)
{
    Cache0138e140 *cache = context->cache;
    Item0138e140 *item = 0;
    if (cache) {
        if (!shared28.get())
            return;
        item = cache->get<Item0138e140>(context->heap, name);
    }
    if (!shared28.get())
        return;
    if (item->state != 1) {
        if (item->state != 0)
            return;
        item->state = 1;
        if (Item0138e140 *other = cache->find(shared28.get()->name.index))
            other->state = 0;
    }
    FUN_00c1b410(context, this, 0);
    for (unsigned i = 0; i < array30.size(); ++i)
        static_cast<Object016b7b58 *>(array30.at(i).get())->slot5(context);
    int state = 1;
    if (Object016b9108 *shared = shared28.get()) {
        static_cast<Object016b7b58 *>(shared)->slot5(context);
        if (shared28.get())
            if (Item0138e140 *other = cache->find(shared28.get()->name.index))
                state = other->state;
    }
    item->state = state;
    FUN_00c1b520(context, this, 0);
}

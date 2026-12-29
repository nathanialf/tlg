/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a8dd8.h"

/* each item's references released and the items after them, the plain
 * references, the two lists emptied and dropped, the objects of the two pairs
 * emptied and dropped, then the last reference dropped */
void FUN_0037ac90(Lists016a8dd8 *lists)
{
    const unsigned count = lists->items.size();
    for (unsigned i = 0; i < count; ++i) {
        if (lists->items.at(i).get())
            lists->items.at(i).get()->items.removeAll();
    }
    lists->items.removeAll();
    lists->objects.removeAll();
    if (lists->list30.get()) {
        lists->list30.get()->items.removeAll();
        lists->list30.clear();
    }
    if (lists->list38.get()) {
        lists->list38.get()->items.removeAll();
        lists->list38.clear();
    }
    for (int i = 0; i < 2; ++i) {
        if (lists->references40[i].get()) {
            FUN_0134df00(lists->references40[i].get());
            lists->references40[i].clear();
        }
        if (lists->references50[i].get()) {
            FUN_0134df00(lists->references50[i].get());
            lists->references50[i].clear();
        }
    }
    lists->reference60.clear();
}

/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016cf260.h"

/* derived names: the items every entry of the description names, with one
 * level; nothing for no items. The level is passed by reference to a
 * pointer to a constant level, a temporary made at each call (one stack
 * slot, stored before each call); the moved block is tested for null (`add
 * rbx, [rbp-0x58]; ... je`), the first one before anything is done. */
inline void Object016cf260::visitLevel(Item01395e80 *items, Level01395e80 *level)
{
    if (!items)
        return;
    const unsigned count = description()->entries.size();
    for (unsigned i = 0; i < count; ++i) {
        Entry01395e80 &entry = description()->entries.at(i);
        Array05943280<unsigned> &list = entry.lists[description()->select10 ^ 1];
        const unsigned end = list.size();
        const unsigned *indices = &list[0];
        for (unsigned j = entry.start38; j < end; ++j)
            FUN_00b3e690(this, &items[indices[j]], level);
    }
}

/* derived name: slot 9 (FUN_01395e80), its thunk in the vtable of the base
 * at +0x40 emitted with it (FUN_01395c70) */
void Object016cf260::visitLevels()
{
    Item01395e80 *items = source()->items10;
    if (!items)
        return;
    visitLevel(items, &level6c);
    const unsigned stride = description()->stride0c;
    for (unsigned k = levels.size(); k-- != 0;) {
        items += stride;
        visitLevel(items, &levels.at(k));
    }
}

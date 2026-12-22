/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_objectlist_add.h"
#include "tlg_game_table00ca41c0.h"

Object016b9108 *Table00ca41c0::find(unsigned id) const
{
    AtomicRef0045c470<Object016b9108> found;
    for (const TableEntry01352a50 *node = nodes.buckets[id & 31]; node; node = node->next) {
        if (node->hash == id && node->name.index == id) {
            found = node->value;
            break;
        }
    }
    return found.get();
}

/* the lists of the ModifierGroups and the ModifierTargets: their
 * constructors (0xca3bd0, 0xca3e70) add the object to them */
template void ObjectList00ce2900<Object016cc398>::add(const AtomicRef0045c470<Object016cc398> &);
template void ObjectList00ce2900<Object016b8db8>::add(const AtomicRef0045c470<Object016b8db8> &);

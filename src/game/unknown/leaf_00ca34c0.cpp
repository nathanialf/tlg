/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b8d40.h"
#include "tlg_game_object016cc398.h"
#include "tlg_game_object013b3a80.h"
#include "tlg_game_object05945a38.h"
#include "tlg_game_table00ca41c0.h"

/* derived name: the type of Object016cc398 (ModifierGroup) */
extern Type00503fb0 *D_5945420;

/* derived name: the object of a name in the table; whether there is one
 * (0xca3532 to 0xca3569: both ids of the node compared) */
static inline bool findIn(const Table00ca41c0 *table, const Name &name,
                          AtomicRef0045c470<Object016b9108> &out)
{
    const unsigned id = name.index;
    for (TableEntry01352a50 *node = table->nodes.buckets[id & 31]; node; node = node->next) {
        if (node->hash == id && node->name.index == id) {
            out = node->value;
            return true;
        }
    }
    return false;
}

/* derived name: the group of the modifiers of a type, made and put in the
 * table under the type's name when there is none yet */
inline Object016cc398 *groupOf(const Type00503fb0 *type)
{
    Table00ca41c0 *table = D_5938c40->objects;
    AtomicRef0045c470<Object016b9108> found;
    if (!findIn(table, type->name, found)) {
        found.set(FUN_00cbc5a0(D_5945a38, D_5945420, Name(), 0));
        static_cast<Object016cc398 *>(found.get())->slot5();
        table->add(type->name, type->name.index, found);
    }
    return static_cast<Object016cc398 *>(found.get());
}

/* 0xca34c0: the modifier put in its group's list with a reference of the
 * list's own, then the group told (slot 7) */
Object016b8d40::Object016b8d40(const Name &name)
    : LinkedExt013b2e90(name), unknown48(1), state(0), unknown50(0)
{
    Object016cc398 *group = groupOf(type);
    addReference(this);
    group->objects38.add(this);
    group->slot7(this);
}

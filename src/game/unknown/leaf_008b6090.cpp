/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array.h"
#include "tlg_game_name.h"
#include "tlg_game_node.h"

/* derived names: the referenced class of FUN_008c1c70's array
 * (leaf_008c1c70.cpp) */
class Value008c1c70 : public Object016b9108 /* derived name */
{
};

/* derived names: an entry of a group (FUN_008b6090): the object it holds at
 * +0x28 and, once the object is let go, the object's name at +0x30 */
struct Entry008b6090 { /* derived name */
    u8 unknown0[0x28];
    AtomicRef0045c470<Object016b9108> object28; /* +0x28 */
    Name name30;                                /* +0x30: the held object's name */
};

/* derived names: a group: references to its values at +0x30, their names
 * at +0x48 and its entries at +0x78 */
struct Group008b6090 { /* derived name */
    u8 unknown0[0x30];
    Array05943280<Ref00503fb0<Value008c1c70>> values30; /* +0x30 */
    Array05943280<Name> names48;                        /* +0x48 */
    u8 unknown60[0x18];
    Array05943280<Entry008b6090 *> entries78; /* +0x78 */
};

/* derived names: the object FUN_008b6090 lets go of, its groups at +0x40
 * and, at +0x30, the count of references it holds besides its owner's */
class Object008b6090 : public Object016b9108 /* derived name */
{
  public:
    u8 unknown24[0xc];
    int references30; /* +0x30 */
    u8 unknown34[0xc];
    Array05943280<Group008b6090 *> groups40; /* +0x40 */
};

/* derived names: the object FUN_008b6090 is called on (by FUN_008b6370,
 * FUN_008b6580 and FUN_008b7080): the reference at +0x98 */
struct Owner008b6090 { /* derived name */
    u8 unknown0[0x98];
    AtomicRef0045c470<Object008b6090> object98; /* +0x98 */
};

/* FUN_008b6090: when the owner's object is held (flag 2 at +0x16) and no
 * one but the owner and its own holders references it (its count, 0 once
 * released, one more than its +0x30, or 1), each entry of each group lets
 * its object go keeping the object's name, each group's names are made its
 * values' names again and the values let go; then the owner's reference is
 * emptied */
// NONMATCHING: 15/252 in the module, 973 bytes against 733 (round 755E, with add and clear(size) over Names
// calls; 1165 before): the build inlines more than the base from the first group loop on. Not traced.
void FUN_008b6090(Owner008b6090 *owner) /* derived name */
{
    Object008b6090 *object = owner->object98.get();
    if (object && (object->flags16 & 2)) {
        int references = object->references == RELEASED ? 0 : object->references;
        if (references == object->references30 + 1 || references == 1) {
            for (int i = 0; i < object->groups40.size(); ++i) {
                Group008b6090 *group = object->groups40.at(i);
                for (int j = 0; j < group->entries78.size(); ++j) {
                    Entry008b6090 *entry = group->entries78.at(j);
                    Object016b9108 *held = entry->object28.get();
                    if (held) {
                        entry->name30 = held->name;
                        entry->object28.clear();
                    }
                }
                group->names48.clear(0);
                for (int k = 0; k < group->values30.size(); ++k)
                    group->names48.add(group->values30.at(k).get()->name);
                group->values30.clear();
            }
        }
    }
    owner->object98.clear();
}

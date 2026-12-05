/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_owner008b6090.h"

/* FUN_008b6090: when the owner's object is held (flag 2 at +0x16) and no
 * one but the owner and its own holders references it (its count, 0 once
 * released, one more than its +0x30, or 1), each entry of each group lets
 * its object go keeping the object's name, each group's names are made its
 * values' names again and the values let go; then the owner's reference is
 * emptied */
// NONMATCHING: 15/252 in the module, 973 bytes against 733 (round 755E, with add and clear(size) over Names
// calls; 1165 before): the build inlines more than the base from the first group loop on. Not traced.
void FUN_008b6090(Owner008b6090 *owner)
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

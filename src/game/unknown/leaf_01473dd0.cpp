/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016d6730.h"
#include "tlg_game_object016d4d28.h" /* offsetFrom, underParent */

/* derived names: slot 1 of the vtable at 0x16d6708 (and of 0x16d6730), Object016d4d28::toLocal's bytes: from the last key down
 * to the second, the key's frame taken relative to the key before it, then
 * the first key's relative to frame60, each stored as frame `index` of the
 * key's list */
void Object016d6708::toLocal(int index)
{
    for (int i = count - 1; i > 0; --i) {
        const Frame016c1128 &world = pairs40.at(i);
        const Frame016c1128 &parent = pairs40.at(i - 1);
        lists28.at(i).at(index) = underParent(offsetFrom(world, parent), parent);
    }
    const Frame016c1128 &world = pairs40.at(0);
    lists28.at(0).at(index) = underParent(offsetFrom(world, frame60), frame60);
}

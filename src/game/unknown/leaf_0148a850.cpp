/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016d6730.h"
#include "tlg_game_object016d4d28.h" /* offsetFrom, underParent */

/* derived names: slot 1 of the vtables at 0x16d7bb0 and 0x16d7bd8 (this is
 * the latter's key function, so this file emits that vtable),
 * Object016d4d28::toLocal's bytes: from the last key down to the second, the
 * key's frame taken relative to the key before it, then the first key's
 * relative to frame60, each stored as frame `index` of the key's set */
void Object016d7bd8::toLocal(int index)
{
    for (int i = count - 1; i > 0; --i) {
        const Frame016c1128 &world = frames40.at(i);
        const Frame016c1128 &parent = frames40.at(i - 1);
        sets28.at(i).frames.at(index) = underParent(offsetFrom(world, parent), parent);
    }
    const Frame016c1128 &world = frames40.at(0);
    sets28.at(0).frames.at(index) = underParent(offsetFrom(world, frame60), frame60);
}

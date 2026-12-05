/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016c1380.h"

/* derived name: the complete destructor: the object takes itself out of the
 * array it is entered in; while the int at +0x200 is set it clears the
 * collections at +0xf40 and +0x1c00 in pairs and the two pointers of what
 * +0x238 leads to, then the int; it empties the reference at +0x218; then the
 * members are released, last first, and the base's destructor FUN_00c1b7f0
 * runs as a tail call. FUN_010a2e70, slot 1, is the deleting one. The
 * destructor is the class's key function, so this file emits the vtable. */
Object016c1380::~Object016c1380()
{
    if (registry)
        registry->remove(this);
    if (active200 != 0) {
        for (int i = 0; i < 4; i++) {
            collectionsf40[i].clear();
            collections1c00[i].clear();
        }
        target238->unknown77d0 = 0;
        target238->unknown77d8 = 0;
        active200 = 0;
    }
    held.clear();
}

/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016bde38.h"

/* derived name: the complete destructor: the names emptied, the pointer
 * cleared and the reference emptied, then the members' destructors and the
 * base's, inlined. FUN_00e63ad0, slot 1, is the deleting one. The
 * destructor is the class's key function, so this file emits the vtable. */
Object016bde38::~Object016bde38()
{
    source = Name();
    destination = Name();
    unknown30 = 0;
    held38.clear();
}

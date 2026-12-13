/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016bd4a0.h"

/* derived name: the complete destructor FUN_00dfe420: the three references
 * emptied by compare-and-swap, first to last, then the members and the
 * base torn down. FUN_00dfe7f0, slot 1, is the deleting one. The
 * destructor is the class's key function, so this file emits the
 * vtable. */
Object016bd4a0::~Object016bd4a0()
{
    shared28.clear();
    shared30.clear();
    shared38.clear();
}

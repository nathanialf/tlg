/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object013d35e0.h"

/* derived name: the part let go while its holder is active (FUN_00f71430
 * calls it on both of its parts): the references at +0x88 and +0x90
 * emptied by compare-and-swap, the object at +0xc0 deleted, then the
 * object the reference at +0xc8 holds told it is no longer held (its +0xa0
 * cleared) and the reference emptied */
void Object013d6ba0::FUN_013d6920()
{
    unknown88.clear();
    unknown90.clear();
    if (ownedc0) {
        delete ownedc0;
        ownedc0 = 0;
    }
    if (unknownc8.get()) {
        unknownc8.get()->unknowna0 = 0;
        unknownc8.clear();
    }
}

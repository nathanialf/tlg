/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b0b80.h"

/* FUN_00908b80, the complete destructor (tlg_game_object016b0b80.h): the
 * two children taken out, then the object taken out of the game record's
 * list (found by address, the elements after it moved down); the members'
 * destructors and the base's follow */
Object016b0b80::~Object016b0b80()
{
    removeLocked(child478.get());
    removeLocked(child470.get());
    if (D_57c9390 && D_57c9390->unknown18) {
        Array05943280<Object016b0b80 *> &objects = D_57c9390->unknown18->objects98;
        objects.removeAt(objects.indexOf(this));
    }
}

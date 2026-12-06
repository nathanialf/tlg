/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_array01368c90.h"

/* FUN_01368c90: every record of the array destroyed, first to last, the
 * block and the count read again at each one (tlg_game_array01368c90.h):
 * a record's values' block given back, then its names released and their
 * block given back */
void Array01368c90::FUN_01368c90() /* derived name */
{
    for (unsigned i = 0; i < count; ++i)
        data[i].~Record01368c90();
}

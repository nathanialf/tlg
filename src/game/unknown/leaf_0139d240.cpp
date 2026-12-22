/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0139d500.h"

/* derived names: the subtitle put back to empty: the two bytes at +0x1d and
 * +0x1e cleared (one 16-bit store), the counted reference at +0x20 emptied
 * by compare-and-swap, the name at +0xc released, then the pointer at +0x10,
 * the int at +0x18 and the byte at +0x1c cleared. */
void Object016d0108::FUN_0139d240()
{
    unknown1d = 0;
    requested = 0;
    unknown20.clear();
    name.release();
    unknown10 = 0;
    unknown18 = 0;
    unknown1c = 0;
}

/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016b62b0.h"

/* derived name: slot 8 (its pointer at 0x16b6300): the base's slot 8
 * (FUN_0083de30), then the base's "Tag" and "Filter" names set, interned as
 * references (`mov ecx, 1`), and of the base's "Flags" bit 2 cleared and
 * bit 0 set */
void Object016b62b0::slot8()
{
    Object016aed28::slot8();
    name54c = Name("GrassInfo", true);
    name540 = Name("_snd_grass_info", true);
    unknown4f8 &= ~4u;
    unknown4f8 |= 1;
}

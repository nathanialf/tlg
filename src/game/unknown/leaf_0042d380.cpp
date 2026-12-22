/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016a9990.h"

/* derived name: slot 8 of the vtable at 0x16a9990: empties the counted
 * reference (by compare-and-swap) at +0xb8, then the one at +0xc0. The
 * classes over this one call it directly (FUN_005016d0, FUN_00a8d6f0). */
void Object016a9990::slot8()
{
    referenceb8.clear();
    referencec0.clear();
}

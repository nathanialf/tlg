/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0134df00.h"

/* derived names: empties the counted reference (by compare-and-swap) at
 * +0x10, then empties the counted reference (by compare-and-swap) at +0x18
 * of the object. */
void FUN_0134df00(Object0134df00 *self) /* derived name */
{
    self->unknown10.clear();
    self->unknown18.clear();
}

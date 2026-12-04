/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0139d240.h"

/* derived names: the object (tlg_game_object0139d240.h) put back to
 * empty: the two bytes at +0x1d and +0x1e cleared (one 16-bit store), the
 * counted reference at +0x20 emptied by compare-and-swap, the name at +0xc
 * released, then the pointer at +0x10, the int at +0x18 and the byte at
 * +0x1c cleared. */
void FUN_0139d240(Object0139d240 *self) /* derived name */
{
    self->unknown1d = 0;
    self->unknown1e = 0;
    self->unknown20.clear();
    self->name.release();
    self->unknown10 = 0;
    self->unknown18 = 0;
    self->unknown1c = 0;
}

/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object004ccff0.h"

/* derived name: an override of FUN_004ccff0's virtual method: nothing while
 * bit 1 of the byte at +0x25 of the source at +0x28 is set (read before the
 * pointer is tested), else FUN_004ccff0 itself (the link inlines it). Class
 * and method unknown. */
void FUN_004fe060(Object004ccff0 *self) /* derived name */
{
    if (!(self->unknown28->flags25 & 2))
        FUN_004ccff0(self);
}

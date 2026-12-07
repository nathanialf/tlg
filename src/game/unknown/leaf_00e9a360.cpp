/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016be490.h"

/* derived name: slot 14 of the vtable at 0x16be490 (its pointer at
 * 0x16be510): the work over the six arrays split across jobs
 * (FUN_00e9a380 with 1, a tail call) when the pointer at +0x268 is set.
 * FUN_00e9a380 is also called with 0 by FUN_00ea2bb0. */
void FUN_00e9a360(Object016be490 *self) /* derived name */
{
    if (self->unknown268) {
        FUN_00e9a380(self, 1);
    }
}

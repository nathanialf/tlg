/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object0042dbe0.h"

/* derived names: the method in the same place of another class (its address
 * at 0x16aa780): FUN_0042dbe0's body, then, with the slot at +0x108 filled,
 * a line of debug text "JumpSpeed: %f" with the float at +0x1dc drawn half a
 * unit above the position at +0x50 (FUN_00205720: the position, a colour
 * 0xc080a0ff and a scale of 1, a flag 0, the format and its value) */
void FUN_004eafd0(Object0042dbe0 *self) /* derived name */
{
    const PoolRef01343090<Object016a76f8> &slot = self->pool108; /* derived name */
    FUN_0042dbe0(self);
    if (slot.get()) {
        const Float4 &at = self->position;
        FUN_00205720(Float4(at.x, at.y + 0.5f, at.z, at.w), TextStyle00205810(0xc080a0ff, 1.0f), 0,
                     "JumpSpeed: %f", self->jumpSpeed);
    }
}

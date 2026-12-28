/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_name.h"
#include "tlg_game_object0042dbe0.h"

/* derived names: slot 18 of the vtable at 0x16aad98 (stored by its
 * constructor; slot 18 of the base is FUN_0042dbe0): FUN_0042dbe0's body,
 * then, with the slot at +0x108 filled, an animation running (+0x134) and
 * its name at +0x110, a line of debug text "Anim: %s" with the name drawn
 * half a unit above the position at +0x50 */
void FUN_0050b280(Object0042dbe0 *self) /* derived name */
{
    const PoolRef01343090<Object016a76f8> &slot = self->pool108; /* derived name */
    FUN_0042dbe0(self);
    if (slot.get() && self->unknown134 && self->animation.index) {
        const Float4 &at = self->position;
        FUN_00205720(Float4(at.x, at.y + 0.5f, at.z, at.w), TextStyle00205810(0xc080a0ff, 1.0f), 0,
                     "Anim: %s", D_17ac870[self->animation.index].string0);
    }
}

/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_game_object016bad98.h"

/* derived names: slot 6 of the vtable at 0x16bad98 (its pointer at 0x16badd8),
 * the vtable stored by FUN_00d86010 FUN_00d86290. It copies the pointer at
 * +0x28 of its argument to +0x220 of the object. The argument is the one slots
 * 5 to 7 take. Method unknown. */
void FUN_00d87ca0(Object00d86010 *self, Object00d87cc0 *other) /* derived name */
{
    self->unknown220 = other->unknown28;
}

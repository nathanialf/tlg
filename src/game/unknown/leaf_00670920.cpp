/* src/game/unknown/: game-region functions (0x1a3e00 and up; docs/TARGETS.md) matched before their translation unit is known. */
#include "tlg_types.h"
#include "tlg_game_object016b85e0.h"

/* derived names: when the pointer at +0x38 of the object is not null, passes
 * it, the pointer at 0x581b938 and 0 to FUN_00c57870; then clears the int at
 * +0x238; slot 11 of the vtable at 0x16ac098 (its pointer at 0x16ac100),
 * stored by FUN_006703a0. The types beyond the widths and the callee's return
 * type are not traced. */
struct Object00670920 : Object016b85e0 { /* derived name */
    int unknown238;
};

extern const Type00503fb0 *D_581b938; /* derived name: the type looked up in the parent */

void FUN_00670920(Object00670920 *self) /* derived name */
{
    if (self->parent)
        FUN_00c57870(self->parent, D_581b938, 0);
    self->unknown238 = 0;
}
